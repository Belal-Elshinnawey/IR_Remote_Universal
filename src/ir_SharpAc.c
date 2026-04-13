// Copyright 2019 crankyoldgit
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Sharp.h"
#include "irtext.h"
#include <string.h>

#define kSharpAcHdrMark    3800
#define kSharpAcHdrSpace   1900
#define kSharpAcBitMark     470
#define kSharpAcZeroSpace   500
#define kSharpAcOneSpace   1400
#define kSharpAcGap       kDefaultMessageGap
#define kSharpAcFreq         38

void sendSharpAc(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat) {
  if (nbytes < kSharpAcStateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kSharpAcHdrMark, kSharpAcHdrSpace,
               kSharpAcBitMark, kSharpAcOneSpace,
               kSharpAcBitMark, kSharpAcZeroSpace,
               kSharpAcBitMark, kSharpAcGap,
               data, nbytes, kSharpAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeSharpAc(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (strict && nbits != kSharpAcBits) {
      return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, nbits,
                                kSharpAcHdrMark, kSharpAcHdrSpace,
                                kSharpAcBitMark, kSharpAcOneSpace,
                                kSharpAcBitMark, kSharpAcZeroSpace,
                                kSharpAcBitMark, kSharpAcGap, true,
                                kUseDefTol, kMarkExcess, false);
  if (!used) {
      return false;
  }

  if (strict) {
    const uint16_t length = kSharpAcStateLength;
    if (GETBITS8(results->state[length - 1], kHighNibble, kNibbleSize) !=
        sharpAcCalcChecksum(results->state, length)) {
        return false;
    }
  }

  results->decode_type = SHARP_AC;
  results->bits = nbits;
  return true;
}

uint8_t sharpAcCalcChecksum(uint8_t state[], const uint16_t length) {
  uint8_t xorsum = xorBytes(state, length - 1, 0);
  xorsum ^= GETBITS8(state[length - 1], kLowNibble, kNibbleSize);
  xorsum ^= GETBITS8(xorsum, kHighNibble, kNibbleSize);
  return GETBITS8(xorsum, kLowNibble, kNibbleSize);
}

bool sharpAcValidChecksum(uint8_t state[], const uint16_t length) {
  return GETBITS8(state[length - 1], kHighNibble, kNibbleSize) ==
         sharpAcCalcChecksum(state, length);
}

void sharpAcChecksum(SharpProtocol *Sharp_) {
  Sharp_->Sum = sharpAcCalcChecksum(Sharp_->raw, kSharpAcStateLength);
}

void sharpAcStateReset(SharpProtocol *Sharp_) {
  static const uint8_t kReset[kSharpAcStateLength] = {
      0xAA, 0x5A, 0xCF, 0x10, 0x00, 0x01, 0x00, 0x00, 0x08, 0x80, 0x00, 0xE0,
      0x01};
  memcpy(Sharp_->raw, kReset, kSharpAcStateLength);
  Sharp_->userTemp = sharpAcGetTemp(Sharp_);
  Sharp_->userMode = Sharp_->Mode;
  Sharp_->userFan = Sharp_->Fan;
  Sharp_->model = sharpAcGetModel(Sharp_, true);
}

void sharpAcBegin(void) {  }

void sharpAcSend(ir_send_ctx_t *sctx, SharpProtocol *Sharp_, const uint16_t repeat) {
  uint8_t tmp[kSharpAcStateLength];

  sharpAcGetRaw(Sharp_, tmp);

  sendSharpAc(sctx, tmp, kSharpAcStateLength, repeat);
}

void sharpAcGetRaw(SharpProtocol *Sharp_, uint8_t *output) {
  sharpAcChecksum(Sharp_);

  memcpy(output, Sharp_->raw, kSharpAcStateLength);
}

void sharpAcSetRaw(SharpProtocol *Sharp_, const uint8_t new_code[],
                   const uint16_t length) {
  memcpy(Sharp_->raw, new_code, MIN(length, (uint16_t)kSharpAcStateLength));
  Sharp_->model = sharpAcGetModel(Sharp_, true);
}

void sharpAcSetModel(SharpProtocol *Sharp_,
                     const sharp_ac_remote_model_t model) {
  switch (model) {
    case A705:
    case A903:
      Sharp_->model = model;
      Sharp_->Model = true;
      break;
    default:
      Sharp_->model = A907;
      Sharp_->Model = false;
  }
  Sharp_->Model2 = (Sharp_->model != A907);
  sharpAcSetMode(Sharp_, Sharp_->Mode, true);
}

sharp_ac_remote_model_t sharpAcGetModel(SharpProtocol *Sharp_, const bool raw) {
  if (raw) {
    if (Sharp_->Model2) {
      if (Sharp_->Model) {
          return A705;
      }
      return A903;
    }
    return A907;
  }
  return Sharp_->model;
}

void sharpAcSetPowerSpecial(SharpProtocol *Sharp_, const uint8_t value) {
  Sharp_->PowerSpecial = value;
}
void sharpAcClearPowerSpecial(SharpProtocol *Sharp_) {
  sharpAcSetPowerSpecial(Sharp_, Sharp_->PowerSpecial & kSharpAcPowerOn);
}

bool sharpAcIsPowerSpecial(SharpProtocol *Sharp_) {
  switch (Sharp_->PowerSpecial) {
    case kSharpAcPowerSetSpecialOff:
    case kSharpAcPowerSetSpecialOn:
    case kSharpAcPowerTimerSetting: return true;
    default: return false;
  }
}

void sharpAcOn(SharpProtocol *Sharp_)  { sharpAcSetPower(Sharp_, true, true); }
void sharpAcOff(SharpProtocol *Sharp_) { sharpAcSetPower(Sharp_, false, true); }

void sharpAcSetPower(SharpProtocol *Sharp_, const bool on, const bool prev_on) {
  sharpAcSetPowerSpecial(Sharp_, on ? (prev_on ? kSharpAcPowerOn
                                               : kSharpAcPowerOnFromOff)
                                    : kSharpAcPowerOff);
  if (Sharp_->Clean) {
      sharpAcSetClean(Sharp_, false);
  }
  Sharp_->Special = kSharpAcSpecialPower;
}

bool sharpAcGetPower(SharpProtocol *Sharp_) {
  switch (Sharp_->PowerSpecial) {
    case kSharpAcPowerUnknown:
    case kSharpAcPowerOff: return false;
    default: return true;
  }
}

void sharpAcSetSpecial(SharpProtocol *Sharp_, const uint8_t mode) {
  switch (mode) {
    case kSharpAcSpecialPower:
    case kSharpAcSpecialTurbo:
    case kSharpAcSpecialTempEcono:
    case kSharpAcSpecialFan:
    case kSharpAcSpecialSwing:
    case kSharpAcSpecialTimer:
    case kSharpAcSpecialTimerHalfHour:
      Sharp_->Special = mode;
      break;
    default:
      Sharp_->Special = kSharpAcSpecialPower;
  }
}

uint8_t sharpAcGetSpecial(SharpProtocol *Sharp_) { return Sharp_->Special; }

void sharpAcSetTemp(SharpProtocol *Sharp_, const uint8_t temp, const bool save) {
  switch (Sharp_->Mode) {
    case kSharpAcAuto:
    case kSharpAcDry:
      Sharp_->raw[kSharpAcByteTemp] = 0;
      return;
    default:
      switch (sharpAcGetModel(Sharp_, false)) {
        case A705:
          Sharp_->raw[kSharpAcByteTemp] = 0xD0;
          break;
        default:
          Sharp_->raw[kSharpAcByteTemp] = 0xC0;
      }
  }
  uint8_t degrees = MAX(temp, (uint8_t)kSharpAcMinTemp);
  degrees = MIN(degrees, (uint8_t)kSharpAcMaxTemp);
  if (save) {
      Sharp_->userTemp = degrees;
  }
  Sharp_->Temp = degrees - kSharpAcMinTemp;
  Sharp_->Special = kSharpAcSpecialTempEcono;
  sharpAcClearPowerSpecial(Sharp_);
}

uint8_t sharpAcGetTemp(SharpProtocol *Sharp_) {
  return Sharp_->Temp + kSharpAcMinTemp;
}

uint8_t sharpAcGetMode(SharpProtocol *Sharp_) { return Sharp_->Mode; }

void sharpAcSetMode(SharpProtocol *Sharp_, const uint8_t mode, const bool save) {
  uint8_t realMode = mode;
  if (mode == kSharpAcHeat) {
    switch (sharpAcGetModel(Sharp_, false)) {
      case A705:
      case A903:
        realMode = kSharpAcFan;
        break;
      default:
        break;
    }
  }
  switch (realMode) {
    case kSharpAcAuto:
    case kSharpAcDry:
      sharpAcSetFan(Sharp_, kSharpAcFanAuto, false);
      __attribute__((fallthrough));
    case kSharpAcCool:
    case kSharpAcHeat:
      Sharp_->Mode = realMode;
      break;
    default:
      sharpAcSetFan(Sharp_, kSharpAcFanAuto, false);
      Sharp_->Mode = kSharpAcAuto;
  }
  sharpAcSetTemp(Sharp_, Sharp_->userTemp, false);
  if (save) {
      Sharp_->userMode = Sharp_->Mode;
  }
  Sharp_->Special = kSharpAcSpecialPower;
  sharpAcClearPowerSpecial(Sharp_);
}

void sharpAcSetFan(SharpProtocol *Sharp_, const uint8_t speed, const bool save) {
  switch (speed) {
    case kSharpAcFanAuto:
    case kSharpAcFanMin:
    case kSharpAcFanMed:
    case kSharpAcFanHigh:
    case kSharpAcFanMax:
      Sharp_->Fan = speed;
      if (save) {
          Sharp_->userFan = speed;
      }
      break;
    default:
      Sharp_->Fan = kSharpAcFanAuto;
      Sharp_->userFan = kSharpAcFanAuto;
  }
  Sharp_->Special = kSharpAcSpecialFan;
  sharpAcClearPowerSpecial(Sharp_);
}

uint8_t sharpAcGetFan(SharpProtocol *Sharp_) { return Sharp_->Fan; }

bool sharpAcGetTurbo(SharpProtocol *Sharp_) {
  return (Sharp_->PowerSpecial == kSharpAcPowerSetSpecialOn) &&
         (Sharp_->Special == kSharpAcSpecialTurbo);
}

void sharpAcSetTurbo(SharpProtocol *Sharp_, const bool on) {
  if (on) {
      sharpAcSetFan(Sharp_, kSharpAcFanMax, true);
  }
  sharpAcSetPowerSpecial(Sharp_, on ? kSharpAcPowerSetSpecialOn
                                    : kSharpAcPowerSetSpecialOff);
  Sharp_->Special = kSharpAcSpecialTurbo;
}

uint8_t sharpAcGetSwingV(SharpProtocol *Sharp_) { return Sharp_->Swing; }

void sharpAcSetSwingV(SharpProtocol *Sharp_, const uint8_t position,
                      const bool force) {
  switch (position) {
    case kSharpAcSwingVCoanda:
      if (!force && sharpAcGetMode(Sharp_) != kSharpAcHeat) {
        sharpAcSetSwingV(Sharp_, kSharpAcSwingVLow, false);
        return;
      }
      __attribute__((fallthrough));
    case kSharpAcSwingVHigh:
    case kSharpAcSwingVMid:
    case kSharpAcSwingVLow:
    case kSharpAcSwingVToggle:
    case kSharpAcSwingVOff:
    case kSharpAcSwingVLast:
      Sharp_->Special = kSharpAcSpecialSwing;
      __attribute__((fallthrough));
    case kSharpAcSwingVIgnore:
      Sharp_->Swing = position;
  }
}

uint8_t sharpAcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV:
    case kHighSwingV:    return kSharpAcSwingVHigh;
    case kMiddleSwingV:  return kSharpAcSwingVMid;
    case kLowSwingV:     return kSharpAcSwingVLow;
    case kLowestSwingV:  return kSharpAcSwingVCoanda;
    case kAutoSwingV:    return kSharpAcSwingVToggle;
    case kOffSwingV:     return kSharpAcSwingVOff;
    default:             return kSharpAcSwingVIgnore;
  }
}

