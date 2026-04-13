// Copyright 2020 Quentin Briollant
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Technibel.h"
#include "irtext.h"

#define kTechnibelAcHdrMark    8836
#define kTechnibelAcHdrSpace   4380
#define kTechnibelAcBitMark     523
#define kTechnibelAcOneSpace   1696
#define kTechnibelAcZeroSpace   564
#define kTechnibelAcGap        kDefaultMessageGap
#define kTechnibelAcFreq         38

#define kTechnibelAcTimerHoursOffset  16
#define kTechnibelAcHeaderOffset      48

void sendTechnibelAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kTechnibelAcHdrMark, kTechnibelAcHdrSpace,
                kTechnibelAcBitMark, kTechnibelAcOneSpace,
                kTechnibelAcBitMark, kTechnibelAcZeroSpace,
                kTechnibelAcBitMark, kTechnibelAcGap, 0,
                data, nbits, kTechnibelAcFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTechnibelAc(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (strict && nbits != kTechnibelAcBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      kTechnibelAcHdrMark, kTechnibelAcHdrSpace,
                      kTechnibelAcBitMark, kTechnibelAcOneSpace,
                      kTechnibelAcBitMark, kTechnibelAcZeroSpace,
                      kTechnibelAcBitMark, kTechnibelAcGap, true,
                      kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  if (strict) {
    uint8_t sum = 0;
    for (uint8_t off = kTechnibelAcTimerHoursOffset;
         off < kTechnibelAcHeaderOffset; off += 8) {
      sum += GETBITS64(data, off, 8);
    }
    sum = (uint8_t)(~sum + 1);
    if (sum != GETBITS64(data, 0, 8)) {
        return false;
    }
  }

  results->decode_type = TECHNIBEL_AC;
  results->bits = nbits;
  results->value = data;
  results->command = 0;
  results->address = 0;
  return true;
}

void technibelAcBegin(void) {  }

uint8_t technibelAcCalcChecksum(const uint64_t state) {
  uint8_t sum = 0;
  for (uint8_t offset = kTechnibelAcTimerHoursOffset;
       offset < kTechnibelAcHeaderOffset; offset += 8) {
    sum += GETBITS64(state, offset, 8);
  }
  return (uint8_t)(~sum + 1);
}

bool technibelAcValidChecksum(const uint64_t state) {
  TechnibelProtocol p;
  p.raw = state;
  return technibelAcCalcChecksum(state) == p.Sum;
}

void technibelAcChecksum(TechnibelProtocol *Technibel_) {
  Technibel_->Sum = technibelAcCalcChecksum(Technibel_->raw);
}

void technibelAcStateReset(TechnibelProtocol *Technibel_) {
  Technibel_->raw = kTechnibelAcResetState;
  Technibel_->saved_temp = 20;
  Technibel_->saved_temp_units = 0;
}

uint64_t technibelAcGetRaw(TechnibelProtocol *Technibel_) {
  technibelAcChecksum(Technibel_);
  return Technibel_->raw;
}

void technibelAcSetRaw(TechnibelProtocol *Technibel_, const uint64_t state) {
  Technibel_->raw = state;
}

void technibelAcSend(ir_send_ctx_t *sctx, TechnibelProtocol *Technibel_, const uint16_t repeat) {
  sendTechnibelAc(sctx, technibelAcGetRaw(Technibel_), kTechnibelAcBits, repeat);
}

void technibelAcOn(TechnibelProtocol *Technibel_) {
  technibelAcSetPower(Technibel_, true);
}

void technibelAcOff(TechnibelProtocol *Technibel_) {
  technibelAcSetPower(Technibel_, false);
}

void technibelAcSetPower(TechnibelProtocol *Technibel_, const bool on) {
  Technibel_->Power = on;
}

bool technibelAcGetPower(TechnibelProtocol *Technibel_) {
  return Technibel_->Power;
}

void technibelAcSetTempUnit(TechnibelProtocol *Technibel_,
                            const bool fahrenheit) {
  Technibel_->saved_temp_units = fahrenheit;
  Technibel_->UseFah = fahrenheit;
}

bool technibelAcGetTempUnit(TechnibelProtocol *Technibel_) {
  return Technibel_->UseFah;
}

void technibelAcSetTemp(TechnibelProtocol *Technibel_, const uint8_t degrees,
                        const bool fahrenheit) {
  technibelAcSetTempUnit(Technibel_, fahrenheit);
  uint8_t temp_min = fahrenheit ? kTechnibelAcTempMinF : kTechnibelAcTempMinC;
  uint8_t temp_max = fahrenheit ? kTechnibelAcTempMaxF : kTechnibelAcTempMaxC;
  Technibel_->saved_temp = MIN(temp_max, MAX(temp_min, degrees));
  Technibel_->Temp = Technibel_->saved_temp;
}

uint8_t technibelAcGetTemp(TechnibelProtocol *Technibel_) {
  return Technibel_->Temp;
}

void technibelAcSetFan(TechnibelProtocol *Technibel_, const uint8_t speed) {

  if (Technibel_->Mode == kTechnibelAcDry && speed != kTechnibelAcFanLow) {
    Technibel_->Fan = kTechnibelAcFanLow;
    return;
  }
  switch (speed) {
    case kTechnibelAcFanHigh:
    case kTechnibelAcFanMedium:
    case kTechnibelAcFanLow:
      Technibel_->Fan = speed;
      break;
    default:
      Technibel_->Fan = kTechnibelAcFanLow;
  }
}

uint8_t technibelAcGetFan(TechnibelProtocol *Technibel_) {
  return Technibel_->Fan;
}

uint8_t technibelAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kTechnibelAcFanLow;
    case kMediumFanSpeed: return kTechnibelAcFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kTechnibelAcFanHigh;
    default:              return kTechnibelAcFanLow;
  }
}

