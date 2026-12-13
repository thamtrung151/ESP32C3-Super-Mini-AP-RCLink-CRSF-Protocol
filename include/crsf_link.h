#pragma once

#include <Arduino.h>
#include <HardwareSerial.h>
#include <stdint.h>
#include "rc_state.h"

namespace rclink {

// CRSF addresses & frame types
constexpr uint8_t CRSF_ADDR_BROADCAST = 0x00;
constexpr uint8_t CRSF_ADDR_FLIGHT_CONTROLLER = 0xC8;
constexpr uint8_t CRSF_ADDR_RADIO_TRANSMITTER = 0xEA;
constexpr uint8_t CRSF_ADDR_CRSF_RECEIVER = 0xEC;
constexpr uint8_t CRSF_ADDR_CRSF_TRANSMITTER = 0xEE;

constexpr uint8_t CRSF_FRAMETYPE_BATTERY_SENSOR = 0x08;
constexpr uint8_t CRSF_FRAMETYPE_LINK_STATISTICS = 0x14;
constexpr uint8_t CRSF_FRAMETYPE_RC_CHANNELS_PACKED = 0x16;
constexpr uint8_t CRSF_FRAMETYPE_FLIGHT_MODE = 0x21;

constexpr size_t CRSF_MAX_FRAME_SIZE = 64;

class CrsfLink {
 public:
  explicit CrsfLink(HardwareSerial& serial);

  void begin();
  void sendRcChannels(const uint16_t channels[16]);
  void sendLinkStatistics(uint8_t rssiDbmMag, uint8_t lqPct);

  // Drains incoming UART bytes from FC and updates telemetry state.
  // Returns true if a new valid CRSF telemetry frame was decoded.
  bool pollTelemetry(FcTelemetry& telem, uint32_t nowMs);

  static uint8_t crc8(const uint8_t* data, size_t len);

 private:
  static bool isValidSyncByte(uint8_t byte);
  void shiftToNextSync();
  void decodeFrame(const uint8_t* frame, size_t totalLen, FcTelemetry& telem, uint32_t nowMs);

  HardwareSerial& serial_;
  uint8_t rxBuf_[CRSF_MAX_FRAME_SIZE] = {};
  size_t rxPos_ = 0;
  uint32_t lastRxByteMs_ = 0;
};

}  // namespace rclink