bool sharpAcGetSwingToggle(SharpProtocol *Sharp_) {
  return sharpAcGetSwingV(Sharp_) == kSharpAcSwingVToggle;
}

void sharpAcSetSwingToggle(SharpProtocol *Sharp_, const bool on) {
  sharpAcSetSwingV(Sharp_, on ? kSharpAcSwingVToggle : kSharpAcSwingVIgnore,
                   false);
  if (on) {
      Sharp_->Special = kSharpAcSpecialSwing;
  }
}

bool sharpAcGetIon(SharpProtocol *Sharp_) { return Sharp_->Ion; }

void sharpAcSetIon(SharpProtocol *Sharp_, const bool on) {
  Sharp_->Ion = on;
  sharpAcClearPowerSpecial(Sharp_);
  if (on) {
      Sharp_->Special = kSharpAcSpecialSwing;
  }
}

bool sharpAc_getEconoToggle(SharpProtocol *Sharp_) {
  return (Sharp_->PowerSpecial == kSharpAcPowerSetSpecialOn) &&
         (Sharp_->Special == kSharpAcSpecialTempEcono);
}

void sharpAc_setEconoToggle(SharpProtocol *Sharp_, const bool on) {
  if (on) {
      Sharp_->Special = kSharpAcSpecialTempEcono;
  }
  sharpAcSetPowerSpecial(Sharp_, on ? kSharpAcPowerSetSpecialOn
                                    : kSharpAcPowerSetSpecialOff);
}

