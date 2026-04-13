// Copyright 2021 Davide Depau
#include "ir_Kelon.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kKelonHdrMark        9000
#define kKelonHdrSpace       4600
#define kKelonBitMark         560
#define kKelonOneSpace       1680
#define kKelonZeroSpace       600
#define kKelonGap            (2 * kDefaultMessageGap)
#define kKelonFreq             38

#define kKelon168FooterSpace  8000
#define kKelon168Section1Size    6
#define kKelon168Section2Size    8
#define kKelon168Section3Size    7

void sendKelon(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
               const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kKelonHdrMark, kKelonHdrSpace,
                kKelonBitMark, kKelonOneSpace,
                kKelonBitMark, kKelonZeroSpace,
                kKelonBitMark, kKelonGap, 0,
                data, nbits, kKelonFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeKelon(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (strict && nbits != kKelonBits) {
      return false;
  }

  if (!matchGeneric64(results->rawbuf + offset, &results->value,
                      results->rawlen - offset, nbits,
                      kKelonHdrMark, kKelonHdrSpace,
                      kKelonBitMark, kKelonOneSpace,
                      kKelonBitMark, kKelonZeroSpace,
                      kKelonBitMark, kKelonGap, true,
                      kUseDefTol, 0, false)) {
      return false;
  }

  results->decode_type = KELON;
  results->address = 0;
  results->command = 0;
  results->bits = nbits;
  return true;
}

void sendKelon168(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat) {
  if (nbytes < kKelon168StateLength) {
      return;
  }
  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kKelonHdrMark, kKelonHdrSpace,
               kKelonBitMark, kKelonOneSpace,
               kKelonBitMark, kKelonZeroSpace,
               kKelonBitMark, kKelon168FooterSpace,
               data, kKelon168Section1Size, kKelonFreq, false, 0, 50);

  sendGeneric8(sctx, 0, 0,
               kKelonBitMark, kKelonOneSpace,
               kKelonBitMark, kKelonZeroSpace,
               kKelonBitMark, kKelon168FooterSpace,
               data + kKelon168Section1Size, kKelon168Section2Size,
               kKelonFreq, false, 0, 50);

  sendGeneric8(sctx, 0, 0,
               kKelonBitMark, kKelonOneSpace,
               kKelonBitMark, kKelonZeroSpace,
               kKelonBitMark, kKelonGap,
               data + kKelon168Section1Size + kKelon168Section2Size,
               nbytes - (kKelon168Section1Size + kKelon168Section2Size),
               kKelonFreq, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeKelon168(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (strict && nbits != kKelon168Bits) {
      return false;
  }
  if (results->rawlen <= 2 * nbits + kHeader + kFooter * 2 - 1 + offset) {
    return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset,
                                kKelon168Section1Size * 8,
                                kKelonHdrMark, kKelonHdrSpace,
                                kKelonBitMark, kKelonOneSpace,
                                kKelonBitMark, kKelonZeroSpace,
                                kKelonBitMark, kKelon168FooterSpace,
                                false, kUseDefTol, 0, false);
  if (!used) {
      return false;
  }
  offset += used;

  used = matchGeneric8(results->rawbuf + offset,
                       results->state + kKelon168Section1Size,
                       results->rawlen - offset,
                       kKelon168Section2Size * 8,
                       0, 0,
                       kKelonBitMark, kKelonOneSpace,
                       kKelonBitMark, kKelonZeroSpace,
                       kKelonBitMark, kKelon168FooterSpace,
                       false, kUseDefTol, 0, false);
  if (!used) {
      return false;
  }
  offset += used;

  used = matchGeneric8(results->rawbuf + offset,
                       results->state + (kKelon168Section1Size +
                                         kKelon168Section2Size),
                       results->rawlen - offset,
                       nbits - (kKelon168Section1Size +
                                kKelon168Section2Size) * 8,
                       0, 0,
                       kKelonBitMark, kKelonOneSpace,
                       kKelonBitMark, kKelonZeroSpace,
                       kKelonBitMark, kKelonGap,
                       true, kUseDefTol, 0, false);
  if (!used) {
      return false;
  }

  results->decode_type = KELON168;
  results->bits = nbits;
  return true;
}

void kelonAcStateReset(KelonProtocol *Kelon_) {
  Kelon_->raw = 0L;
  Kelon_->preamble[0] = 0x83;
  Kelon_->preamble[1] = 0x06;
  Kelon_->previousMode = 0;
  Kelon_->previousTemp = kKelonMinTemp;
  Kelon_->previousFan = kKelonFanAuto;
}

void kelonAcBegin(void) {  }

void kelonAcSend(ir_send_ctx_t *sctx, KelonProtocol *Kelon_, const uint16_t repeat) {
  sendKelon(sctx, kelonAcGetRaw(Kelon_), kKelonBits, repeat);

  Kelon_->PowerToggle = false;
  Kelon_->SwingVToggle = false;

  Kelon_->TimerHours = 0;
  Kelon_->TimerHalfHour = 0;
}

void kelonAcEnsurePower(ir_send_ctx_t *sctx, KelonProtocol *Kelon_, const bool on) {
  int8_t previousDry = kelonAcGetDryGrade(Kelon_);
  kelonAcSetDryGrade(Kelon_, 2);
  kelonAcSetMode(Kelon_, kKelonModeSmart);
  kelonAcSend(sctx, Kelon_, kNoRepeat);

  kelonAcSetDryGrade(Kelon_, previousDry);
  kelonAcSetMode(Kelon_, Kelon_->previousMode);
  kelonAcSend(sctx, Kelon_, kNoRepeat);

  if (!on) {
    kelonAcSetTogglePower(Kelon_, true);
    kelonAcSend(sctx, Kelon_, kNoRepeat);
  }
}

void kelonAcSetTogglePower(KelonProtocol *Kelon_, const bool toggle) {
  Kelon_->PowerToggle = toggle;
}

bool kelonAcGetTogglePower(KelonProtocol *Kelon_) {
  return Kelon_->PowerToggle;
}

void kelonAcSetTemp(KelonProtocol *Kelon_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kKelonMinTemp, degrees);
  temp = MIN((uint8_t)kKelonMaxTemp, temp);
  Kelon_->previousTemp = Kelon_->Temperature;
  Kelon_->Temperature = temp - kKelonMinTemp;
}

uint8_t kelonAcGetTemp(KelonProtocol *Kelon_) {
  return Kelon_->Temperature + kKelonMinTemp;
}

void kelonAcSetFan(KelonProtocol *Kelon_, const uint8_t speed) {
  uint8_t fan = MIN(speed, (uint8_t)kKelonFanMax);

  Kelon_->previousFan = Kelon_->Fan;

  Kelon_->Fan = (((int16_t)fan - 4) * -1) % 4;
}

uint8_t kelonAcGetFan(KelonProtocol *Kelon_) {
  return (((int16_t)Kelon_->Fan - 4) * -1) % 4;
}

void kelonAcSetDryGrade(KelonProtocol *Kelon_, const int8_t grade) {
  int8_t drygrade = MAX((int8_t)kKelonDryGradeMin, grade);
  drygrade = MIN((int8_t)kKelonDryGradeMax, drygrade);

  uint8_t outval;
  if (drygrade < 0) {
    outval = 0x4 | ((uint8_t)(-drygrade) & 0x3);
  }
  else {
    outval = (uint8_t)drygrade & 0x3;
  }
  Kelon_->DehumidifierGrade = outval;
}

int8_t kelonAcGetDryGrade(KelonProtocol *Kelon_) {
  return (int8_t)(Kelon_->DehumidifierGrade & 0x3) *
         ((Kelon_->DehumidifierGrade & 0x4) ? -1 : 1);
}

void kelonAcSetMode(KelonProtocol *Kelon_, const uint8_t mode) {
  if (Kelon_->Mode == kKelonModeSmart || Kelon_->Mode == kKelonModeFan ||
      Kelon_->Mode == kKelonModeDry) {
    Kelon_->Temperature = Kelon_->previousTemp;
  }
  if (Kelon_->SuperCoolEnabled1) {

    Kelon_->SuperCoolEnabled1 = false;
    Kelon_->SuperCoolEnabled2 = false;
    Kelon_->Temperature = Kelon_->previousTemp;
    Kelon_->Fan = Kelon_->previousFan;
  }
  Kelon_->previousMode = Kelon_->Mode;

  switch (mode) {
    case kKelonModeSmart:
      kelonAcSetTemp(Kelon_, 26);
      Kelon_->SmartModeEnabled = true;
      Kelon_->Mode = mode;
      break;
    case kKelonModeDry:
    case kKelonModeFan:
      kelonAcSetTemp(Kelon_, 25);
      __attribute__((fallthrough));
    case kKelonModeCool:
    case kKelonModeHeat:
      Kelon_->Mode = mode;
      __attribute__((fallthrough));
    default:
      Kelon_->SmartModeEnabled = false;
  }
}

uint8_t kelonAcGetMode(KelonProtocol *Kelon_) { return Kelon_->Mode; }

void kelonAcSetToggleSwingVertical(KelonProtocol *Kelon_, const bool toggle) {
  Kelon_->SwingVToggle = toggle;
}

bool kelonAcGetToggleSwingVertical(KelonProtocol *Kelon_) {
  return Kelon_->SwingVToggle;
}

void kelonAcSetSleep(KelonProtocol *Kelon_, const bool on) {
  Kelon_->SleepEnabled = on;
}

bool kelonAcGetSleep(KelonProtocol *Kelon_) { return Kelon_->SleepEnabled; }

void kelonAcSetSupercool(KelonProtocol *Kelon_, const bool on) {
  if (on) {
    kelonAcSetTemp(Kelon_, kKelonMinTemp);
    kelonAcSetMode(Kelon_, kKelonModeCool);
    kelonAcSetFan(Kelon_, kKelonFanMax);
  } else {

    kelonAcSetMode(Kelon_, Kelon_->previousMode);
  }
  Kelon_->SuperCoolEnabled1 = on;
  Kelon_->SuperCoolEnabled2 = on;
}

bool kelonAcGetSupercool(KelonProtocol *Kelon_) {
  return Kelon_->SuperCoolEnabled1;
}

void kelonAcSetTimer(KelonProtocol *Kelon_, const uint16_t mins) {
  const uint16_t minutes = MIN((int)mins, 24 * 60);

  if (minutes / 60 >= 10) {
    uint8_t hours = minutes / 60 + 10;
    Kelon_->TimerHalfHour = hours & 1;
    Kelon_->TimerHours = hours >> 1;
  } else {
    Kelon_->TimerHalfHour = (minutes % 60) >= 30 ? 1 : 0;
    Kelon_->TimerHours = minutes / 60;
  }

  kelonAcSetTimerEnabled(Kelon_, true);
}

uint16_t kelonAcGetTimer(KelonProtocol *Kelon_) {
  if (Kelon_->TimerHours >= 10) {
    return ((uint16_t)((Kelon_->TimerHours << 1) | Kelon_->TimerHalfHour) - 10)
           * 60;
  }
  return (((uint16_t)Kelon_->TimerHours) * 60) +
         (Kelon_->TimerHalfHour ? 30 : 0);
}

void kelonAcSetTimerEnabled(KelonProtocol *Kelon_, const bool on) {
  Kelon_->TimerEnabled = on;
}

bool kelonAcGetTimerEnabled(KelonProtocol *Kelon_) {
  return Kelon_->TimerEnabled;
}

uint64_t kelonAcGetRaw(KelonProtocol *Kelon_) { return Kelon_->raw; }

void kelonAcSetRaw(KelonProtocol *Kelon_, const uint64_t new_code) {
  Kelon_->raw = new_code;
}

uint8_t kelonAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kKelonModeCool;
    case kHeatOpMode: return kKelonModeHeat;
    case kDryOpMode:  return kKelonModeDry;
    case kFanOpMode:  return kKelonModeFan;
    default:          return kKelonModeSmart;
  }
}

