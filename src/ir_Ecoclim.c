// Copyright 2021 David Conran
#include "ir_Ecoclim.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kEcoclimSectionsCount   3
#define kEcoclimExtraTolerance  5
#define kEcoclimHdrMark         5730
#define kEcoclimHdrSpace        1935
#define kEcoclimBitMark         440
#define kEcoclimOneSpace        1739
#define kEcoclimZeroSpace       637
#define kEcoclimFooterMark      7820
#define kEcoclimGap             kDefaultMessageGap

void sendEcoclim(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  for (uint8_t section = 0; section < kEcoclimSectionsCount; section++) {
    sendGenericMT(sctx, kEcoclimHdrMark, kEcoclimHdrSpace,
                  kEcoclimBitMark, kEcoclimOneSpace,
                  kEcoclimBitMark, kEcoclimZeroSpace,
                  0, 0, 0, data, nbits, 38, true, 0, 50);
  }
  add_ir_single_mark(sctx, kEcoclimFooterMark, (uint16_t)kEcoclimGap);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeEcoclim(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (results->rawlen < (2 * nbits + kHeader) * kEcoclimSectionsCount +
      kFooter - 1 + offset) {
      return false;
  }
  if (strict) {
    switch (nbits) {
      case kEcoclimShortBits:
      case kEcoclimBits:
        break;
      default:
        return false;
    }
  }

  for (uint8_t section = 0; section < kEcoclimSectionsCount; section++) {
    uint64_t data = 0;
    uint16_t used = matchGeneric64(results->rawbuf + offset, &data,
                                   results->rawlen - offset, nbits,
                                   kEcoclimHdrMark, kEcoclimHdrSpace,
                                   kEcoclimBitMark, kEcoclimOneSpace,
                                   kEcoclimBitMark, kEcoclimZeroSpace,
                                   0, 0, false,
                                   kTolerance + kEcoclimExtraTolerance,
                                   kMarkExcess, true);
    if (!used) {
        return false;
    }
    offset += used;
    if (strict) {
      if (section) {
        if (data != results->value) {
            return false;
        }
      } else {
        results->value = data;
      }
    }
  }

  if (!matchMark(results->rawbuf[offset++], kEcoclimFooterMark,
                 kTolerance + kEcoclimExtraTolerance, kMarkExcess)) {
    return false;
  }
  if (results->rawlen <= offset && !matchAtLeast(results->rawbuf[offset++],
                                                 kEcoclimGap,
                                                 kUseDefTol, kMarkExcess,
                                                 kDefaultTimeoutUs)) {
    return false;
  }

  results->bits = nbits;
  results->decode_type = ECOCLIM;
  return true;
}

void IREcoclimAc(ir_send_ctx_t *sctx, EcoclimProtocol *Ecoclim_, const uint16_t pin,
                 const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  ecoclimAcStateReset(Ecoclim_);
}

void ecoclimAcStateReset(EcoclimProtocol *Ecoclim_) {
  Ecoclim_->raw = kEcoclimDefaultState;
}
void ecoclimAcBegin(void) { return; }

void ecoclimAcSend(ir_send_ctx_t *sctx, EcoclimProtocol *Ecoclim_, const uint16_t repeat) {
  sendEcoclim(sctx, ecoclimAcGetRaw(Ecoclim_), kEcoclimBits, repeat);
}

uint64_t ecoclimAcGetRaw(EcoclimProtocol *Ecoclim_) { return Ecoclim_->raw; }
void ecoclimAcSetRaw(EcoclimProtocol *Ecoclim_, const uint64_t new_code) {
  Ecoclim_->raw = new_code;
}

void ecoclimAcSetTemp(EcoclimProtocol *Ecoclim_, const uint8_t celsius) {
  uint8_t temp = MIN(celsius, kEcoclimTempMax);
  temp = MAX(temp, kEcoclimTempMin);
  Ecoclim_->Temp = temp - kEcoclimTempMin;
}

uint8_t ecoclimAcGetTemp(EcoclimProtocol *Ecoclim_) {
  return Ecoclim_->Temp + kEcoclimTempMin;
}

void ecoclimAcSetSensorTemp(EcoclimProtocol *Ecoclim_, const uint8_t celsius) {
  uint8_t temp = MIN(celsius, kEcoclimTempMax);
  temp = MAX(temp, kEcoclimTempMin);
  Ecoclim_->SensorTemp = temp - kEcoclimTempMin;
}

uint8_t ecoclimAcGetSensorTemp(EcoclimProtocol *Ecoclim_) {
  return Ecoclim_->SensorTemp + kEcoclimTempMin;
}

bool ecoclimAcGetPower(EcoclimProtocol *Ecoclim_) { return Ecoclim_->Power; }
void ecoclimAcSetPower(EcoclimProtocol *Ecoclim_, const bool on) {
  Ecoclim_->Power = on;
}
void ecoclimAcOn(EcoclimProtocol *Ecoclim_) {
  ecoclimAcSetPower(Ecoclim_, true);
}
void ecoclimAcOff(EcoclimProtocol *Ecoclim_) {
  ecoclimAcSetPower(Ecoclim_, false);
}

uint8_t ecoclimAcGetFan(EcoclimProtocol *Ecoclim_) { return Ecoclim_->Fan; }
void ecoclimAcSetFan(EcoclimProtocol *Ecoclim_, const uint8_t speed) {
  Ecoclim_->Fan = MIN(speed, (uint8_t)kEcoclimFanAuto);
}

uint8_t ecoclimAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kEcoclimFanMin;
    case kMediumFanSpeed: return kEcoclimFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kEcoclimFanMax;
    default:              return kEcoclimFanAuto;
  }
}