void sharpAcSetEconoToggle(SharpProtocol *Sharp_, const bool on) {
  if (Sharp_->model == A907) {
      sharpAc_setEconoToggle(Sharp_, on);
  }
}

bool sharpAcGetEconoToggle(SharpProtocol *Sharp_) {
  return Sharp_->model == A907 && sharpAc_getEconoToggle(Sharp_);
}

void sharpAcSetLightToggle(SharpProtocol *Sharp_, const bool on) {
  if (Sharp_->model != A907) {
      sharpAc_setEconoToggle(Sharp_, on);
  }
}

bool sharpAcGetLightToggle(SharpProtocol *Sharp_) {
  return Sharp_->model != A907 && sharpAc_getEconoToggle(Sharp_);
}

uint16_t sharpAcGetTimerTime(SharpProtocol *Sharp_) {
  return Sharp_->TimerHours * kSharpAcTimerIncrement * 2 +
         ((Sharp_->Special == kSharpAcSpecialTimerHalfHour)
              ? kSharpAcTimerIncrement
              : 0);
}

bool sharpAcGetTimerEnabled(SharpProtocol *Sharp_) {
  return Sharp_->TimerEnabled;
}
bool sharpAcGetTimerType(SharpProtocol *Sharp_) { return Sharp_->TimerType; }