uint8_t kelonAcConvertFan(const fanspeed_t fan) {
  switch (fan) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kKelonFanMin;
    case kMediumFanSpeed: return kKelonFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kKelonFanMax;
    default:              return kKelonFanAuto;
  }
}

opmode_t kelonAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kKelonModeCool: return kCoolOpMode;
    case kKelonModeHeat: return kHeatOpMode;
    case kKelonModeDry:  return kDryOpMode;
    case kKelonModeFan:  return kFanOpMode;
    default:             return kAutoOpMode;
  }
}

fanspeed_t kelonAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kKelonFanMin:    return kLowFanSpeed;
    case kKelonFanMedium: return kMediumFanSpeed;
    case kKelonFanMax:    return kHighFanSpeed;
    default:              return kAutoFanSpeed;
  }
}

state_t kelonAcToCommon(KelonProtocol *Kelon_, const state_t *prev) {
  state_t result;
  result.protocol = KELON;
  result.model = -1;

  result.power = (prev == NULL || prev->power) ^ Kelon_->PowerToggle;
  result.mode = kelonAcToCommonMode(kelonAcGetMode(Kelon_));
  result.celsius = true;
  result.degrees = kelonAcGetTemp(Kelon_);
  result.fanspeed = kelonAcToCommonFanSpeed(kelonAcGetFan(Kelon_));

  result.swingv = kAutoSwingV;
  if (prev != NULL &&
      ((prev->swingv != kAutoSwingV) ^ Kelon_->SwingVToggle)) {
    result.swingv = kOffSwingV;
  }
  result.turbo = kelonAcGetSupercool(Kelon_);
  result.sleep = kelonAcGetSleep(Kelon_) ? 0 : -1;

  result.swingh = kOffSwingH;
  result.light = true;
  result.beep = true;
  result.quiet = false;
  result.filter = false;
  result.clean = false;
  result.econo = false;
  result.clock = -1;
  return result;
}

