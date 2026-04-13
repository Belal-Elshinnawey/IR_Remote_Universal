// Copyright 2017 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Toshiba.h"
#include "irtext.h"
#include <string.h>

#define kToshibaAcHdrMark    4400
#define kToshibaAcHdrSpace   4300
#define kToshibaAcBitMark     580
#define kToshibaAcOneSpace   1600
#define kToshibaAcZeroSpace   490
#define kToshibaAcMinGap     4600
#define kToshibaAcUsualGap   7400

void sendToshibaAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kToshibaAcHdrMark, kToshibaAcHdrSpace,
               kToshibaAcBitMark, kToshibaAcOneSpace,
               kToshibaAcBitMark, kToshibaAcZeroSpace,
               kToshibaAcBitMark, kToshibaAcUsualGap,
               data, nbytes, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeToshibaAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (strict) {
    switch (nbits) {
      case kToshibaACBits:
      case kToshibaACBitsShort:
      case kToshibaACBitsLong:
        break;
      default:
        return false;
    }
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kToshibaAcHdrMark, kToshibaAcHdrSpace,
                     kToshibaAcBitMark, kToshibaAcOneSpace,
                     kToshibaAcBitMark, kToshibaAcZeroSpace,
                     kToshibaAcBitMark, kToshibaAcMinGap, true,
                     kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  if (strict) {
    const uint16_t length = nbits / 8;
    if (length < kToshibaAcMinLength) {
        return false;
    }
    if (results->state[length - 1] != xorBytes(results->state, length - 1, 0)) {
      return false;
    }
    if (!checkInvertedBytePairs(results->state, kToshibaAcInvertedLength)) {
      return false;
    }
  }

  results->decode_type = TOSHIBA_AC;
  results->bits = nbits;
  return true;
}

void toshibaAcSetStateLength(ToshibaProtocol *Toshiba_,
                                    const uint16_t size);
void toshibaAcChecksum(ToshibaProtocol *Toshiba_, const uint16_t length);
void toshibaAc_backupState(ToshibaProtocol *Toshiba_);
void toshibaAc_restoreState(ToshibaProtocol *Toshiba_);

uint16_t toshibaAcGetInternalStateLength(const uint8_t state[],
                                         const uint16_t size) {
  if (size < kToshibaAcLengthByte) {
      return 0;
  }
  return MIN((uint16_t)(state[kToshibaAcLengthByte] + kToshibaAcMinLength),
             (uint16_t)kToshibaACStateLengthLong);
}

uint16_t toshibaAcGetStateLength(ToshibaProtocol *Toshiba_) {
  return toshibaAcGetInternalStateLength(Toshiba_->raw,
                                         kToshibaACStateLengthLong);
}

void toshibaAcSetStateLength(ToshibaProtocol *Toshiba_,
                                    const uint16_t size) {
  if (size < kToshibaAcMinLength) {
      return;
  }
  Toshiba_->Length = size - kToshibaAcMinLength;
}

void toshibaAc_backupState(ToshibaProtocol *Toshiba_) {
  memcpy(Toshiba_->backup, Toshiba_->raw, kToshibaACStateLengthLong);
}

void toshibaAc_restoreState(ToshibaProtocol *Toshiba_) {
  memcpy(Toshiba_->raw, Toshiba_->backup, kToshibaACStateLengthLong);
}

uint8_t toshibaAcCalcChecksum(const uint8_t state[], const uint16_t length) {
  return length ? xorBytes(state, length - 1, 0) : 0;
}

bool toshibaAcValidChecksum(const uint8_t state[], const uint16_t length) {
  return length >= kToshibaAcMinLength &&
         state[length - 1] == toshibaAcCalcChecksum(state, length) &&
         checkInvertedBytePairs(state, kToshibaAcInvertedLength) &&
         toshibaAcGetInternalStateLength(state, length) == length;
}

void toshibaAcChecksum(ToshibaProtocol *Toshiba_, const uint16_t length) {
  if (length >= kToshibaAcMinLength) {
    Toshiba_->ShortMsg = (toshibaAcGetStateLength(Toshiba_) ==
                         kToshibaACStateLengthShort);
    Toshiba_->LongMsg  = (toshibaAcGetStateLength(Toshiba_) ==
                         kToshibaACStateLengthLong);
    invertBytePairs(Toshiba_->raw, kToshibaAcInvertedLength);

    Toshiba_->raw[length - 1] = toshibaAcCalcChecksum(Toshiba_->raw, length);
  }
}

