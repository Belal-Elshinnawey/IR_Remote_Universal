// Copyright 2020 David Conran
#include "ir_Delonghi.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kDelonghiAcHdrMark    8984
#define kDelonghiAcBitMark    572
#define kDelonghiAcHdrSpace   4200
#define kDelonghiAcOneSpace   1558
#define kDelonghiAcZeroSpace  510
#define kDelonghiAcGap        kDefaultMessageGap
#define kDelonghiAcFreq       38
#define kDelonghiAcOverhead   3

void sendDelonghiAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                    const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kDelonghiAcHdrMark, kDelonghiAcHdrSpace,
                kDelonghiAcBitMark, kDelonghiAcOneSpace,
                kDelonghiAcBitMark, kDelonghiAcZeroSpace,
                kDelonghiAcBitMark, kDelonghiAcGap, 0,
                data, nbits, kDelonghiAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeDelonghiAc(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kDelonghiAcOverhead - offset) {
      return false;
  }
  if (strict && nbits != kDelonghiAcBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kDelonghiAcHdrMark, kDelonghiAcHdrSpace,
                    kDelonghiAcBitMark, kDelonghiAcOneSpace,
                    kDelonghiAcBitMark, kDelonghiAcZeroSpace,
                    kDelonghiAcBitMark, kDelonghiAcGap, true,
                    kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  if (strict && !delonghiAcValidChecksum(data)) {
      return false;
  }

  results->decode_type = DELONGHI_AC;
  results->bits = nbits;
  results->value = data;
  results->command = 0;
  results->address = 0;
  return true;
}

void IRDelonghiAc(ir_send_ctx_t *sctx, DelonghiProtocol *Delonghi_, const uint16_t pin,
                  const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  delonghiAcStateReset(Delonghi_);
}

void delonghiAcBegin(void) { return; }

void delonghiAcSend(ir_send_ctx_t *sctx, DelonghiProtocol *Delonghi_, const uint16_t repeat) {
  sendDelonghiAc(sctx, delonghiAcGetRaw(Delonghi_), kDelonghiAcBits, repeat);
}

uint8_t delonghiAcCalcChecksum(const uint64_t state) {
  uint8_t sum = 0;
  for (uint8_t offset = 0; offset < kDelonghiAcChecksumOffset; offset += 8) {
    sum += GETBITS64(state, offset, 8);
  }
  return sum;
}

bool delonghiAcValidChecksum(const uint64_t state) {
  DelonghiProtocol dp;
  dp.raw = state;
  return (dp.Sum == delonghiAcCalcChecksum(state));
}

void delonghiAcChecksum(DelonghiProtocol *Delonghi_) {
  Delonghi_->Sum = delonghiAcCalcChecksum(Delonghi_->raw);
}

void delonghiAcStateReset(DelonghiProtocol *Delonghi_) {
  Delonghi_->raw = 0x5400000000000153ULL;
  Delonghi_->saved_temp = 23;
  Delonghi_->saved_temp_units = 0;
}

uint64_t delonghiAcGetRaw(DelonghiProtocol *Delonghi_) {
  delonghiAcChecksum(Delonghi_);
  return Delonghi_->raw;
}

void delonghiAcSetRaw(DelonghiProtocol *Delonghi_, const uint64_t state) {
  Delonghi_->raw = state;
}

void delonghiAcOn(DelonghiProtocol *Delonghi_) {
  delonghiAcSetPower(Delonghi_, true);
}
void delonghiAcOff(DelonghiProtocol *Delonghi_) {
  delonghiAcSetPower(Delonghi_, false);
}
void delonghiAcSetPower(DelonghiProtocol *Delonghi_, const bool on) {
  Delonghi_->Power = on;
}
bool delonghiAcGetPower(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Power;
}

void delonghiAcSetTempUnit(DelonghiProtocol *Delonghi_, const bool fahrenheit) {
  Delonghi_->Fahrenheit = fahrenheit;
}
bool delonghiAcGetTempUnit(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Fahrenheit;
}