void kelonAcToString(KelonProtocol *Kelon_, char *buf, size_t cap) {
  addTempToString(buf, cap, kelonAcGetTemp(Kelon_), true, false);
  addModeToString(buf, cap, Kelon_->Mode, kKelonModeSmart, kKelonModeCool,
                  kKelonModeHeat, kKelonModeDry, kKelonModeFan);
  addFanToString(buf, cap, Kelon_->Fan, kKelonFanMax, kKelonFanMin, kKelonFanAuto,
                 kKelonFanAuto, kKelonFanMedium, kKelonFanMax);
  addBoolToString(buf, cap, Kelon_->SleepEnabled, kSleepStr, true);
  addSignedIntToString(buf, cap, kelonAcGetDryGrade(Kelon_), kDryStr, true);
  if (kelonAcGetTimerEnabled(Kelon_)) {
    if (kelonAcGetTimer(Kelon_) > 0) {
      addLabeledString(buf, cap, "", kTimerStr, true);
      minsToString(buf, cap, kelonAcGetTimer(Kelon_));
    } else {
      addLabeledString(buf, cap, kOnStr, kTimerStr, true);
    }
  } else {
    addLabeledString(buf, cap, kOffStr, kTimerStr, true);
  }
  addBoolToString(buf, cap, kelonAcGetSupercool(Kelon_), kTurboStr, true);
  if (kelonAcGetTogglePower(Kelon_)) {
    addBoolToString(buf, cap, true, kPowerToggleStr, true);
  }
  if (kelonAcGetToggleSwingVertical(Kelon_)) {
    addBoolToString(buf, cap, true, kSwingVToggleStr, true);
  }
}