void toshibaAcStateReset(ToshibaProtocol *Toshiba_) {
  static const uint8_t kReset[kToshibaACStateLength] = {
      0xF2, 0x0D, 0x03, 0xFC, 0x01};
  memcpy(Toshiba_->raw, kReset, kToshibaACStateLength);
  toshibaAcSetTemp(Toshiba_, 22);
  toshibaAcSetSwing(Toshiba_, kToshibaAcSwingOff);
  Toshiba_->prev_mode = toshibaAcGetMode(Toshiba_, false);
}

void toshibaAcBegin(void) {  }

void toshibaAcSend(ir_send_ctx_t *sctx, ToshibaProtocol *Toshiba_, const uint16_t repeat) {
  toshibaAc_backupState(Toshiba_);
  uint8_t tmp[kToshibaACStateLengthLong];
  toshibaAcGetRaw(Toshiba_, tmp);
  sendToshibaAC(sctx, tmp, toshibaAcGetStateLength(Toshiba_),
                repeat);
  if (Toshiba_->send_swing &&
      (toshibaAcGetStateLength(Toshiba_) != kToshibaACStateLengthShort)) {
    toshibaAcSetStateLength(Toshiba_, kToshibaACStateLengthShort);
    toshibaAcSetTemp(Toshiba_, kToshibaAcMinTemp);
    toshibaAcSetSwing(Toshiba_, Toshiba_->swing_mode);
    toshibaAcGetRaw(Toshiba_, tmp);
    sendToshibaAC(sctx, tmp, toshibaAcGetStateLength(Toshiba_),
                  repeat);
    toshibaAc_restoreState(Toshiba_);
  }
  Toshiba_->send_swing = false;
}

void toshibaAcGetRaw(ToshibaProtocol *Toshiba_, uint8_t *output) {
  toshibaAcChecksum(Toshiba_, toshibaAcGetStateLength(Toshiba_));
  memcpy(output, Toshiba_->raw, toshibaAcGetStateLength(Toshiba_));
}

void toshibaAcSetRaw(ToshibaProtocol *Toshiba_, const uint8_t newState[],
                     const uint16_t length) {
  memcpy(Toshiba_->raw, newState, length);
  Toshiba_->prev_mode = toshibaAcGetMode(Toshiba_, false);
  Toshiba_->send_swing = true;
}

void toshibaAcOn(ToshibaProtocol *Toshiba_)  { toshibaAcSetPower(Toshiba_, true); }
void toshibaAcOff(ToshibaProtocol *Toshiba_) { toshibaAcSetPower(Toshiba_, false); }

void toshibaAcSetPower(ToshibaProtocol *Toshiba_, const bool on) {
  if (on) {
    if (!toshibaAcGetPower(Toshiba_)) {
      toshibaAcSetMode(Toshiba_, Toshiba_->prev_mode);
    }
  } else {
    toshibaAcSetMode(Toshiba_, kToshibaAcOff);
  }
}

bool toshibaAcGetPower(ToshibaProtocol *Toshiba_) {
  return toshibaAcGetMode(Toshiba_, true) != kToshibaAcOff;
}

void toshibaAcSetTemp(ToshibaProtocol *Toshiba_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kToshibaAcMinTemp, degrees);
  temp = MIN((uint8_t)kToshibaAcMaxTemp, temp);
  Toshiba_->Temp = temp - kToshibaAcMinTemp;
}

uint8_t toshibaAcGetTemp(ToshibaProtocol *Toshiba_) {
  return Toshiba_->Temp + kToshibaAcMinTemp;
}

void toshibaAcSetFan(ToshibaProtocol *Toshiba_, const uint8_t speed) {
  uint8_t fan = speed;
  if (fan > kToshibaAcFanMax) {
      fan = kToshibaAcFanMax;
  }
  if (fan > kToshibaAcFanAuto) {
      fan++;
  }
  Toshiba_->Fan = fan;
}

uint8_t toshibaAcGetFan(ToshibaProtocol *Toshiba_) {
  uint8_t fan = Toshiba_->Fan;
  if (fan == kToshibaAcFanAuto) {
      return kToshibaAcFanAuto;
  }
  return --fan;
}

uint8_t toshibaAcGetSwing(ToshibaProtocol *Toshiba_, const bool raw) {
  return raw ? Toshiba_->Swing : Toshiba_->swing_mode;
}