void delonghiAcSetTemp(DelonghiProtocol *Delonghi_, const uint8_t degrees,
                       const bool fahrenheit, const bool force) {
  uint8_t temp;
  if (force) {
    temp = degrees;
  } else {
    uint8_t temp_min = kDelonghiAcTempMinC;
    uint8_t temp_max = kDelonghiAcTempMaxC;
    delonghiAcSetTempUnit(Delonghi_, fahrenheit);
    if (fahrenheit) {
      temp_min = kDelonghiAcTempMinF;
      temp_max = kDelonghiAcTempMaxF;
    }
    temp = MAX(temp_min, degrees);
    temp = MIN(temp_max, temp);
    Delonghi_->saved_temp = temp;
    Delonghi_->saved_temp_units = fahrenheit;
    temp = temp - temp_min + 1;
  }
  Delonghi_->Temp = temp;
}

uint8_t delonghiAcGetTemp(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Temp + (Delonghi_->Fahrenheit ? kDelonghiAcTempMinF
                                                  : kDelonghiAcTempMinC) - 1;
}

void delonghiAcSetFan(DelonghiProtocol *Delonghi_, const uint8_t speed) {
  switch (Delonghi_->Mode) {
    case kDelonghiAcFan:
      if (speed == kDelonghiAcFanAuto) {
        if (Delonghi_->Fan == kDelonghiAcFanAuto) {
          Delonghi_->Fan = kDelonghiAcFanHigh;
        }
        return;
      }
      break;
    case kDelonghiAcAuto:
    case kDelonghiAcDry:
      if (speed != kDelonghiAcFanAuto) {
        Delonghi_->Fan = kDelonghiAcFanAuto;
        return;
      }
      break;
  }
  if (speed > kDelonghiAcFanLow) {
    Delonghi_->Fan = kDelonghiAcFanAuto;
  }
  else {
    Delonghi_->Fan = speed;
  }
}

uint8_t delonghiAcGetFan(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Fan;
}

uint8_t delonghiAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kDelonghiAcFanLow;
    case kMediumFanSpeed: return kDelonghiAcFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kDelonghiAcFanHigh;
    default:              return kDelonghiAcFanAuto;
  }
}

fanspeed_t delonghiAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kDelonghiAcFanHigh:   return kMaxFanSpeed;
    case kDelonghiAcFanMedium: return kMediumFanSpeed;
    case kDelonghiAcFanLow:    return kMinFanSpeed;
    default:                   return kAutoFanSpeed;
  }
}

uint8_t delonghiAcGetMode(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Mode;
}

void delonghiAcSetMode(DelonghiProtocol *Delonghi_, const uint8_t mode) {
  Delonghi_->Mode = mode;
  switch (mode) {
    case kDelonghiAcAuto:
    case kDelonghiAcDry:
      delonghiAcSetTemp(Delonghi_, kDelonghiAcTempAutoDryMode,
                        Delonghi_->Fahrenheit, true);
      break;
    case kDelonghiAcFan:
      delonghiAcSetTemp(Delonghi_, kDelonghiAcTempFanMode,
                        Delonghi_->Fahrenheit, true);
      break;
    case kDelonghiAcCool:
      delonghiAcSetTemp(Delonghi_, Delonghi_->saved_temp,
                        Delonghi_->saved_temp_units, false);
      break;
    default:
      Delonghi_->Mode = kDelonghiAcAuto;
      delonghiAcSetTemp(Delonghi_, kDelonghiAcTempAutoDryMode,
                        Delonghi_->Fahrenheit, true);
      break;
  }
  delonghiAcSetFan(Delonghi_, Delonghi_->Fan);
}

uint8_t delonghiAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kDelonghiAcCool;
    case kDryOpMode:  return kDelonghiAcDry;
    case kFanOpMode:  return kDelonghiAcFan;
    default:          return kDelonghiAcAuto;
  }
}

opmode_t delonghiAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kDelonghiAcCool: return kCoolOpMode;
    case kDelonghiAcDry:  return kDryOpMode;
    case kDelonghiAcFan:  return kFanOpMode;
    default:              return kAutoOpMode;
  }
}