void sharpAcSetTimer(SharpProtocol *Sharp_, bool enable, bool timer_type,
                     uint16_t mins) {
  uint8_t half_hours = MIN((uint16_t)(mins / kSharpAcTimerIncrement),
                           (uint16_t)(kSharpAcTimerHoursMax * 2));
  if (half_hours == 0) {
      enable = false;
  }
  if (!enable) {
    half_hours = 0;
    timer_type = kSharpAcOffTimerType;
  }
  Sharp_->TimerEnabled = enable;
  Sharp_->TimerType = timer_type;
  Sharp_->TimerHours = half_hours / 2;
  Sharp_->Special = (half_hours % 2) ? kSharpAcSpecialTimerHalfHour
                                     : kSharpAcSpecialTimer;
  sharpAcSetPowerSpecial(Sharp_, kSharpAcPowerTimerSetting);
}

bool sharpAcGetClean(SharpProtocol *Sharp_) { return Sharp_->Clean; }

void sharpAcSetClean(SharpProtocol *Sharp_, const bool on) {
  if (on) {
    sharpAcSetMode(Sharp_, kSharpAcDry, false);
    sharpAcSetPower(Sharp_, true, false);
  } else {
    sharpAcSetMode(Sharp_, Sharp_->userMode, false);
    sharpAcSetFan(Sharp_, Sharp_->userFan, false);
  }
  Sharp_->Clean = on;
  sharpAcClearPowerSpecial(Sharp_);
}

