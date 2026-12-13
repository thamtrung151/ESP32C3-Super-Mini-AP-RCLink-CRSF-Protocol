#include "rc_state.h"

#include <Arduino.h>
#include <string.h>
#include "config.h"

namespace rclink {

namespace {

inline int32_t elapsedMs(uint32_t nowMs, uint32_t refMs) {
  return static_cast<int32_t>(nowMs - refMs);
}

bool parseSignedInt(const char*& p, const char* end, int32_t minVal, int32_t maxVal, int32_t& out) {
  if (p >= end) return false;
  bool neg = false;
  if (*p == '-') {
    if (minVal >= 0) return false;
    neg = true;
    ++p;
  }
  if (p >= end || *p < '0' || *p > '9') return false;

  uint32_t acc = 0;
  const uint32_t limit = neg ? static_cast<uint32_t>(-minVal) : static_cast<uint32_t>(maxVal);
  while (p < end && *p >= '0' && *p <= '9') {
    const uint32_t digit = static_cast<uint32_t>(*p - '0');
    if (acc > limit / 10u || (acc == limit / 10u && digit > limit % 10u)) {
      return false;
    }
    acc = acc * 10u + digit;
    ++p;
  }

  const int32_t val = neg ? -static_cast<int32_t>(acc) : static_cast<int32_t>(acc);
  if (val < minVal || val > maxVal) return false;
  out = val;
  return true;
}

uint16_t mapSigned1000(int16_t v) {
  if (v < -1000) v = -1000;
  if (v > 1000) v = 1000;
  const int32_t scaled = (static_cast<int32_t>(v) * 800) / 1000;
  return static_cast<uint16_t>(static_cast<int32_t>(CRSF_CH_MID) + scaled);
}

uint16_t mapUnsigned1000(int16_t v) {
  if (v < 0) v = 0;
  if (v > 1000) v = 1000;
  const int32_t scaled = (static_cast<int32_t>(v) * 1600) / 1000;
  return static_cast<uint16_t>(static_cast<int32_t>(CRSF_CH_MIN) + scaled);
}

uint16_t mapPercent(uint8_t v) {
  if (v > 100) v = 100;
  return static_cast<uint16_t>(CRSF_CH_MIN + static_cast<uint16_t>(v) * 16u);
}

}  // namespace

bool RcState::parseControlFrame(const char* text, size_t len, RcControlFrame& out) {
  if (!text || len < 20 || len > 80) return false;
  if (text[0] != 'C' || text[1] != ',') return false;

  const char* p = text + 2;
  const char* end = text + len;

  struct FieldSpec {
    int32_t minVal;
    int32_t maxVal;
  };
  static constexpr FieldSpec kSpecs[10] = {
      {1, 2147483647},  // seq
      {-1000, 1000},    // roll
      {-1000, 1000},    // pitch
      {0, 1000},        // thr
      {-1000, 1000},    // yaw
      {0, 1},           // arm
      {0, 2},           // mode3
      {0, 15},          // auxMask
      {0, 100},         // sl1
      {0, 100},         // sl2
  };

  int32_t vals[10] = {};
  for (size_t i = 0; i < 10; ++i) {
    if (!parseSignedInt(p, end, kSpecs[i].minVal, kSpecs[i].maxVal, vals[i])) {
      return false;
    }
    if (i < 9) {
      if (p >= end || *p != ',') return false;
      ++p;
    } else {
      if (p != end) return false;
    }
  }

  out.seq = static_cast<uint32_t>(vals[0]);
  out.roll = static_cast<int16_t>(vals[1]);
  out.pitch = static_cast<int16_t>(vals[2]);
  out.thr = static_cast<int16_t>(vals[3]);
  out.yaw = static_cast<int16_t>(vals[4]);
  out.arm = static_cast<uint8_t>(vals[5]);
  out.mode3 = static_cast<uint8_t>(vals[6]);
  out.auxMask = static_cast<uint8_t>(vals[7]);
  out.sl1 = static_cast<uint8_t>(vals[8]);
  out.sl2 = static_cast<uint8_t>(vals[9]);
  return true;
}

void RcState::toCrsfChannels(const RcControlFrame& frame, uint16_t outChannels[16]) {
  // AETR1234 order (Betaflight/INAV default)
  outChannels[0] = mapSigned1000(frame.roll);   // CH1 Roll
  outChannels[1] = mapSigned1000(frame.pitch);  // CH2 Pitch
  outChannels[2] = mapUnsigned1000(frame.thr);  // CH3 Throttle (no spring, 0 = 1000 us)
  outChannels[3] = mapSigned1000(frame.yaw);    // CH4 Yaw

  // CH5 AUX1: Button A (ARM 2-pos toggle)
  outChannels[4] = frame.arm ? CRSF_CH_MAX : CRSF_CH_MIN;

  // CH6 AUX2: Button B (Mode 3-pos switch)
  if (frame.mode3 == 0) {
    outChannels[5] = CRSF_CH_MIN;
  } else if (frame.mode3 == 1) {
    outChannels[5] = CRSF_CH_MID;
  } else {
    outChannels[5] = CRSF_CH_MAX;
  }

  // CH7..CH10 AUX3..AUX6: Buttons C..F (2-pos toggles)
  outChannels[6] = (frame.auxMask & 0x01u) ? CRSF_CH_MAX : CRSF_CH_MIN;
  outChannels[7] = (frame.auxMask & 0x02u) ? CRSF_CH_MAX : CRSF_CH_MIN;
  outChannels[8] = (frame.auxMask & 0x04u) ? CRSF_CH_MAX : CRSF_CH_MIN;
  outChannels[9] = (frame.auxMask & 0x08u) ? CRSF_CH_MAX : CRSF_CH_MIN;

  // CH11..CH12 AUX7..AUX8: Sliders 1..2 (0..100%)
  outChannels[10] = mapPercent(frame.sl1);
  outChannels[11] = mapPercent(frame.sl2);

  // CH13..CH16: Neutral center
  outChannels[12] = CRSF_CH_MID;
  outChannels[13] = CRSF_CH_MID;
  outChannels[14] = CRSF_CH_MID;
  outChannels[15] = CRSF_CH_MID;
}

void RcState::resetLeaseLocked() {
  leased_ = false;
  hasFrame_ = false;
  ownerSessionId_ = 0;
  frame_ = RcControlFrame{};
  lqFrameCount_ = 0;
  linkQuality_ = 0;
}

void RcState::expireLocked(uint32_t nowMs) {
  if (!leased_) return;
  if (elapsedMs(nowMs, lastActivityMs_) >= static_cast<int32_t>(RC_LINK_TIMEOUT_MS)) {
    resetLeaseLocked();
  }
}

void RcState::updateLqLocked(uint32_t nowMs) {
  if (!leased_ || !hasFrame_) {
    linkQuality_ = 0;
    lqFrameCount_ = 0;
    lqWindowStartMs_ = nowMs;
    return;
  }
  const int32_t elapsed = elapsedMs(nowMs, lqWindowStartMs_);
  if (elapsed >= 500) {
    // Browser sends at 40 Hz (~20 frames / 500 ms). Scale against 18 to tolerate minor JS jitter.
    uint32_t pct = (static_cast<uint32_t>(lqFrameCount_) * 100u) / 18u;
    if (pct > 100u) pct = 100u;
    linkQuality_ = static_cast<uint8_t>(pct);
    lqFrameCount_ = 0;
    lqWindowStartMs_ = nowMs;
  }
}

uint32_t RcState::claimSession(uint32_t) {
  uint32_t assigned = 0;
  portENTER_CRITICAL(&lock_);
  const uint32_t nowMs = millis();
  expireLocked(nowMs);
  if (!leased_) {
    assigned = nextSessionId_++;
    if (nextSessionId_ == 0) nextSessionId_ = 1;
    ownerSessionId_ = assigned;
    leased_ = true;
    hasFrame_ = false;
    lastActivityMs_ = nowMs;
    lastFrameMs_ = 0;
    frame_ = RcControlFrame{};
    lqWindowStartMs_ = nowMs;
    lqFrameCount_ = 0;
    linkQuality_ = 100;
  }
  portEXIT_CRITICAL(&lock_);
  return assigned;
}

void RcState::releaseSession(uint32_t sessionId) {
  if (sessionId == 0) return;
  portENTER_CRITICAL(&lock_);
  if (leased_ && ownerSessionId_ == sessionId) {
    resetLeaseLocked();
  }
  portEXIT_CRITICAL(&lock_);
}

bool RcState::acceptControl(uint32_t sessionId, const RcControlFrame& incoming, uint32_t,
                            bool& outArmed, bool& outArmBlocked) {
  bool accepted = false;
  outArmed = false;
  outArmBlocked = false;

  portENTER_CRITICAL(&lock_);
  const uint32_t nowMs = millis();
  expireLocked(nowMs);
  if (leased_ && ownerSessionId_ == sessionId) {
    if (!hasFrame_) {
      // First control frame must start disarmed with throttle at 0%
      if (incoming.arm == 0 && incoming.thr == 0) {
        frame_ = incoming;
        hasFrame_ = true;
        lastActivityMs_ = nowMs;
        lastFrameMs_ = nowMs;
        lqWindowStartMs_ = nowMs;
        lqFrameCount_ = 1;
        linkQuality_ = 100;
        accepted = true;
      }
    } else if (incoming.seq > frame_.seq) {
      RcControlFrame next = incoming;
      // Defense-in-depth arming interlock: block 0->1 ARM edge if throttle > 5%
      if (frame_.arm == 0 && next.arm == 1 && next.thr > ARM_MAX_THROTTLE) {
        next.arm = 0;
        outArmBlocked = true;
      }
      frame_ = next;
      lastActivityMs_ = nowMs;
      lastFrameMs_ = nowMs;
      if (lqFrameCount_ < 65535u) ++lqFrameCount_;
      updateLqLocked(nowMs);
      accepted = true;
    }
    outArmed = frame_.arm != 0;
  }
  portEXIT_CRITICAL(&lock_);
  return accepted;
}

void RcState::tick(uint32_t) {
  portENTER_CRITICAL(&lock_);
  const uint32_t nowMs = millis();
  expireLocked(nowMs);
  updateLqLocked(nowMs);
  portEXIT_CRITICAL(&lock_);
}

RcSnapshot RcState::snapshot(uint32_t) {
  RcSnapshot snap;
  portENTER_CRITICAL(&lock_);
  const uint32_t nowMs = millis();
  expireLocked(nowMs);
  updateLqLocked(nowMs);
  snap.linkActive = leased_ && hasFrame_ &&
                    (elapsedMs(nowMs, lastFrameMs_) < static_cast<int32_t>(RC_LINK_TIMEOUT_MS));
  if (snap.linkActive) {
    snap.frame = frame_;
    snap.linkQuality = linkQuality_;
    snap.rssiDbmMag = rssiDbmMag_;
    snap.lastFrameMs = lastFrameMs_;
  }
  portEXIT_CRITICAL(&lock_);
  return snap;
}

void RcState::setWifiRssi(int8_t rssiDbm) {
  uint8_t mag = 50;
  if (rssiDbm >= 0) {
    mag = 0;
  } else if (rssiDbm < -127) {
    mag = 127;
  } else {
    mag = static_cast<uint8_t>(-rssiDbm);
  }
  portENTER_CRITICAL(&lock_);
  rssiDbmMag_ = mag;
  portEXIT_CRITICAL(&lock_);
}

void RcState::updateTelemetry(const FcTelemetry& telem) {
  portENTER_CRITICAL(&lock_);
  telem_ = telem;
  portEXIT_CRITICAL(&lock_);
}

FcTelemetry RcState::getTelemetry(uint32_t, bool& outFcAlive) {
  FcTelemetry copy;
  uint32_t nowMs = 0;
  portENTER_CRITICAL(&lock_);
  nowMs = millis();
  copy = telem_;
  portEXIT_CRITICAL(&lock_);
  outFcAlive = (copy.rxFrames > 0) &&
               (elapsedMs(nowMs, copy.lastFrameMs) < static_cast<int32_t>(TELEM_STALE_MS));
  return copy;
}

void RcState::getLinkMetrics(uint32_t, uint8_t& outLq, uint8_t& outRssiMag, bool& outArmed) {
  portENTER_CRITICAL(&lock_);
  const uint32_t nowMs = millis();
  expireLocked(nowMs);
  updateLqLocked(nowMs);
  outLq = (leased_ && hasFrame_) ? linkQuality_ : 0;
  outRssiMag = rssiDbmMag_;
  outArmed = (leased_ && hasFrame_) && (frame_.arm != 0);
  portEXIT_CRITICAL(&lock_);
}

}  // namespace rclink