fanspeed_t ecoclimAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kEcoclimFanMax: return kMaxFanSpeed;
    case kEcoclimFanMed: return kMediumFanSpeed;
    case kEcoclimFanMin: return kMinFanSpeed;
    default:             return kAutoFanSpeed;
  }
}

uint8_t ecoclimAcGetMode(EcoclimProtocol *Ecoclim_) { return Ecoclim_->Mode; }

void ecoclimAcSetMode(EcoclimProtocol *Ecoclim_, const uint8_t mode) {
  switch (mode) {
    case kEcoclimAuto:
    case kEcoclimCool:
    case kEcoclimDry:
    case kEcoclimRecycle:
    case kEcoclimFan:
    case kEcoclimHeat:
    case kEcoclimSleep:
      Ecoclim_->Mode = mode;
      break;
    default:
      Ecoclim_->Mode = kEcoclimAuto;
  }
}

uint8_t ecoclimAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kEcoclimCool;
    case kHeatOpMode: return kEcoclimHeat;
    case kDryOpMode:  return kEcoclimDry;
    case kFanOpMode:  return kEcoclimFan;
    default:          return kEcoclimAuto;
  }
}

opmode_t ecoclimAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kEcoclimCool: return kCoolOpMode;
    case kEcoclimHeat: return kHeatOpMode;
    case kEcoclimDry:  return kDryOpMode;
    case kEcoclimFan:  return kFanOpMode;
    default:           return kAutoOpMode;
  }
}

uint16_t ecoclimAcGetClock(EcoclimProtocol *Ecoclim_) {
  return Ecoclim_->Clock;
}
void ecoclimAcSetClock(EcoclimProtocol *Ecoclim_, const uint16_t nr_of_mins) {
  Ecoclim_->Clock = MIN(nr_of_mins, (uint16_t)(24 * 60 - 1));
}

uint8_t ecoclimAcGetType(EcoclimProtocol *Ecoclim_) {
  return Ecoclim_->DipConfig;
}
void ecoclimAcSetType(EcoclimProtocol *Ecoclim_, const uint8_t code) {
  switch (code) {
    case kEcoclimDipMaster:
    case kEcoclimDipSlave:
      Ecoclim_->DipConfig = code;
      break;
    default:
      Ecoclim_->DipConfig = kEcoclimDipMaster;
  }
}

