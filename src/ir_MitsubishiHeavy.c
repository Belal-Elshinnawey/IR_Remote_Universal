// Copyright 2019 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_MitsubishiHeavy.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kMitsubishiHeavyHdrMark    3140
#define kMitsubishiHeavyHdrSpace   1630
#define kMitsubishiHeavyBitMark     370
#define kMitsubishiHeavyOneSpace    420
#define kMitsubishiHeavyZeroSpace  1220
#define kMitsubishiHeavyGap       kDefaultMessageGap
#define kMitsubishiHeavyFreq         38

static const uint8_t kMitsubishiHeavyZmsSig[kMitsubishiHeavySigLength] = {
  0xAD, 0x51, 0x3C, 0xE5, 0x1A};
static const uint8_t kMitsubishiHeavyZjsSig[kMitsubishiHeavySigLength] = {
  0xAD, 0x51, 0x3C, 0xD9, 0x26};

void sendMitsubishiHeavy88(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                           const uint16_t repeat) {
  if (nbytes < kMitsubishiHeavy88StateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kMitsubishiHeavyHdrMark, kMitsubishiHeavyHdrSpace,
               kMitsubishiHeavyBitMark, kMitsubishiHeavyOneSpace,
               kMitsubishiHeavyBitMark, kMitsubishiHeavyZeroSpace,
               kMitsubishiHeavyBitMark, kMitsubishiHeavyGap,
               data, nbytes, kMitsubishiHeavyFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendMitsubishiHeavy152(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                            const uint16_t repeat) {
  if (nbytes < kMitsubishiHeavy152StateLength) {
      return;
  }
  sendMitsubishiHeavy88(sctx, data, nbytes, repeat);
}

bool mhValidChecksum(const uint8_t *state, const uint16_t length) {
  if (length < kMitsubishiHeavySigLength) {
      return true;
  }
  const uint8_t kOffset = kMitsubishiHeavySigLength - 2;
  return checkInvertedBytePairs(state + kOffset, length - kOffset);
}

bool mhCheckSig(const uint8_t *state, const uint8_t *sig) {
  for (uint8_t i = 0; i < kMitsubishiHeavySigLength; i++) {
    if (state[i] != sig[i]) {
        return false;
    }
  }
  return true;
}

bool decodeMitsubishiHeavy(decode_results *results, uint16_t offset,
                           const uint16_t nbits, const bool strict) {
  if (strict) {
    switch (nbits) {
      case kMitsubishiHeavy88Bits:
      case kMitsubishiHeavy152Bits: break;
      default: return false;
    }
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, nbits,
                                kMitsubishiHeavyHdrMark,
                                kMitsubishiHeavyHdrSpace,
                                kMitsubishiHeavyBitMark,
                                kMitsubishiHeavyOneSpace,
                                kMitsubishiHeavyBitMark,
                                kMitsubishiHeavyZeroSpace,
                                kMitsubishiHeavyBitMark,
                                kMitsubishiHeavyGap, true,
                                kUseDefTol, 0, false);
  if (!used) {
      return false;
  }

  switch (nbits) {
    case kMitsubishiHeavy88Bits:
      if (strict && !(mhCheckSig(results->state, kMitsubishiHeavyZjsSig) &&
                      mhValidChecksum(results->state,
                                      kMitsubishiHeavy88StateLength))) {
        return false;
      }
      results->decode_type = MITSUBISHI_HEAVY_88;
      break;
    case kMitsubishiHeavy152Bits:
      if (strict && !(mhCheckSig(results->state, kMitsubishiHeavyZmsSig) &&
                      mhValidChecksum(results->state,
                                      kMitsubishiHeavy152StateLength))) {
        return false;
      }
      results->decode_type = MITSUBISHI_HEAVY_152;
      break;
    default:
      return false;
  }

  results->bits = nbits;
  return true;
}

void mhAppendStr(char *buf, size_t cap, const char *s) {
  strncat(buf, s, cap - strlen(buf) - 1);
}

void mitsubishiHeavy152Checksum(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  const uint8_t kOffset = kMitsubishiHeavySigLength - 2;
  invertBytePairs(MitsubishiHeavy152_->raw + kOffset,
                  kMitsubishiHeavy152StateLength - kOffset);
}

void IRMitsubishiHeavy152Ac(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                            const bool use_modulation) {
  (void)pin;
  (void)inverted;
  (void)use_modulation;
}

void mitsubishiHeavy152Begin(void) { return; }

void mitsubishiHeavy152Send(ir_send_ctx_t *sctx, MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint16_t repeat) {
  uint8_t tmp[kMitsubishiHeavy152StateLength];

  mitsubishiHeavy152GetRaw(MitsubishiHeavy152_, tmp);

  sendMitsubishiHeavy152(sctx, tmp,
                         kMitsubishiHeavy152StateLength, repeat);
}

void mitsubishiHeavy152StateReset(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  memcpy(MitsubishiHeavy152_->raw, kMitsubishiHeavyZmsSig,
         kMitsubishiHeavySigLength);
  for (uint8_t i = kMitsubishiHeavySigLength;
       i < kMitsubishiHeavy152StateLength - 3; i += 2) {
    MitsubishiHeavy152_->raw[i] = 0;
  }
  MitsubishiHeavy152_->raw[17] = 0x80;
}

void mitsubishiHeavy152GetRaw(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, uint8_t *output) {
  mitsubishiHeavy152Checksum(MitsubishiHeavy152_);

  memcpy(output, MitsubishiHeavy152_->raw, kMitsubishiHeavy152StateLength);
}

void mitsubishiHeavy152SetRaw(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t *data) {
  memcpy(MitsubishiHeavy152_->raw, data, kMitsubishiHeavy152StateLength);
}

void mitsubishiHeavy152On(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) { mitsubishiHeavy152SetPower(MitsubishiHeavy152_, true); }
void mitsubishiHeavy152Off(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) { mitsubishiHeavy152SetPower(MitsubishiHeavy152_, false); }

void mitsubishiHeavy152SetPower(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  MitsubishiHeavy152_->Power = on;
}

bool mitsubishiHeavy152GetPower(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Power;
}

void mitsubishiHeavy152SetTemp(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t temp) {
  uint8_t newtemp = temp;
  newtemp = MIN(newtemp, kMitsubishiHeavyMaxTemp);
  newtemp = MAX(newtemp, kMitsubishiHeavyMinTemp);
  MitsubishiHeavy152_->Temp = newtemp - kMitsubishiHeavyMinTemp;
}

uint8_t mitsubishiHeavy152GetTemp(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Temp + kMitsubishiHeavyMinTemp;
}

void mitsubishiHeavy152SetFan(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t speed) {
  uint8_t newspeed = speed;
  switch (speed) {
    case kMitsubishiHeavy152FanLow:
    case kMitsubishiHeavy152FanMed:
    case kMitsubishiHeavy152FanHigh:
    case kMitsubishiHeavy152FanMax:
    case kMitsubishiHeavy152FanEcono:
    case kMitsubishiHeavy152FanTurbo: break;
    default: newspeed = kMitsubishiHeavy152FanAuto;
  }
  MitsubishiHeavy152_->Fan = newspeed;
}

uint8_t mitsubishiHeavy152GetFan(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Fan;
}

void mitsubishiHeavy152SetMode(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t mode) {
  uint8_t newmode = mode;
  switch (mode) {
    case kMitsubishiHeavyCool:
    case kMitsubishiHeavyDry:
    case kMitsubishiHeavyFan:
    case kMitsubishiHeavyHeat:
      break;
    default:
      newmode = kMitsubishiHeavyAuto;
  }
  MitsubishiHeavy152_->Mode = newmode;
}

uint8_t mitsubishiHeavy152GetMode(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Mode;
}

void mitsubishiHeavy152SetSwingVertical(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t pos) {
  MitsubishiHeavy152_->SwingV = MIN(pos, kMitsubishiHeavy152SwingVOff);
}

uint8_t mitsubishiHeavy152GetSwingVertical(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->SwingV;
}

void mitsubishiHeavy152SetSwingHorizontal(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t pos) {
  MitsubishiHeavy152_->SwingH = MIN(pos, kMitsubishiHeavy152SwingHOff);
}

uint8_t mitsubishiHeavy152GetSwingHorizontal(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->SwingH;
}

void mitsubishiHeavy152SetNight(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  MitsubishiHeavy152_->Night = on;
}

bool mitsubishiHeavy152GetNight(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Night;
}

void mitsubishiHeavy152Set3D(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  if (on) {
    MitsubishiHeavy152_->Three = 1;
    MitsubishiHeavy152_->D = 1;
  } else {
    MitsubishiHeavy152_->Three = 0;
    MitsubishiHeavy152_->D = 0;
  }
}

bool mitsubishiHeavy152Get3D(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Three && MitsubishiHeavy152_->D;
}

void mitsubishiHeavy152SetSilent(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  MitsubishiHeavy152_->Silent = on;
}

bool mitsubishiHeavy152GetSilent(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Silent;
}

void mitsubishiHeavy152SetFilter(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  MitsubishiHeavy152_->Filter = on;
}

bool mitsubishiHeavy152GetFilter(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Filter;
}

void mitsubishiHeavy152SetClean(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  MitsubishiHeavy152_->Filter = on;
  MitsubishiHeavy152_->Clean = on;
}

bool mitsubishiHeavy152GetClean(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Clean && MitsubishiHeavy152_->Filter;
}

void mitsubishiHeavy152SetTurbo(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  if (on) {
    mitsubishiHeavy152SetFan(MitsubishiHeavy152_, kMitsubishiHeavy152FanTurbo);
  }
  else if (mitsubishiHeavy152GetTurbo(MitsubishiHeavy152_)) {
    mitsubishiHeavy152SetFan(MitsubishiHeavy152_, kMitsubishiHeavy152FanAuto);
  }
}

bool mitsubishiHeavy152GetTurbo(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Fan == kMitsubishiHeavy152FanTurbo;
}

void mitsubishiHeavy152SetEcono(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on) {
  if (on) {
    mitsubishiHeavy152SetFan(MitsubishiHeavy152_, kMitsubishiHeavy152FanEcono);
  }
  else if (mitsubishiHeavy152GetEcono(MitsubishiHeavy152_)) {
    mitsubishiHeavy152SetFan(MitsubishiHeavy152_, kMitsubishiHeavy152FanAuto);
  }
}

bool mitsubishiHeavy152GetEcono(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  return MitsubishiHeavy152_->Fan == kMitsubishiHeavy152FanEcono;
}

bool mitsubishiHeavy152CheckZmsSig(const uint8_t *state) {
  for (uint8_t i = 0; i < kMitsubishiHeavySigLength; i++) {
    if (state[i] != kMitsubishiHeavyZmsSig[i]) {
        return false;
    }
  }
  return true;
}

bool mitsubishiHeavy152ValidChecksum(const uint8_t *state,
                                     const uint16_t length) {
  if (length < kMitsubishiHeavySigLength) {
      return true;
  }
  const uint8_t kOffset = kMitsubishiHeavySigLength - 2;
  return checkInvertedBytePairs(state + kOffset, length - kOffset);
}

uint8_t mitsubishiHeavy152ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kMitsubishiHeavyCool;
    case kHeatOpMode: return kMitsubishiHeavyHeat;
    case kDryOpMode:  return kMitsubishiHeavyDry;
    case kFanOpMode:  return kMitsubishiHeavyFan;
    default:          return kMitsubishiHeavyAuto;
  }
}