void toshibaAcSetSwing(ToshibaProtocol *Toshiba_, const uint8_t setting) {
  switch (setting) {
    case kToshibaAcSwingStep:
    case kToshibaAcSwingOn:
    case kToshibaAcSwingOff:
    case kToshibaAcSwingToggle:
      Toshiba_->send_swing = true;
      Toshiba_->swing_mode = setting;
      if (toshibaAcGetStateLength(Toshiba_) == kToshibaACStateLengthShort) {
        Toshiba_->Swing = setting;
      }
  }
}

uint8_t toshibaAcGetMode(ToshibaProtocol *Toshiba_, const bool raw) {
  const uint8_t mode = Toshiba_->Mode;
  if (raw) {
      return mode;
  }
  switch (mode) {
    case kToshibaAcOff: return Toshiba_->prev_mode;
    default:            return mode;
  }
}

void toshibaAcSetMode(ToshibaProtocol *Toshiba_, const uint8_t mode) {
  if (mode != Toshiba_->prev_mode) {
    toshibaAcSetStateLength(Toshiba_, kToshibaACStateLength);
  }
  switch (mode) {
    case kToshibaAcAuto:
    case kToshibaAcCool:
    case kToshibaAcDry:
    case kToshibaAcHeat:
    case kToshibaAcFan:
      Toshiba_->prev_mode = mode;
      __attribute__((fallthrough));
    case kToshibaAcOff:
      Toshiba_->Mode = mode;
      break;
    default:
      Toshiba_->prev_mode = kToshibaAcAuto;
      Toshiba_->Mode = kToshibaAcAuto;
  }
}

bool toshibaAcGetTurbo(ToshibaProtocol *Toshiba_) {
  if (toshibaAcGetStateLength(Toshiba_) == kToshibaACStateLengthLong) {
    return Toshiba_->EcoTurbo == kToshibaAcTurboOn;
  }
  return false;
}

void toshibaAcSetTurbo(ToshibaProtocol *Toshiba_, const bool on) {
  if (on) {
    Toshiba_->EcoTurbo = kToshibaAcTurboOn;
    toshibaAcSetStateLength(Toshiba_, kToshibaACStateLengthLong);
  } else {
    if (!toshibaAcGetEcono(Toshiba_)) {
      toshibaAcSetStateLength(Toshiba_, kToshibaACStateLength);
    }
  }
}

bool toshibaAcGetEcono(ToshibaProtocol *Toshiba_) {
  if (toshibaAcGetStateLength(Toshiba_) == kToshibaACStateLengthLong) {
    return Toshiba_->EcoTurbo == kToshibaAcEconoOn;
  }
  return false;
}

void toshibaAcSetEcono(ToshibaProtocol *Toshiba_, const bool on) {
  if (on) {
    Toshiba_->EcoTurbo = kToshibaAcEconoOn;
    toshibaAcSetStateLength(Toshiba_, kToshibaACStateLengthLong);
  } else {
    if (!toshibaAcGetTurbo(Toshiba_)) {
      toshibaAcSetStateLength(Toshiba_, kToshibaACStateLength);
    }
  }
}

bool toshibaAcGetFilter(ToshibaProtocol *Toshiba_) {
  return (toshibaAcGetStateLength(Toshiba_) >= kToshibaACStateLength)
             ? Toshiba_->Filter
             : false;
}

void toshibaAcSetFilter(ToshibaProtocol *Toshiba_, const bool on) {
  Toshiba_->Filter = on;
  if (on) {
    toshibaAcSetStateLength(Toshiba_,
                            MIN((uint16_t)kToshibaACStateLength,
                                toshibaAcGetStateLength(Toshiba_)));
  }
}

uint8_t toshibaAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kToshibaAcCool;
    case kHeatOpMode: return kToshibaAcHeat;
    case kDryOpMode:  return kToshibaAcDry;
    case kFanOpMode:  return kToshibaAcFan;
    case kOffOpMode:  return kToshibaAcOff;
    default:          return kToshibaAcAuto;
  }
}

uint8_t toshibaAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kToshibaAcFanMax - 4;
    case kLowFanSpeed:    return kToshibaAcFanMax - 3;
    case kMediumFanSpeed: return kToshibaAcFanMax - 2;
    case kHighFanSpeed:   return kToshibaAcFanMax - 1;
    case kMaxFanSpeed:    return kToshibaAcFanMax;
    default:              return kToshibaAcFanAuto;
  }
}

