#pragma once

#include <Arduino.h>
#include <WiFi.h>

namespace rclink {

// WiFi SoftAP configuration
constexpr char WIFI_AP_SSID[] = "C3_RCLink";
constexpr const char* WIFI_AP_PASSWORD = nullptr;  // Open AP (no password)
constexpr int WIFI_AP_CHANNEL = 1;
constexpr int WIFI_AP_MAX_CONN = 4;
constexpr uint8_t WIFI_AP_IP_OCTETS[4] = {192, 168, 4, 1};
// 8.5 dBm is proven stable on ESP32-C3 Mini / SuperMini boards (avoids RF self-desense & 5V dips).
constexpr wifi_power_t WIFI_AP_TX_POWER = WIFI_POWER_8_5dBm;
constexpr uint16_t HTTP_SERVER_PORT = 80;
constexpr uint16_t WS_SERVER_PORT = 81;

// CRSF UART configuration (Serial1 remapped via ESP32-C3 GPIO matrix)
// GPIO0 = TX (ESP32-C3 TX -> FC RX), GPIO1 = RX (ESP32-C3 RX <- FC TX)
constexpr int8_t CRSF_TX_PIN = 0;
constexpr int8_t CRSF_RX_PIN = 1;
constexpr uint32_t CRSF_BAUDRATE = 420000;

// CRSF 11-bit endpoints: exact 1000 us / 1500 us / 2000 us under (ticks - 992) * 5 / 8 + 1500
constexpr uint16_t CRSF_CH_MIN = 192;
constexpr uint16_t CRSF_CH_MID = 992;
constexpr uint16_t CRSF_CH_MAX = 1792;

// Timing parameters (milliseconds)
constexpr uint32_t CRSF_RC_INTERVAL_MS = 10;          // 100 Hz RC channel frames (0x16)
constexpr uint32_t CRSF_LINK_STATS_INTERVAL_MS = 100; // 10 Hz Link Statistics (0x14)
constexpr uint32_t RC_LINK_TIMEOUT_MS = 600;          // Stop CRSF TX -> FC RXLOSS failsafe
constexpr uint32_t TELEM_PUSH_INTERVAL_MS = 150;      // ~6.7 Hz telemetry reply over WebSocket
constexpr uint32_t TELEM_STALE_MS = 2000;             // Mark FC telemetry stale after 2 s
constexpr uint32_t STA_RSSI_POLL_INTERVAL_MS = 500;   // Poll WiFi AP station RSSI every 500 ms
constexpr uint32_t DEBUG_LOG_INTERVAL_MS = 2000;      // Optional USB CDC status log interval

// Safety interlock: refuse ARM rising edge when throttle > 5.0% (50 / 1000)
constexpr int16_t ARM_MAX_THROTTLE = 50;

// Set to true to enable periodic USB CDC diagnostic logs on Serial
constexpr bool ENABLE_USB_DEBUG_LOG = true;

}  // namespace rclink
