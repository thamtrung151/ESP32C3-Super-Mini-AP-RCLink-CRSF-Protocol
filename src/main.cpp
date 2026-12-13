#include <Arduino.h>

#include "config.h"
#include "crsf_link.h"
#include "rc_state.h"
#include "rclink_server.h"

namespace {

rclink::RcState gRcState;
rclink::CrsfLink gCrsf(Serial1);
rclink::RcLinkServer gServer(gRcState);

rclink::FcTelemetry gLocalTelem;
uint16_t gCrsfChannels[16] = {};

bool gWasLinkActive = false;
uint32_t gLastRcTxMs = 0;
uint32_t gLastLinkStatsTxMs = 0;
uint32_t gLastDebugLogMs = 0;

}  // namespace

void setup() {
  if (rclink::ENABLE_USB_DEBUG_LOG) {
    Serial.begin(115200);
  }

  // Initialize CRSF UART on Serial1: 420000 bps, 8N1, GPIO0=TX -> FC RX, GPIO1=RX <- FC TX
  gCrsf.begin();

  // Start open WiFi AP "C3_RCLink" (192.168.4.1), Captive Portal DNS, and WebSocket server
  const bool serverOk = gServer.begin();

  if (rclink::ENABLE_USB_DEBUG_LOG) {
    delay(200);
    Serial.printf("[C3_RCLink] Boot: server=%s, AP=%s, IP=192.168.4.1, CRSF TX=GPIO%d RX=GPIO%d @ %lu bps\n",
                  serverOk ? "OK" : "FAIL", rclink::WIFI_AP_SSID, rclink::CRSF_TX_PIN,
                  rclink::CRSF_RX_PIN, static_cast<unsigned long>(rclink::CRSF_BAUDRATE));
  }
}

void loop() {
  const uint32_t nowMs = millis();

  // 1. Service Captive Portal DNS, RC timeout watchdog, and WiFi client RSSI polling
  gServer.poll(nowMs);

  // 2. Drain incoming CRSF telemetry from Flight Controller on GPIO1 (RX)
  if (gCrsf.pollTelemetry(gLocalTelem, nowMs)) {
    gRcState.updateTelemetry(gLocalTelem);
  }

  // 3. Emit CRSF RC Channels (100 Hz) and Link Statistics (10 Hz) ONLY while browser link is live.
  //    When link drops or times out, stop CRSF output so the FC enters standard RXLOSS failsafe.
  const rclink::RcSnapshot snap = gRcState.snapshot(nowMs);
  if (snap.linkActive) {
    if (!gWasLinkActive ||
        static_cast<uint32_t>(nowMs - gLastRcTxMs) >= rclink::CRSF_RC_INTERVAL_MS) {
      gLastRcTxMs = nowMs;
      rclink::RcState::toCrsfChannels(snap.frame, gCrsfChannels);
      gCrsf.sendRcChannels(gCrsfChannels);
    }

    if (!gWasLinkActive ||
        static_cast<uint32_t>(nowMs - gLastLinkStatsTxMs) >= rclink::CRSF_LINK_STATS_INTERVAL_MS) {
      gLastLinkStatsTxMs = nowMs;
      gCrsf.sendLinkStatistics(snap.rssiDbmMag, snap.linkQuality);
    }
    gWasLinkActive = true;
  } else {
    gWasLinkActive = false;
  }

  // 4. Optional periodic status log on USB CDC (only when host terminal is connected)
  if (rclink::ENABLE_USB_DEBUG_LOG &&
      static_cast<uint32_t>(nowMs - gLastDebugLogMs) >= rclink::DEBUG_LOG_INTERVAL_MS) {
    gLastDebugLogMs = nowMs;
    if (Serial) {
      bool fcAlive = false;
      const rclink::FcTelemetry t = gRcState.getTelemetry(nowMs, fcAlive);
      Serial.printf("[C3_RCLink] RC=%s LQ=%u%% RSSI=-%udBm THR=%d ARM=%u | FC=%s V=%.1fV MODE=%s\n",
                    snap.linkActive ? "LIVE" : "RXLOSS", static_cast<unsigned>(snap.linkQuality),
                    static_cast<unsigned>(snap.rssiDbmMag), static_cast<int>(snap.frame.thr / 10),
                    static_cast<unsigned>(snap.frame.arm), fcAlive ? "OK" : "NONE",
                    t.validBattery ? (t.voltageDeciV / 10.0f) : 0.0f,
                    (fcAlive && t.validMode) ? t.flightMode : "-");
    }
  }

  // Yield briefly so WiFi/HTTPD FreeRTOS tasks run with minimal latency
  delay(1);
}