fanspeed_t technibelAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kTechnibelAcFanHigh:   return kHighFanSpeed;
    case kTechnibelAcFanMedium: return kMediumFanSpeed;
    default:                    return kLowFanSpeed;
  }
}

uint8_t technibelAcGetMode(TechnibelProtocol *Technibel_) {
  return Technibel_->Mode;
}

void technibelAcSetMode(TechnibelProtocol *Technibel_, const uint8_t mode) {
  Technibel_->Mode = mode;
  switch (mode) {
    case kTechnibelAcHeat:
    case kTechnibelAcFan:
    case kTechnibelAcDry:
    case kTechnibelAcCool:
      break;
    default:
      Technibel_->Mode = kTechnibelAcCool;
  }
  technibelAcSetFan(Technibel_, Technibel_->Fan);

  technibelAcSetTemp(Technibel_, Technibel_->saved_temp,
                     Technibel_->saved_temp_units);
}

uint8_t technibelAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kHeatOpMode: return kTechnibelAcHeat;
    case kDryOpMode:  return kTechnibelAcDry;
    case kFanOpMode:  return kTechnibelAcFan;
    default:          return kTechnibelAcCool;
  }
}

opmode_t technibelAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTechnibelAcHeat: return kHeatOpMode;
    case kTechnibelAcDry:  return kDryOpMode;
    case kTechnibelAcFan:  return kFanOpMode;
    default:               return kCoolOpMode;
  }
}

void technibelAcSetSwing(TechnibelProtocol *Technibel_, const bool on) {
  Technibel_->Swing = on;
}

bool technibelAcGetSwing(TechnibelProtocol *Technibel_) {
  return Technibel_->Swing;
}

bool technibelAcConvertSwing(const swingv_t swing) {
  return swing != kOffSwingV;
}

swingv_t technibelAcToCommonSwing(const bool swing) {
  return swing ? kAutoSwingV : kOffSwingV;
}

void technibelAcSetSleep(TechnibelProtocol *Technibel_, const bool on) {
  Technibel_->Sleep = on;
}

bool technibelAcGetSleep(TechnibelProtocol *Technibel_) {
  return Technibel_->Sleep;
}

void technibelAcSetTimerEnabled(TechnibelProtocol *Technibel_, const bool on) {
  Technibel_->TimerEnable = on;
}

bool technibelAcGetTimerEnabled(TechnibelProtocol *Technibel_) {
  return Technibel_->TimerEnable;
}

void technibelAcSetTimer(TechnibelProtocol *Technibel_,
                         const uint16_t nr_of_mins) {
  const uint8_t hours = nr_of_mins / 60;
  Technibel_->TimerHours = MIN((uint8_t)kTechnibelAcTimerMax, hours);

  technibelAcSetTimerEnabled(Technibel_, hours != 0);
}

uint16_t technibelAcGetTimer(TechnibelProtocol *Technibel_) {
  return Technibel_->TimerEnable ? Technibel_->TimerHours * 60 : 0;
}

state_t technibelAcToCommon(TechnibelProtocol *Technibel_) {
  state_t result = state_t_init;
  result.protocol = TECHNIBEL_AC;
  result.power = Technibel_->Power;
  result.mode = technibelAcToCommonMode(Technibel_->Mode);
  result.celsius = !Technibel_->UseFah;
  result.degrees = Technibel_->Temp;
  result.fanspeed = technibelAcToCommonFanSpeed(Technibel_->Fan);
  result.sleep = Technibel_->Sleep ? 0 : -1;
  result.swingv = technibelAcToCommonSwing(Technibel_->Swing);

  result.model = -1;
  result.turbo = false;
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

void technibelAcToString(TechnibelProtocol *Technibel_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Technibel_->Power, kPowerStr, false);
  addModeToString(buf, cap, Technibel_->Mode, 255,
                  kTechnibelAcCool, kTechnibelAcHeat, kTechnibelAcDry,
                  kTechnibelAcFan);
  addFanToString(buf, cap, Technibel_->Fan, kTechnibelAcFanHigh,
                 kTechnibelAcFanLow, kTechnibelAcFanLow, kTechnibelAcFanLow,
                 kTechnibelAcFanMedium, kTechnibelAcFanHigh);
  addTempToString(buf, cap, Technibel_->Temp, !Technibel_->UseFah, true);
  addBoolToString(buf, cap, Technibel_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, Technibel_->Swing, kSwingVStr, true);
  {
    char tmp[64];
    tmp[0] = '\0';
    if (Technibel_->TimerEnable) {
      minsToString(tmp, sizeof(tmp), technibelAcGetTimer(Technibel_));
    } else {
      snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kTimerStr, true);
  }
}