void ecoclimAcSetOnTimer(EcoclimProtocol *Ecoclim_,
                         const uint16_t nr_of_mins) {
  if (nr_of_mins < 24 * 60) {
    Ecoclim_->OnHours = nr_of_mins / 60;
    Ecoclim_->OnTenMins = (nr_of_mins % 60) / 10;
  }
}

uint16_t ecoclimAcGetOnTimer(EcoclimProtocol *Ecoclim_) {
  return Ecoclim_->OnHours * 60 + Ecoclim_->OnTenMins * 10;
}

bool ecoclimAcIsOnTimerEnabled(EcoclimProtocol *Ecoclim_) {
  return (ecoclimAcGetOnTimer(Ecoclim_) != kEcoclimTimerDisable);
}

void ecoclimAcDisableOnTimer(EcoclimProtocol *Ecoclim_) {
  Ecoclim_->OnHours = 0x1F;
  Ecoclim_->OnTenMins = 0x7;
}

void ecoclimAcSetOffTimer(EcoclimProtocol *Ecoclim_,
                          const uint16_t nr_of_mins) {
  if (nr_of_mins < 24 * 60) {
    Ecoclim_->OffHours = nr_of_mins / 60;
    Ecoclim_->OffTenMins = (nr_of_mins % 60) / 10;
  }
}

uint16_t ecoclimAcGetOffTimer(EcoclimProtocol *Ecoclim_) {
  return Ecoclim_->OffHours * 60 + Ecoclim_->OffTenMins * 10;
}

bool ecoclimAcIsOffTimerEnabled(EcoclimProtocol *Ecoclim_) {
  return (ecoclimAcGetOffTimer(Ecoclim_) != kEcoclimTimerDisable);
}

void ecoclimAcDisableOffTimer(EcoclimProtocol *Ecoclim_) {
  Ecoclim_->OffHours = 0x1F;
  Ecoclim_->OffTenMins = 0x7;
}

state_t ecoclimAcToCommon(EcoclimProtocol *Ecoclim_) {
  state_t result = {};
  result.protocol = ECOCLIM;
  result.power = Ecoclim_->Power;
  result.mode = ecoclimAcToCommonMode(Ecoclim_->Mode);
  result.celsius = true;
  result.degrees = ecoclimAcGetTemp(Ecoclim_);
  result.fanspeed = ecoclimAcToCommonFanSpeed(Ecoclim_->Fan);
  result.sleep = (Ecoclim_->Mode == kEcoclimSleep) ? 0 : -1;
  result.clock = ecoclimAcGetClock(Ecoclim_);
  result.model = -1;
  result.turbo = false;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.light = false;
  result.filter = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  return result;
}

void ecoclimAcToString(EcoclimProtocol *Ecoclim_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Ecoclim_->Power, kPowerStr, false);
  addIntToString(buf, cap, Ecoclim_->Mode, kModeStr, true);
  addFanToString(buf, cap, Ecoclim_->Fan, kEcoclimFanMax, kEcoclimFanMin,
                 kEcoclimFanAuto, kEcoclimFanAuto, kEcoclimFanMed,
                 kEcoclimFanMax);
  addTempToString(buf, cap, ecoclimAcGetTemp(Ecoclim_), true, true);
  addTempToString(buf, cap, ecoclimAcGetSensorTemp(Ecoclim_), true, true);
  minsToString(buf, cap, Ecoclim_->Clock);
  if (ecoclimAcIsOnTimerEnabled(Ecoclim_)) {
    minsToString(buf, cap, ecoclimAcGetOnTimer(Ecoclim_));
  }
  else {
    addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
  }
  if (ecoclimAcIsOffTimerEnabled(Ecoclim_)) {
    minsToString(buf, cap, ecoclimAcGetOffTimer(Ecoclim_));
  }
  else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
  addIntToString(buf, cap, Ecoclim_->DipConfig, kTypeStr, true);
}