void delonghiAcSetBoost(DelonghiProtocol *Delonghi_, const bool on) {
  Delonghi_->Boost = on;
}
bool delonghiAcGetBoost(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Boost;
}
void delonghiAcSetSleep(DelonghiProtocol *Delonghi_, const bool on) {
  Delonghi_->Sleep = on;
}
bool delonghiAcGetSleep(DelonghiProtocol *Delonghi_) {
  return Delonghi_->Sleep;
}

void delonghiAcSetOnTimerEnabled(DelonghiProtocol *Delonghi_, const bool on) {
  Delonghi_->OnTimer = on;
}
bool delonghiAcGetOnTimerEnabled(DelonghiProtocol *Delonghi_) {
  return Delonghi_->OnTimer;
}

void delonghiAcSetOnTimer(DelonghiProtocol *Delonghi_,
                          const uint16_t nr_of_mins) {
  uint16_t value = MIN(kDelonghiAcTimerMax, nr_of_mins);
  Delonghi_->OnMins = value % 60;
  Delonghi_->OnHours = value / 60;
  delonghiAcSetOnTimerEnabled(Delonghi_, value > 0);
}

uint16_t delonghiAcGetOnTimer(DelonghiProtocol *Delonghi_) {
  return Delonghi_->OnHours * 60 + Delonghi_->OnMins;
}

void delonghiAcSetOffTimerEnabled(DelonghiProtocol *Delonghi_, const bool on) {
  Delonghi_->OffTimer = on;
}
bool delonghiAcGetOffTimerEnabled(DelonghiProtocol *Delonghi_) {
  return Delonghi_->OffTimer;
}

void delonghiAcSetOffTimer(DelonghiProtocol *Delonghi_,
                           const uint16_t nr_of_mins) {
  uint16_t value = MIN(kDelonghiAcTimerMax, nr_of_mins);
  Delonghi_->OffMins = value % 60;
  Delonghi_->OffHours = value / 60;
  delonghiAcSetOffTimerEnabled(Delonghi_, value > 0);
}

uint16_t delonghiAcGetOffTimer(DelonghiProtocol *Delonghi_) {
  return Delonghi_->OffHours * 60 + Delonghi_->OffMins;
}

state_t delonghiAcToCommon(DelonghiProtocol *Delonghi_) {
  state_t result = {};
  result.protocol = DELONGHI_AC;
  result.power = Delonghi_->Power;
  result.celsius = !Delonghi_->Fahrenheit;
  result.degrees = delonghiAcGetTemp(Delonghi_);
  result.fanspeed = delonghiAcToCommonFanSpeed(Delonghi_->Fan);
  result.turbo = Delonghi_->Boost;
  result.sleep = Delonghi_->Sleep ? 0 : -1;
  result.model = -1;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.light = false;
  result.filter = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void delonghiAcToString(DelonghiProtocol *Delonghi_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Delonghi_->Power, kPowerStr, false);
  addModeToString(buf, cap, Delonghi_->Mode, kDelonghiAcAuto, kDelonghiAcCool,
                  kDelonghiAcAuto, kDelonghiAcDry, kDelonghiAcFan);
  addFanToString(buf, cap, Delonghi_->Fan, kDelonghiAcFanHigh, kDelonghiAcFanLow,
                 kDelonghiAcFanAuto, kDelonghiAcFanAuto, kDelonghiAcFanMedium,
                 kDelonghiAcFanHigh);
  addTempToString(buf, cap, delonghiAcGetTemp(Delonghi_), !Delonghi_->Fahrenheit,
                  true);
  addBoolToString(buf, cap, Delonghi_->Boost, kTurboStr, true);
  addBoolToString(buf, cap, Delonghi_->Sleep, kSleepStr, true);
  uint16_t mins = delonghiAcGetOnTimer(Delonghi_);
  if (mins && Delonghi_->OnTimer) {
    minsToString(buf, cap, mins);
  }
  else {
    addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
  }
  mins = delonghiAcGetOffTimer(Delonghi_);
  if (mins && Delonghi_->OffTimer) {
    minsToString(buf, cap, mins);
  }
  else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
}