uint8_t sharpAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kSharpAcCool;
    case kHeatOpMode: return kSharpAcHeat;
    case kDryOpMode:  return kSharpAcDry;
    default:          return kSharpAcAuto;
  }
}

uint8_t sharpAcConvertFan(const fanspeed_t speed,
                          const sharp_ac_remote_model_t model) {
  switch (model) {
    case A705:
    case A903:
      switch (speed) {
        case kLowFanSpeed:    return kSharpAcFanA705Low;
        case kMediumFanSpeed: return kSharpAcFanA705Med;
        default: break;
      }
      __attribute__((fallthrough));
    default:
      switch (speed) {
        case kMinFanSpeed:
        case kLowFanSpeed:    return kSharpAcFanMin;
        case kMediumFanSpeed: return kSharpAcFanMed;
        case kHighFanSpeed:   return kSharpAcFanHigh;
        case kMaxFanSpeed:    return kSharpAcFanMax;
        default:              return kSharpAcFanAuto;
      }
  }
}

opmode_t sharpAcToCommonMode(SharpProtocol *Sharp_, const uint8_t mode) {
  switch (mode) {
    case kSharpAcCool: return kCoolOpMode;
    case kSharpAcHeat: return kHeatOpMode;
    case kSharpAcDry:  return kDryOpMode;
    case kSharpAcAuto:
      switch (sharpAcGetModel(Sharp_, false)) {
        case A705: return kFanOpMode;
        default:   return kAutoOpMode;
      }
    default: return kAutoOpMode;
  }
}

fanspeed_t sharpAcToCommonFanSpeed(SharpProtocol *Sharp_, const uint8_t speed) {
  switch (sharpAcGetModel(Sharp_, false)) {
    case A705:
    case A903:
      switch (speed) {
        case kSharpAcFanA705Low: return kLowFanSpeed;
        case kSharpAcFanA705Med: return kMediumFanSpeed;
        default: break;
      }
      __attribute__((fallthrough));
    default:
      switch (speed) {
        case kSharpAcFanMax:  return kMaxFanSpeed;
        case kSharpAcFanHigh: return kHighFanSpeed;
        case kSharpAcFanMed:  return kMediumFanSpeed;
        case kSharpAcFanMin:  return kMinFanSpeed;
        default:              return kAutoFanSpeed;
      }
  }
}

swingv_t sharpAcToCommonSwingV(const uint8_t pos, const opmode_t mode) {
  switch (pos) {
    case kSharpAcSwingVHigh:   return kHighestSwingV;
    case kSharpAcSwingVMid:    return kMiddleSwingV;
    case kSharpAcSwingVLow:    return kLowSwingV;
    case kSharpAcSwingVCoanda:
      switch (mode) {
        case kCoolOpMode: return kHighestSwingV;
        case kHeatOpMode: return kLowestSwingV;
        default:          return kOffSwingV;
      }
    case kSharpAcSwingVToggle: return kAutoSwingV;
    default:                   return kOffSwingV;
  }
}

