#include "crsf_link.h"

#include <string.h>
#include "config.h"

namespace rclink {

CrsfLink::CrsfLink(HardwareSerial& serial) : serial_(serial) {}

void CrsfLink::begin() {
  serial_.setRxBufferSize(256);
  // HardwareSerial::begin(baud, config, rxPin, txPin)
  serial_.begin(CRSF_BAUDRATE, SERIAL_8N1, CRSF_RX_PIN, CRSF_TX_PIN);
  rxPos_ = 0;
  lastRxByteMs_ = 0;
}

uint8_t CrsfLink::crc8(const uint8_t* data, size_t len) {
  uint8_t crc = 0;
  for (size_t i = 0; i < len; ++i) {
    crc ^= data[i];
    for (uint8_t bit = 0; bit < 8; ++bit) {
      if (crc & 0x80u) {
        crc = static_cast<uint8_t>((crc << 1) ^ 0xD5u);
      } else {
        crc = static_cast<uint8_t>(crc << 1);
      }
    }
  }
  return crc;
}

void CrsfLink::sendRcChannels(const uint16_t channels[16]) {
  // Total = 1(sync) + 1(len=24) + 1(type=0x16) + 22(payload) + 1(crc) = 26 bytes
  uint8_t frame[26];
  frame[0] = CRSF_ADDR_FLIGHT_CONTROLLER;
  frame[1] = 24;
  frame[2] = CRSF_FRAMETYPE_RC_CHANNELS_PACKED;

  uint32_t bitBuf = 0;
  uint8_t bitCount = 0;
  size_t outIdx = 3;

  for (size_t i = 0; i < 16; ++i) {
    uint16_t v = channels[i] & 0x07FFu;
    bitBuf |= static_cast<uint32_t>(v) << bitCount;
    bitCount += 11;
    while (bitCount >= 8) {
      frame[outIdx++] = static_cast<uint8_t>(bitBuf & 0xFFu);
      bitBuf >>= 8;
      bitCount -= 8;
    }
  }

  frame[25] = crc8(&frame[2], 23);
  serial_.write(frame, sizeof(frame));
}

void CrsfLink::sendLinkStatistics(uint8_t rssiDbmMag, uint8_t lqPct) {
  // Total = 1(sync) + 1(len=12) + 1(type=0x14) + 10(payload) + 1(crc) = 14 bytes
  uint8_t frame[14];
  frame[0] = CRSF_ADDR_FLIGHT_CONTROLLER;
  frame[1] = 12;
  frame[2] = CRSF_FRAMETYPE_LINK_STATISTICS;

  const uint8_t rssi = (rssiDbmMag > 120u) ? 120u : rssiDbmMag;
  const uint8_t lq = (lqPct > 100u) ? 100u : lqPct;
  const int8_t snr = (lq >= 90u) ? 10 : ((lq >= 60u) ? 5 : 0);

  frame[3] = rssi;                        // uplink_RSSI_1 (-dBm)
  frame[4] = 0;                           // uplink_RSSI_2
  frame[5] = lq;                          // uplink_Link_quality (%)
  frame[6] = static_cast<uint8_t>(snr);   // uplink_SNR (dB)
  frame[7] = 0;                           // active_antenna
  frame[8] = 2;                           // rf_Mode (standard 150Hz/high-rate CRSF)
  frame[9] = 2;                           // uplink_TX_Power (2 = 25mW / nominal)
  frame[10] = rssi;                       // downlink_RSSI
  frame[11] = lq;                         // downlink_Link_quality
  frame[12] = static_cast<uint8_t>(snr);  // downlink_SNR

  frame[13] = crc8(&frame[2], 11);
  serial_.write(frame, sizeof(frame));
}

bool CrsfLink::isValidSyncByte(uint8_t byte) {
  return byte == CRSF_ADDR_FLIGHT_CONTROLLER ||
         byte == CRSF_ADDR_RADIO_TRANSMITTER ||
         byte == CRSF_ADDR_CRSF_RECEIVER ||
         byte == CRSF_ADDR_CRSF_TRANSMITTER;
}

void CrsfLink::shiftToNextSync() {
  if (rxPos_ <= 1) {
    rxPos_ = 0;
    return;
  }
  for (size_t i = 1; i < rxPos_; ++i) {
    if (isValidSyncByte(rxBuf_[i])) {
      const size_t remaining = rxPos_ - i;
      memmove(rxBuf_, rxBuf_ + i, remaining);
      rxPos_ = remaining;
      return;
    }
  }
  rxPos_ = 0;
}

void CrsfLink::decodeFrame(const uint8_t* frame, size_t totalLen, FcTelemetry& telem,
                           uint32_t nowMs) {
  if (totalLen < 4) return;
  const uint8_t type = frame[2];
  const uint8_t* payload = frame + 3;
  const size_t payloadLen = totalLen - 4;  // subtract sync, len, type, crc

  telem.lastFrameMs = nowMs;
  ++telem.rxFrames;

  if (type == CRSF_FRAMETYPE_BATTERY_SENSOR && payloadLen >= 8) {
    // Big-endian: voltage (0.1 V), current (0.1 A), capacity (24-bit mAh), remaining (%)
    telem.voltageDeciV = (static_cast<uint16_t>(payload[0]) << 8) | payload[1];
    telem.currentDeciA = (static_cast<uint16_t>(payload[2]) << 8) | payload[3];
    telem.capacityMah = (static_cast<uint32_t>(payload[4]) << 16) |
                        (static_cast<uint32_t>(payload[5]) << 8) | payload[6];
    telem.remainingPct = (payload[7] <= 100u) ? payload[7] : 100u;
    telem.validBattery = true;
  } else if (type == CRSF_FRAMETYPE_FLIGHT_MODE && payloadLen >= 1) {
    size_t out = 0;
    for (size_t i = 0; i < payloadLen && out < sizeof(telem.flightMode) - 1; ++i) {
      const uint8_t ch = payload[i];
      if (ch == 0) break;
      if (ch >= 0x20 && ch <= 0x7E && ch != '"' && ch != '\\') {
        telem.flightMode[out++] = static_cast<char>(ch);
      }
    }
    telem.flightMode[out] = '\0';
    telem.validMode = (out > 0);
  }
}

bool CrsfLink::pollTelemetry(FcTelemetry& telem, uint32_t nowMs) {
  bool decodedAny = false;

  // Discard stale partial frames if UART has been silent for > 20 ms
  if (rxPos_ > 0 && static_cast<uint32_t>(nowMs - lastRxByteMs_) > 20u) {
    rxPos_ = 0;
  }

  while (serial_.available() > 0) {
    const int raw = serial_.read();
    if (raw < 0) break;
    const uint8_t b = static_cast<uint8_t>(raw);
    lastRxByteMs_ = nowMs;

    if (rxPos_ == 0) {
      if (!isValidSyncByte(b)) continue;
      rxBuf_[rxPos_++] = b;
      continue;
    }

    rxBuf_[rxPos_++] = b;

    // Validate length byte as soon as we have sync + len
    while (rxPos_ >= 2) {
      const uint8_t frameLen = rxBuf_[1];
      if (frameLen < 2 || frameLen > (CRSF_MAX_FRAME_SIZE - 2)) {
        shiftToNextSync();
        continue;
      }

      const size_t expectedTotal = static_cast<size_t>(frameLen) + 2u;
      if (rxPos_ < expectedTotal) {
        break;  // Wait for more bytes
      }

      const uint8_t computedCrc = crc8(&rxBuf_[2], frameLen - 1u);
      const uint8_t wireCrc = rxBuf_[expectedTotal - 1u];

      if (computedCrc == wireCrc) {
        decodeFrame(rxBuf_, expectedTotal, telem, nowMs);
        decodedAny = true;
        if (rxPos_ > expectedTotal) {
          const size_t leftover = rxPos_ - expectedTotal;
          memmove(rxBuf_, rxBuf_ + expectedTotal, leftover);
          rxPos_ = leftover;
        } else {
          rxPos_ = 0;
        }
      } else {
        shiftToNextSync();
      }
    }
  }

  return decodedAny;
}

}  // namespace rclink