uint8_t mitsubishiHeavy152ConvertFan(const fanspeed_t speed) {
  switch (speed) {

    case kMinFanSpeed:    return kMitsubishiHeavy152FanEcono;
    case kLowFanSpeed:    return kMitsubishiHeavy152FanLow;
    case kMediumFanSpeed: return kMitsubishiHeavy152FanMed;
    case kHighFanSpeed:   return kMitsubishiHeavy152FanHigh;
    case kMaxFanSpeed:    return kMitsubishiHeavy152FanMax;
    default:              return kMitsubishiHeavy152FanAuto;
  }
}

uint8_t mitsubishiHeavy152ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kAutoSwingV:    return kMitsubishiHeavy152SwingVAuto;
    case kHighestSwingV: return kMitsubishiHeavy152SwingVHighest;
    case kHighSwingV:    return kMitsubishiHeavy152SwingVHigh;
    case kMiddleSwingV:  return kMitsubishiHeavy152SwingVMiddle;
    case kLowSwingV:     return kMitsubishiHeavy152SwingVLow;
    case kLowestSwingV:  return kMitsubishiHeavy152SwingVLowest;
    default:             return kMitsubishiHeavy152SwingVOff;
  }
}

uint8_t mitsubishiHeavy152ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kAutoSwingH:     return kMitsubishiHeavy152SwingHAuto;
    case kLeftMaxSwingH:  return kMitsubishiHeavy152SwingHLeftMax;
    case kLeftSwingH:     return kMitsubishiHeavy152SwingHLeft;
    case kMiddleSwingH:   return kMitsubishiHeavy152SwingHMiddle;
    case kRightSwingH:    return kMitsubishiHeavy152SwingHRight;
    case kRightMaxSwingH: return kMitsubishiHeavy152SwingHRightMax;
    default:              return kMitsubishiHeavy152SwingHOff;
  }
}