state_t sharpAcToCommon(SharpProtocol *Sharp_) {
  state_t result = state_t_init;
  result.protocol = SHARP_AC;
  result.model = sharpAcGetModel(Sharp_, false);
  result.power = sharpAcGetPower(Sharp_);
  result.mode = sharpAcToCommonMode(Sharp_, Sharp_->Mode);
  result.celsius = true;
  result.degrees = sharpAcGetTemp(Sharp_);
  result.fanspeed = sharpAcToCommonFanSpeed(Sharp_, Sharp_->Fan);
  result.turbo = sharpAcGetTurbo(Sharp_);
  if (sharpAcGetSwingV(Sharp_) != kSharpAcSwingVIgnore) {
    result.swingv = sharpAcToCommonSwingV(sharpAcGetSwingV(Sharp_), result.mode);
  }
  else {
    result.swingv = kOffSwingV;
  }
  result.filter = Sharp_->Ion;
  result.econo = sharpAcGetEconoToggle(Sharp_);
  result.light = sharpAcGetLightToggle(Sharp_);
  result.clean = Sharp_->Clean;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void sharpAcToString(SharpProtocol *Sharp_, char *buf, size_t cap) {
  const sharp_ac_remote_model_t model = sharpAcGetModel(Sharp_, false);
  addModelToString(buf, cap, SHARP_AC, model, false);
  addLabeledString(buf, cap,
                   sharpAcIsPowerSpecial(Sharp_) ? "-"
                                           : (sharpAcGetPower(Sharp_) ? kOnStr
                                                                : kOffStr),
                   kPowerStr, true);
  const uint8_t mode = Sharp_->Mode;
  addModeToString(buf, cap, mode,
                  (model == A907) ? kSharpAcAuto : 255,
                  kSharpAcCool, kSharpAcHeat, kSharpAcDry, kSharpAcFan);
  addTempToString(buf, cap, sharpAcGetTemp(Sharp_), true, true);
  switch (model) {
    case A705:
    case A903:
      addFanToString(buf, cap, Sharp_->Fan, kSharpAcFanMax, kSharpAcFanA705Low,
                     kSharpAcFanAuto, kSharpAcFanAuto, kSharpAcFanA705Med,
                     kSharpAcFanMax);
      break;
    default:
      addFanToString(buf, cap, Sharp_->Fan, kSharpAcFanMax, kSharpAcFanMin,
                     kSharpAcFanAuto, kSharpAcFanAuto, kSharpAcFanMed,
                     kSharpAcFanMax);
  }
  if (sharpAcGetSwingV(Sharp_) == kSharpAcSwingVIgnore) {
    addIntToString(buf, cap, kSharpAcSwingVIgnore, kSwingVStr, true);
  } else {
    addSwingVToString(buf, cap, sharpAcGetSwingV(Sharp_), 0xFF,
                      (mode == kSharpAcCool) ? kSharpAcSwingVCoanda
                                             : kSharpAcSwingVToggle,
                      kSharpAcSwingVHigh,
                      0xFF,
                      kSharpAcSwingVMid,
                      0xFF,
                      kSharpAcSwingVLow,
                      kSharpAcSwingVCoanda,
                      kSharpAcSwingVOff,
                      kSharpAcSwingVToggle,
                      0xFF, 0xFF);
  }
  addBoolToString(buf, cap, sharpAcGetTurbo(Sharp_), kTurboStr, true);
  addBoolToString(buf, cap, Sharp_->Ion, kIonStr, true);
  switch (model) {
    case A705:
    case A903:
      addToggleToString(buf, cap, sharpAcGetLightToggle(Sharp_), kLightStr, true);
      break;
    default:
      addToggleToString(buf, cap, sharpAcGetEconoToggle(Sharp_), kEconoStr, true);
  }
  addBoolToString(buf, cap, Sharp_->Clean, kCleanStr, true);
  if (Sharp_->TimerEnabled) {
    char tbuf[16];
    tbuf[0] = '\0';
    minsToString(tbuf, sizeof(tbuf), sharpAcGetTimerTime(Sharp_));
    addLabeledString(buf, cap, tbuf,
                     Sharp_->TimerType ? kOnTimerStr : kOffTimerStr, true);
  }
}
