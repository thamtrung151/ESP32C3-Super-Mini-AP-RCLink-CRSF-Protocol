#pragma once

#include <stdint.h>
#include <stddef.h>
#include <freertos/FreeRTOS.h>
#include <freertos/portmacro.h>

namespace rclink {

struct RcControlFrame {
  uint32_t seq = 0;
  int16_t roll = 0;      // -1000..1000 (CH1)
  int16_t pitch = 0;     // -1000..1000 (CH2)
  int16_t thr = 0;       // 0..1000     (CH3, non-centering left Y)
  int16_t yaw = 0;       // -1000..1000 (CH4)
  uint8_t arm = 0;       // 0..1        (CH5, Button A toggle)
  uint8_t mode3 = 0;     // 0..2        (CH6, Button B 3-pos)
  uint8_t auxMask = 0;   // bit0..3     (CH7..CH10, Buttons C..F toggles)
  uint8_t sl1 = 0;       // 0..100      (CH11, Slider 1)
  uint8_t sl2 = 0;       // 0..100      (CH12, Slider 2)
};

struct FcTelemetry {
  bool validBattery = false;
  bool validMode = false;
  uint16_t voltageDeciV = 0;  // 0.1 V units (e.g. 41 = 4.1 V)
  uint16_t currentDeciA = 0;  // 0.1 A units (e.g. 12 = 1.2 A)
  uint32_t capacityMah = 0;   // mAh drawn
  uint8_t remainingPct = 0;   // 0..100 %
  char flightMode[16] = {};   // Null-terminated ASCII flight mode string
  uint32_t lastFrameMs = 0;   // Last time any valid CRC CRSF frame arrived from FC
  uint32_t rxFrames = 0;      // Total valid CRSF frames decoded from FC
};

struct RcSnapshot {
  bool linkActive = false;
  RcControlFrame frame;
  uint8_t linkQuality = 0;    // 0..100 %
  uint8_t rssiDbmMag = 50;    // Positive magnitude in dBm (e.g. 50 => -50 dBm)
  uint32_t lastFrameMs = 0;
};

class RcState {
 public:
  // Parses "C,<seq>,<roll>,<pitch>,<thr>,<yaw>,<arm>,<mode3>,<auxMask>,<sl1>,<sl2>"
  static bool parseControlFrame(const char* text, size_t len, RcControlFrame& out);

  // Maps AETR1234 + AUX channels into 16 CRSF 11-bit channel ticks
  static void toCrsfChannels(const RcControlFrame& frame, uint16_t outChannels[16]);

  // Attempts to claim single-owner control lease; returns non-zero sessionId on success, 0 if busy
  uint32_t claimSession(uint32_t nowMs);

  // Releases control lease if owned by sessionId
  void releaseSession(uint32_t sessionId);

  // Validates and applies a control frame from sessionId.
  // Returns true if accepted; outArmed reflects actual firmware armed state (after interlock).
  bool acceptControl(uint32_t sessionId, const RcControlFrame& incoming, uint32_t nowMs,
                     bool& outArmed, bool& outArmBlocked);

  // Checks timeout expiry and updates sliding LQ window
  void tick(uint32_t nowMs);

  // Returns atomic snapshot for CRSF TX loop
  RcSnapshot snapshot(uint32_t nowMs);

  // Updates measured WiFi AP client RSSI (negative dBm, e.g. -48)
  void setWifiRssi(int8_t rssiDbm);

  // Updates FC telemetry decoded from CRSF RX
  void updateTelemetry(const FcTelemetry& telem);

  // Copies current FC telemetry and computes fcAlive flag
  FcTelemetry getTelemetry(uint32_t nowMs, bool& outFcAlive);

  // Reads current link quality and armed status for WebSocket telemetry reply
  void getLinkMetrics(uint32_t nowMs, uint8_t& outLq, uint8_t& outRssiMag, bool& outArmed);

 private:
  void expireLocked(uint32_t nowMs);
  void resetLeaseLocked();
  void updateLqLocked(uint32_t nowMs);

  portMUX_TYPE lock_ = portMUX_INITIALIZER_UNLOCKED;
  uint32_t nextSessionId_ = 1;
  uint32_t ownerSessionId_ = 0;
  bool leased_ = false;
  bool hasFrame_ = false;
  uint32_t lastActivityMs_ = 0;
  uint32_t lastFrameMs_ = 0;
  RcControlFrame frame_;

  uint32_t lqWindowStartMs_ = 0;
  uint16_t lqFrameCount_ = 0;
  uint8_t linkQuality_ = 0;
  uint8_t rssiDbmMag_ = 50;

  FcTelemetry telem_;
};

}  // namespace rclink