opmode_t mitsubishiHeavy152ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kMitsubishiHeavyCool: return kCoolOpMode;
    case kMitsubishiHeavyHeat: return kHeatOpMode;
    case kMitsubishiHeavyDry:  return kDryOpMode;
    case kMitsubishiHeavyFan:  return kFanOpMode;
    default:                   return kAutoOpMode;
  }
}

fanspeed_t mitsubishiHeavy152ToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kMitsubishiHeavy152FanMax:   return kMaxFanSpeed;
    case kMitsubishiHeavy152FanHigh:  return kHighFanSpeed;
    case kMitsubishiHeavy152FanMed:   return kMediumFanSpeed;
    case kMitsubishiHeavy152FanLow:   return kLowFanSpeed;
    case kMitsubishiHeavy152FanEcono: return kMinFanSpeed;
    default:                          return kAutoFanSpeed;
  }
}

swingh_t mitsubishiHeavy152ToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kMitsubishiHeavy152SwingHLeftMax:  return kLeftMaxSwingH;
    case kMitsubishiHeavy152SwingHLeft:     return kLeftSwingH;
    case kMitsubishiHeavy152SwingHMiddle:   return kMiddleSwingH;
    case kMitsubishiHeavy152SwingHRight:    return kRightSwingH;
    case kMitsubishiHeavy152SwingHRightMax: return kRightMaxSwingH;
    case kMitsubishiHeavy152SwingHOff:      return kOffSwingH;
    default:                                return kAutoSwingH;
  }
}