opmode_t toshibaAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kToshibaAcCool: return kCoolOpMode;
    case kToshibaAcHeat: return kHeatOpMode;
    case kToshibaAcDry:  return kDryOpMode;
    case kToshibaAcFan:  return kFanOpMode;
    case kToshibaAcOff:  return kOffOpMode;
    default:             return kAutoOpMode;
  }
}

fanspeed_t toshibaAcToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kToshibaAcFanMax:     return kMaxFanSpeed;
    case kToshibaAcFanMax - 1: return kHighFanSpeed;
    case kToshibaAcFanMax - 2: return kMediumFanSpeed;
    case kToshibaAcFanMax - 3: return kLowFanSpeed;
    case kToshibaAcFanMax - 4: return kMinFanSpeed;
    default:                   return kAutoFanSpeed;
  }
}

state_t toshibaAcToCommon(ToshibaProtocol *Toshiba_, const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
    result = *prev;
  } else {
    result.swingv = kOffSwingV;
  }
  result.protocol = TOSHIBA_AC;
  result.model = -1;
  if (toshibaAcGetStateLength(Toshiba_) != kToshibaACStateLengthShort) {
    result.power = toshibaAcGetPower(Toshiba_);
    result.mode = toshibaAcToCommonMode(toshibaAcGetMode(Toshiba_, false));
    result.celsius = true;
    result.degrees = toshibaAcGetTemp(Toshiba_);
    result.fanspeed = toshibaAcToCommonFanSpeed(toshibaAcGetFan(Toshiba_));
    result.turbo = toshibaAcGetTurbo(Toshiba_);
    result.econo = toshibaAcGetEcono(Toshiba_);
    result.filter = toshibaAcGetFilter(Toshiba_);
  }
  switch (toshibaAcGetSwing(Toshiba_, false)) {
    case kToshibaAcSwingOn:
      result.swingv = kAutoSwingV;
      break;
    case kToshibaAcSwingToggle:
      if (prev != NULL && prev->swingv != kOffSwingV) {
        result.swingv = kOffSwingV;
      }
      else {
        result.swingv = kAutoSwingV;
      }
      break;
    default: result.swingv = kOffSwingV;
  }

  result.light = false;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void toshibaAcToString(ToshibaProtocol *Toshiba_, char *buf, size_t cap) {
  addTempToString(buf, cap, toshibaAcGetTemp(Toshiba_), true, false);
  switch (toshibaAcGetStateLength(Toshiba_)) {
    case kToshibaACStateLengthShort:
      addIntToString(buf, cap, toshibaAcGetSwing(Toshiba_, true), kSwingVStr, true);
      switch (toshibaAcGetSwing(Toshiba_, true)) {
        case kToshibaAcSwingOff:
          addLabeledString(buf, cap, kOffStr, kSwingVStr, true);
          break;
        case kToshibaAcSwingOn:
          addLabeledString(buf, cap, kOnStr, kSwingVStr, true);
          break;
        case kToshibaAcSwingStep:
          addLabeledString(buf, cap, kStepStr, kSwingVStr, true);
          break;
        case kToshibaAcSwingToggle:
          addLabeledString(buf, cap, kToggleStr, kSwingVStr, true);
          break;
        default:
          addLabeledString(buf, cap, kUnknownStr, kSwingVStr, true);
      }
      break;
    case kToshibaACStateLengthLong:
    case kToshibaACStateLength:
    default:
      addBoolToString(buf, cap, toshibaAcGetPower(Toshiba_), kPowerStr, true);
      if (toshibaAcGetPower(Toshiba_)) {
        addModeToString(buf, cap, toshibaAcGetMode(Toshiba_, false),
                        kToshibaAcAuto, kToshibaAcCool, kToshibaAcHeat,
                        kToshibaAcDry, kToshibaAcFan);
      }
      addFanToString(buf, cap, toshibaAcGetFan(Toshiba_), kToshibaAcFanMax,
                     kToshibaAcFanMin, kToshibaAcFanAuto, kToshibaAcFanAuto,
                     kToshibaAcFanMed, kToshibaAcFanMax);
      addBoolToString(buf, cap, toshibaAcGetTurbo(Toshiba_), kTurboStr, true);
      addBoolToString(buf, cap, toshibaAcGetEcono(Toshiba_), kEconoStr, true);
      addBoolToString(buf, cap, toshibaAcGetFilter(Toshiba_), kFilterStr, true);
  }
}