swingv_t mitsubishiHeavy152ToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kMitsubishiHeavy152SwingVHighest: return kHighestSwingV;
    case kMitsubishiHeavy152SwingVHigh:    return kHighSwingV;
    case kMitsubishiHeavy152SwingVMiddle:  return kMiddleSwingV;
    case kMitsubishiHeavy152SwingVLow:     return kLowSwingV;
    case kMitsubishiHeavy152SwingVLowest:  return kLowestSwingV;
    case kMitsubishiHeavy152SwingVOff:     return kOffSwingV;
    default:                               return kAutoSwingV;
  }
}

state_t mitsubishiHeavy152ToCommon(MitsubishiHeavy152Protocol *MitsubishiHeavy152_) {
  state_t result = {};
  result.protocol = MITSUBISHI_HEAVY_152;
  result.model = -1;
  result.power = MitsubishiHeavy152_->Power;
  result.mode = mitsubishiHeavy152ToCommonMode(MitsubishiHeavy152_->Mode);
  result.celsius = true;
  result.degrees = mitsubishiHeavy152GetTemp(MitsubishiHeavy152_);
  result.fanspeed = mitsubishiHeavy152ToCommonFanSpeed(MitsubishiHeavy152_->Fan);
  result.swingv = mitsubishiHeavy152ToCommonSwingV(MitsubishiHeavy152_->SwingV);
  result.swingh = mitsubishiHeavy152ToCommonSwingH(MitsubishiHeavy152_->SwingH);
  result.turbo = mitsubishiHeavy152GetTurbo(MitsubishiHeavy152_);
  result.econo = mitsubishiHeavy152GetEcono(MitsubishiHeavy152_);
  result.clean = mitsubishiHeavy152GetClean(MitsubishiHeavy152_);
  result.quiet = MitsubishiHeavy152_->Silent;
  result.filter = MitsubishiHeavy152_->Filter;
  result.sleep = MitsubishiHeavy152_->Night ? 0 : -1;

  result.light = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void mitsubishiHeavy152ToString(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, char *buf, size_t cap) {
  addBoolToString(buf, cap, MitsubishiHeavy152_->Power, kPowerStr, false);
  addModeToString(buf, cap, MitsubishiHeavy152_->Mode, kMitsubishiHeavyAuto,
                  kMitsubishiHeavyCool, kMitsubishiHeavyHeat,
                  kMitsubishiHeavyDry, kMitsubishiHeavyFan);
  addTempToString(buf, cap, mitsubishiHeavy152GetTemp(MitsubishiHeavy152_), true, true);
  addIntToString(buf, cap, MitsubishiHeavy152_->Fan, kFanStr, true);
  mhAppendStr(buf, cap, kSpaceLBraceStr);
  switch (MitsubishiHeavy152_->Fan) {
    case kMitsubishiHeavy152FanAuto:  mhAppendStr(buf, cap, kAutoStr); break;
    case kMitsubishiHeavy152FanHigh:  mhAppendStr(buf, cap, kHighStr); break;
    case kMitsubishiHeavy152FanLow:   mhAppendStr(buf, cap, kLowStr); break;
    case kMitsubishiHeavy152FanMed:   mhAppendStr(buf, cap, kMedStr); break;
    case kMitsubishiHeavy152FanMax:   mhAppendStr(buf, cap, kMaxStr); break;
    case kMitsubishiHeavy152FanEcono: mhAppendStr(buf, cap, kEconoStr); break;
    case kMitsubishiHeavy152FanTurbo: mhAppendStr(buf, cap, kTurboStr); break;
    default:                          mhAppendStr(buf, cap, kUnknownStr);
  }
  mhAppendStr(buf, cap, ")");
  addSwingVToString(buf, cap, MitsubishiHeavy152_->SwingV,
                    kMitsubishiHeavy152SwingVAuto,
                    kMitsubishiHeavy152SwingVHighest,
                    kMitsubishiHeavy152SwingVHigh,
                    kMitsubishiHeavy152SwingVAuto,
                    kMitsubishiHeavy152SwingVMiddle,
                    kMitsubishiHeavy152SwingVAuto,
                    kMitsubishiHeavy152SwingVLow,
                    kMitsubishiHeavy152SwingVLowest,
                    kMitsubishiHeavy152SwingVOff,

                    kMitsubishiHeavy152SwingVAuto,
                    kMitsubishiHeavy152SwingVAuto,
                    kMitsubishiHeavy152SwingVAuto);
  addSwingHToString(buf, cap, MitsubishiHeavy152_->SwingH,
                    kMitsubishiHeavy152SwingHAuto,
                    kMitsubishiHeavy152SwingHLeftMax,
                    kMitsubishiHeavy152SwingHLeft,
                    kMitsubishiHeavy152SwingHMiddle,
                    kMitsubishiHeavy152SwingHRight,
                    kMitsubishiHeavy152SwingHRightMax,
                    kMitsubishiHeavy152SwingHOff,
                    kMitsubishiHeavy152SwingHLeftRight,
                    kMitsubishiHeavy152SwingHRightLeft,

                    kMitsubishiHeavy152SwingHAuto,
                    kMitsubishiHeavy152SwingHAuto);
  addBoolToString(buf, cap, MitsubishiHeavy152_->Silent, kSilentStr, true);
  addBoolToString(buf, cap, mitsubishiHeavy152GetTurbo(MitsubishiHeavy152_), kTurboStr, true);
  addBoolToString(buf, cap, mitsubishiHeavy152GetEcono(MitsubishiHeavy152_), kEconoStr, true);
  addBoolToString(buf, cap, MitsubishiHeavy152_->Night, kNightStr, true);
  addBoolToString(buf, cap, MitsubishiHeavy152_->Filter, kFilterStr, true);
  addBoolToString(buf, cap, mitsubishiHeavy152Get3D(MitsubishiHeavy152_), k3DStr, true);
  addBoolToString(buf, cap, mitsubishiHeavy152GetClean(MitsubishiHeavy152_), kCleanStr, true);
}

void mitsubishiHeavy88Checksum(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  const uint8_t kOffset = kMitsubishiHeavySigLength - 2;
  invertBytePairs(MitsubishiHeavy88_->raw + kOffset,
                  kMitsubishiHeavy88StateLength - kOffset);
}

void IRMitsubishiHeavy88Ac(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                           const bool use_modulation) {
  (void)pin;
  (void)inverted;
  (void)use_modulation;
}

void mitsubishiHeavy88Begin(void) { return; }

void mitsubishiHeavy88Send(ir_send_ctx_t *sctx, MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint16_t repeat) {
  uint8_t tmp[kMitsubishiHeavy88StateLength];

  mitsubishiHeavy88GetRaw(MitsubishiHeavy88_, tmp);

  sendMitsubishiHeavy88(sctx, tmp,
                        kMitsubishiHeavy88StateLength, repeat);
}

void mitsubishiHeavy88StateReset(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  memcpy(MitsubishiHeavy88_->raw, kMitsubishiHeavyZjsSig,
         kMitsubishiHeavySigLength);
  for (uint8_t i = kMitsubishiHeavySigLength;
       i < kMitsubishiHeavy88StateLength; i++) {
    MitsubishiHeavy88_->raw[i] = 0;
  }
}

void mitsubishiHeavy88GetRaw(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, uint8_t *output) {
  mitsubishiHeavy88Checksum(MitsubishiHeavy88_);

  memcpy(output, MitsubishiHeavy88_->raw, kMitsubishiHeavy88StateLength);
}

void mitsubishiHeavy88SetRaw(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t *data) {
  memcpy(MitsubishiHeavy88_->raw, data, kMitsubishiHeavy88StateLength);
}

void mitsubishiHeavy88On(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) { mitsubishiHeavy88SetPower(MitsubishiHeavy88_, true); }
void mitsubishiHeavy88Off(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) { mitsubishiHeavy88SetPower(MitsubishiHeavy88_, false); }

void mitsubishiHeavy88SetPower(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on) {
  MitsubishiHeavy88_->Power = on;
}

bool mitsubishiHeavy88GetPower(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Power;
}

void mitsubishiHeavy88SetTemp(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t temp) {
  uint8_t newtemp = temp;
  newtemp = MIN(newtemp, kMitsubishiHeavyMaxTemp);
  newtemp = MAX(newtemp, kMitsubishiHeavyMinTemp);
  MitsubishiHeavy88_->Temp = newtemp - kMitsubishiHeavyMinTemp;
}

uint8_t mitsubishiHeavy88GetTemp(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Temp + kMitsubishiHeavyMinTemp;
}

void mitsubishiHeavy88SetFan(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t speed) {
  uint8_t newspeed = speed;
  switch (speed) {
    case kMitsubishiHeavy88FanLow:
    case kMitsubishiHeavy88FanMed:
    case kMitsubishiHeavy88FanHigh:
    case kMitsubishiHeavy88FanTurbo:
    case kMitsubishiHeavy88FanEcono: break;
    default: newspeed = kMitsubishiHeavy88FanAuto;
  }
  MitsubishiHeavy88_->Fan = newspeed;
}

uint8_t mitsubishiHeavy88GetFan(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Fan;
}

void mitsubishiHeavy88SetMode(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t mode) {
  uint8_t newmode = mode;
  switch (mode) {
    case kMitsubishiHeavyCool:
    case kMitsubishiHeavyDry:
    case kMitsubishiHeavyFan:
    case kMitsubishiHeavyHeat:
      break;
    default:
      newmode = kMitsubishiHeavyAuto;
  }
  MitsubishiHeavy88_->Mode = newmode;
}

uint8_t mitsubishiHeavy88GetMode(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Mode;
}

void mitsubishiHeavy88SetSwingVertical(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t pos) {
  uint8_t newpos;
  switch (pos) {
    case kMitsubishiHeavy88SwingVAuto:
    case kMitsubishiHeavy88SwingVHighest:
    case kMitsubishiHeavy88SwingVHigh:
    case kMitsubishiHeavy88SwingVMiddle:
    case kMitsubishiHeavy88SwingVLow:
    case kMitsubishiHeavy88SwingVLowest: newpos = pos; break;
    default: newpos = kMitsubishiHeavy88SwingVOff;
  }
  MitsubishiHeavy88_->SwingV5 = newpos;
  MitsubishiHeavy88_->SwingV7 = (newpos >> kMitsubishiHeavy88SwingVByte5Size);
}

uint8_t mitsubishiHeavy88GetSwingVertical(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->SwingV5 |
         (MitsubishiHeavy88_->SwingV7 << kMitsubishiHeavy88SwingVByte5Size);
}

void mitsubishiHeavy88SetSwingHorizontal(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t pos) {
  uint8_t newpos;
  switch (pos) {
    case kMitsubishiHeavy88SwingHAuto:
    case kMitsubishiHeavy88SwingHLeftMax:
    case kMitsubishiHeavy88SwingHLeft:
    case kMitsubishiHeavy88SwingHMiddle:
    case kMitsubishiHeavy88SwingHRight:
    case kMitsubishiHeavy88SwingHRightMax:
    case kMitsubishiHeavy88SwingHLeftRight:
    case kMitsubishiHeavy88SwingHRightLeft:
    case kMitsubishiHeavy88SwingH3D: newpos = pos; break;
    default:                         newpos = kMitsubishiHeavy88SwingHOff;
  }
  MitsubishiHeavy88_->SwingH1 = newpos;
  MitsubishiHeavy88_->SwingH2 = (newpos >> kMitsubishiHeavy88SwingHSize);
}

uint8_t mitsubishiHeavy88GetSwingHorizontal(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->SwingH1 |
         (MitsubishiHeavy88_->SwingH2 << kMitsubishiHeavy88SwingHSize);
}

void mitsubishiHeavy88SetTurbo(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on) {
  if (on) {
    mitsubishiHeavy88SetFan(MitsubishiHeavy88_, kMitsubishiHeavy88FanTurbo);
  }
  else if (mitsubishiHeavy88GetTurbo(MitsubishiHeavy88_)) {
    mitsubishiHeavy88SetFan(MitsubishiHeavy88_, kMitsubishiHeavy88FanAuto);
  }
}

bool mitsubishiHeavy88GetTurbo(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Fan == kMitsubishiHeavy88FanTurbo;
}

void mitsubishiHeavy88SetEcono(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on) {
  if (on) {
    mitsubishiHeavy88SetFan(MitsubishiHeavy88_, kMitsubishiHeavy88FanEcono);
  }
  else if (mitsubishiHeavy88GetEcono(MitsubishiHeavy88_)) {
    mitsubishiHeavy88SetFan(MitsubishiHeavy88_, kMitsubishiHeavy88FanAuto);
  }
}

bool mitsubishiHeavy88GetEcono(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Fan == kMitsubishiHeavy88FanEcono;
}

void mitsubishiHeavy88Set3D(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on) {
  if (on) {
    mitsubishiHeavy88SetSwingHorizontal(MitsubishiHeavy88_, kMitsubishiHeavy88SwingH3D);
  }
  else if (mitsubishiHeavy88Get3D(MitsubishiHeavy88_)) {
    mitsubishiHeavy88SetSwingHorizontal(MitsubishiHeavy88_, kMitsubishiHeavy88SwingHOff);
  }
}

bool mitsubishiHeavy88Get3D(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return mitsubishiHeavy88GetSwingHorizontal(MitsubishiHeavy88_) == kMitsubishiHeavy88SwingH3D;
}

void mitsubishiHeavy88SetClean(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on) {
  MitsubishiHeavy88_->Clean = on;
}

bool mitsubishiHeavy88GetClean(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  return MitsubishiHeavy88_->Clean;
}

bool mitsubishiHeavy88CheckZjsSig(const uint8_t *state) {
  for (uint8_t i = 0; i < kMitsubishiHeavySigLength; i++) {
    if (state[i] != kMitsubishiHeavyZjsSig[i]) {
        return false;
    }
  }
  return true;
}

bool mitsubishiHeavy88ValidChecksum(const uint8_t *state,
                                    const uint16_t length) {
  return mitsubishiHeavy152ValidChecksum(state, length);
}

uint8_t mitsubishiHeavy88ConvertMode(const opmode_t mode) {
  return mitsubishiHeavy152ConvertMode(mode);
}

uint8_t mitsubishiHeavy88ConvertFan(const fanspeed_t speed) {
  switch (speed) {

    case kMinFanSpeed:    return kMitsubishiHeavy88FanEcono;
    case kLowFanSpeed:    return kMitsubishiHeavy88FanLow;
    case kMediumFanSpeed: return kMitsubishiHeavy88FanMed;
    case kHighFanSpeed:   return kMitsubishiHeavy88FanHigh;
    case kMaxFanSpeed:    return kMitsubishiHeavy88FanTurbo;
    default:              return kMitsubishiHeavy88FanAuto;
  }
}

uint8_t mitsubishiHeavy88ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kAutoSwingV:    return kMitsubishiHeavy88SwingVAuto;
    case kHighestSwingV: return kMitsubishiHeavy88SwingVHighest;
    case kHighSwingV:    return kMitsubishiHeavy88SwingVHigh;
    case kMiddleSwingV:  return kMitsubishiHeavy88SwingVMiddle;
    case kLowSwingV:     return kMitsubishiHeavy88SwingVLow;
    case kLowestSwingV:  return kMitsubishiHeavy88SwingVLowest;
    default:             return kMitsubishiHeavy88SwingVOff;
  }
}

uint8_t mitsubishiHeavy88ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kAutoSwingH:     return kMitsubishiHeavy88SwingHAuto;
    case kLeftMaxSwingH:  return kMitsubishiHeavy88SwingHLeftMax;
    case kLeftSwingH:     return kMitsubishiHeavy88SwingHLeft;
    case kMiddleSwingH:   return kMitsubishiHeavy88SwingHMiddle;
    case kRightSwingH:    return kMitsubishiHeavy88SwingHRight;
    case kRightMaxSwingH: return kMitsubishiHeavy88SwingHRightMax;
    default:              return kMitsubishiHeavy88SwingHOff;
  }
}

fanspeed_t mitsubishiHeavy88ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kMitsubishiHeavy88FanTurbo: return kMaxFanSpeed;
    case kMitsubishiHeavy88FanHigh:  return kHighFanSpeed;
    case kMitsubishiHeavy88FanMed:   return kMediumFanSpeed;
    case kMitsubishiHeavy88FanLow:   return kLowFanSpeed;
    case kMitsubishiHeavy88FanEcono: return kMinFanSpeed;
    default:                         return kAutoFanSpeed;
  }
}

swingh_t mitsubishiHeavy88ToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kMitsubishiHeavy88SwingHLeftMax:  return kLeftMaxSwingH;
    case kMitsubishiHeavy88SwingHLeft:     return kLeftSwingH;
    case kMitsubishiHeavy88SwingHMiddle:   return kMiddleSwingH;
    case kMitsubishiHeavy88SwingHRight:    return kRightSwingH;
    case kMitsubishiHeavy88SwingHRightMax: return kRightMaxSwingH;
    case kMitsubishiHeavy88SwingHOff:      return kOffSwingH;
    default:                               return kAutoSwingH;
  }
}

swingv_t mitsubishiHeavy88ToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kMitsubishiHeavy88SwingVHighest: return kHighestSwingV;
    case kMitsubishiHeavy88SwingVHigh:    return kHighSwingV;
    case kMitsubishiHeavy88SwingVMiddle:  return kMiddleSwingV;
    case kMitsubishiHeavy88SwingVLow:     return kLowSwingV;
    case kMitsubishiHeavy88SwingVLowest:  return kLowestSwingV;
    case kMitsubishiHeavy88SwingVOff:     return kOffSwingV;
    default:                              return kAutoSwingV;
  }
}

state_t mitsubishiHeavy88ToCommon(MitsubishiHeavy88Protocol *MitsubishiHeavy88_) {
  state_t result = {};
  result.protocol = MITSUBISHI_HEAVY_88;
  result.model = -1;
  result.power = MitsubishiHeavy88_->Power;
  result.mode = mitsubishiHeavy152ToCommonMode(MitsubishiHeavy88_->Mode);
  result.celsius = true;
  result.degrees = mitsubishiHeavy88GetTemp(MitsubishiHeavy88_);
  result.fanspeed = mitsubishiHeavy88ToCommonFanSpeed(MitsubishiHeavy88_->Fan);
  result.swingv = mitsubishiHeavy88ToCommonSwingV(
      mitsubishiHeavy88GetSwingVertical(MitsubishiHeavy88_));
  result.swingh = mitsubishiHeavy88ToCommonSwingH(
      mitsubishiHeavy88GetSwingHorizontal(MitsubishiHeavy88_));
  result.turbo = mitsubishiHeavy88GetTurbo(MitsubishiHeavy88_);
  result.econo = mitsubishiHeavy88GetEcono(MitsubishiHeavy88_);
  result.clean = MitsubishiHeavy88_->Clean;

  result.quiet = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void mitsubishiHeavy88ToString(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, char *buf, size_t cap) {
  addBoolToString(buf, cap, MitsubishiHeavy88_->Power, kPowerStr, false);
  addModeToString(buf, cap, MitsubishiHeavy88_->Mode, kMitsubishiHeavyAuto,
                  kMitsubishiHeavyCool, kMitsubishiHeavyHeat,
                  kMitsubishiHeavyDry, kMitsubishiHeavyFan);
  addTempToString(buf, cap, mitsubishiHeavy88GetTemp(MitsubishiHeavy88_), true, true);
  addIntToString(buf, cap, MitsubishiHeavy88_->Fan, kFanStr, true);
  mhAppendStr(buf, cap, kSpaceLBraceStr);
  switch (MitsubishiHeavy88_->Fan) {
    case kMitsubishiHeavy88FanAuto:  mhAppendStr(buf, cap, kAutoStr); break;
    case kMitsubishiHeavy88FanHigh:  mhAppendStr(buf, cap, kHighStr); break;
    case kMitsubishiHeavy88FanLow:   mhAppendStr(buf, cap, kLowStr); break;
    case kMitsubishiHeavy88FanMed:   mhAppendStr(buf, cap, kMedStr); break;
    case kMitsubishiHeavy88FanEcono: mhAppendStr(buf, cap, kEconoStr); break;
    case kMitsubishiHeavy88FanTurbo: mhAppendStr(buf, cap, kTurboStr); break;
    default:                         mhAppendStr(buf, cap, kUnknownStr);
  }
  mhAppendStr(buf, cap, ")");
  addSwingVToString(buf, cap, mitsubishiHeavy88GetSwingVertical(MitsubishiHeavy88_),
                    kMitsubishiHeavy88SwingVAuto,
                    kMitsubishiHeavy88SwingVHighest,
                    kMitsubishiHeavy88SwingVHigh,
                    kMitsubishiHeavy88SwingVAuto,
                    kMitsubishiHeavy88SwingVMiddle,
                    kMitsubishiHeavy88SwingVAuto,
                    kMitsubishiHeavy88SwingVLow,
                    kMitsubishiHeavy88SwingVLowest,
                    kMitsubishiHeavy88SwingVOff,

                    kMitsubishiHeavy88SwingVAuto,
                    kMitsubishiHeavy88SwingVAuto,
                    kMitsubishiHeavy88SwingVAuto);
  addSwingHToString(buf, cap, mitsubishiHeavy88GetSwingHorizontal(MitsubishiHeavy88_),
                    kMitsubishiHeavy88SwingHAuto,
                    kMitsubishiHeavy88SwingHLeftMax,
                    kMitsubishiHeavy88SwingHLeft,
                    kMitsubishiHeavy88SwingHMiddle,
                    kMitsubishiHeavy88SwingHRight,
                    kMitsubishiHeavy88SwingHRightMax,
                    kMitsubishiHeavy88SwingHOff,
                    kMitsubishiHeavy88SwingHLeftRight,
                    kMitsubishiHeavy88SwingHRightLeft,
                    kMitsubishiHeavy88SwingH3D,

                    kMitsubishiHeavy88SwingHAuto);
  addBoolToString(buf, cap, mitsubishiHeavy88GetTurbo(MitsubishiHeavy88_), kTurboStr, true);
  addBoolToString(buf, cap, mitsubishiHeavy88GetEcono(MitsubishiHeavy88_), kEconoStr, true);
  addBoolToString(buf, cap, mitsubishiHeavy88Get3D(MitsubishiHeavy88_), k3DStr, true);
  addBoolToString(buf, cap, MitsubishiHeavy88_->Clean, kCleanStr, true);
}
