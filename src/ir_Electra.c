// Copyright 2018-2021 David Conran
#include "ir_Electra.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kElectraAcHdrMark     9166
#define kElectraAcBitMark     646
#define kElectraAcHdrSpace    4470
#define kElectraAcOneSpace    1647
#define kElectraAcZeroSpace   547
#define kElectraAcMessageGap  kDefaultMessageGap

void sendElectraAC(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kElectraAcHdrMark, kElectraAcHdrSpace,
               kElectraAcBitMark, kElectraAcOneSpace,
               kElectraAcBitMark, kElectraAcZeroSpace,
               kElectraAcBitMark, kElectraAcMessageGap,
               data, nbytes, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeElectraAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (strict && nbits != kElectraAcBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                   results->rawlen - offset, nbits,
                   kElectraAcHdrMark, kElectraAcHdrSpace,
                   kElectraAcBitMark, kElectraAcOneSpace,
                   kElectraAcBitMark, kElectraAcZeroSpace,
                   kElectraAcBitMark, kElectraAcMessageGap, true,
                   kUseDefTol, 0, false)) {
      return false;
  }

  if (strict && !electraAcValidChecksum(results->state, kElectraAcStateLength)) {
    return false;
  }

  results->decode_type = ELECTRA_AC;
  results->bits = nbits;
  return true;
}

void IRElectraAc(ir_send_ctx_t *sctx, ElectraProtocol *Electra_, const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  electraAcStateReset(Electra_);
}

void electraAcStateReset(ElectraProtocol *Electra_) {
  for (uint8_t i = 1; i < kElectraAcStateLength - 2; i++) {
      Electra_->raw[i] = 0;
  }
  Electra_->raw[0] = 0xC3;
  Electra_->LightToggle = kElectraAcLightToggleOff;
}

void electraAcBegin(void) { return; }

uint8_t electraAcCalcChecksum(const uint8_t state[], const uint16_t length) {
  if (length == 0) {
      return state[0];
  }
  return sumBytes8(state, length - 1, 0);
}

bool electraAcValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return true;
  }
  return (state[length - 1] == electraAcCalcChecksum(state, length));
}

void electraAcChecksum(ElectraProtocol *Electra_, const uint16_t length) {
  if (length < 2) {
      return;
  }
  Electra_->Sum = electraAcCalcChecksum(Electra_->raw, length);
}

void electraAcSend(ir_send_ctx_t *sctx, ElectraProtocol *Electra_, const uint16_t repeat) {
  uint8_t tmp[kElectraAcStateLength];

  electraAcGetRaw(Electra_, tmp);

  sendElectraAC(sctx, tmp, kElectraAcStateLength, repeat);
}

void electraAcGetRaw(ElectraProtocol *Electra_, uint8_t *output) {
  electraAcChecksum(Electra_, kElectraAcStateLength);

  memcpy(output, Electra_->raw, kElectraAcStateLength);
}

void electraAcSetRaw(ElectraProtocol *Electra_, const uint8_t new_code[], const uint16_t length) {
  memcpy(Electra_->raw, new_code, MIN(length, kElectraAcStateLength));
}

void electraAcOn(ElectraProtocol *Electra_) { electraAcSetPower(Electra_, true); }
void electraAcOff(ElectraProtocol *Electra_) { electraAcSetPower(Electra_, false); }
void electraAcSetPower(ElectraProtocol *Electra_, const bool on) { Electra_->Power = on; }
bool electraAcGetPower(ElectraProtocol *Electra_) { return Electra_->Power; }

void electraAcSetMode(ElectraProtocol *Electra_, const uint8_t mode) {
  switch (mode) {
    case kElectraAcAuto:
    case kElectraAcDry:
    case kElectraAcCool:
    case kElectraAcHeat:
    case kElectraAcFan:
      Electra_->Mode = mode;
      break;
    default:
      Electra_->Mode = kElectraAcAuto;
  }
}

uint8_t electraAcGetMode(ElectraProtocol *Electra_) { return Electra_->Mode; }

uint8_t electraAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kElectraAcCool;
    case kHeatOpMode: return kElectraAcHeat;
    case kDryOpMode:  return kElectraAcDry;
    case kFanOpMode:  return kElectraAcFan;
    default:          return kElectraAcAuto;
  }
}

opmode_t electraAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kElectraAcCool: return kCoolOpMode;
    case kElectraAcHeat: return kHeatOpMode;
    case kElectraAcDry:  return kDryOpMode;
    case kElectraAcFan:  return kFanOpMode;
    default:             return kAutoOpMode;
  }
}

void electraAcSetTemp(ElectraProtocol *Electra_, const uint8_t temp) {
  uint8_t newtemp = MAX(kElectraAcMinTemp, temp);
  newtemp = MIN(kElectraAcMaxTemp, newtemp) - kElectraAcTempDelta;
  Electra_->Temp = newtemp;
}

uint8_t electraAcGetTemp(ElectraProtocol *Electra_) {
  return Electra_->Temp + kElectraAcTempDelta;
}

void electraAcSetFan(ElectraProtocol *Electra_, const uint8_t speed) {
  switch (speed) {
    case kElectraAcFanAuto:
    case kElectraAcFanHigh:
    case kElectraAcFanMed:
    case kElectraAcFanLow:
      Electra_->Fan = speed;
      break;
    default:
      Electra_->Fan = kElectraAcFanAuto;
  }
}

uint8_t electraAcGetFan(ElectraProtocol *Electra_) { return Electra_->Fan; }

uint8_t electraAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kElectraAcFanLow;
    case kMediumFanSpeed: return kElectraAcFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kElectraAcFanHigh;
    default:              return kElectraAcFanAuto;
  }
}

fanspeed_t electraAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kElectraAcFanHigh: return kMaxFanSpeed;
    case kElectraAcFanMed:  return kMediumFanSpeed;
    case kElectraAcFanLow:  return kMinFanSpeed;
    default:                return kAutoFanSpeed;
  }
}

void electraAcSetSwingV(ElectraProtocol *Electra_, const bool on) {
  Electra_->SwingV = (on ? kElectraAcSwingOn : kElectraAcSwingOff);
}
bool electraAcGetSwingV(ElectraProtocol *Electra_) { return !Electra_->SwingV; }

void electraAcSetSwingH(ElectraProtocol *Electra_, const bool on) {
  Electra_->SwingH = (on ? kElectraAcSwingOn : kElectraAcSwingOff);
}
bool electraAcGetSwingH(ElectraProtocol *Electra_) { return !Electra_->SwingH; }

void electraAcSetLightToggle(ElectraProtocol *Electra_, const bool on) {
  Electra_->LightToggle = (on ? kElectraAcLightToggleOn
                              : kElectraAcLightToggleOff);
}

bool electraAcGetLightToggle(ElectraProtocol *Electra_) {
  return (Electra_->LightToggle & kElectraAcLightToggleMask) ==
         kElectraAcLightToggleMask;
}

void electraAcSetClean(ElectraProtocol *Electra_, const bool on) { Electra_->Clean = on; }
bool electraAcGetClean(ElectraProtocol *Electra_) { return Electra_->Clean; }

void electraAcSetTurbo(ElectraProtocol *Electra_, const bool on) { Electra_->Turbo = on; }
bool electraAcGetTurbo(ElectraProtocol *Electra_) { return Electra_->Turbo; }

bool electraAcGetIFeel(ElectraProtocol *Electra_) { return Electra_->IFeel; }

void electraAcSetIFeel(ElectraProtocol *Electra_, const bool on) {
  Electra_->IFeel = on;
  if (Electra_->IFeel) {
    electraAcSetSensorTemp(Electra_, electraAcGetSensorTemp(Electra_));
  }
  else {
    Electra_->SensorTemp = kElectraAcSensorMinTemp;
  }
}

bool electraAcGetSensorUpdate(ElectraProtocol *Electra_) { return Electra_->SensorUpdate; }
void electraAcSetSensorUpdate(ElectraProtocol *Electra_, const bool on) { Electra_->SensorUpdate = on; }

void electraAcSetSensorTemp(ElectraProtocol *Electra_, const uint8_t temp) {
  Electra_->SensorTemp = MIN((uint8_t)kElectraAcSensorMaxTemp, temp) +
                         kElectraAcSensorTempDelta;
}

uint8_t electraAcGetSensorTemp(ElectraProtocol *Electra_) {
  return MAX((uint8_t)kElectraAcSensorTempDelta, Electra_->SensorTemp) -
         kElectraAcSensorTempDelta;
}

state_t electraAcToCommon(ElectraProtocol *Electra_) {
  state_t result = {};
  result.protocol = ELECTRA_AC;
  result.power = Electra_->Power;
  result.mode = electraAcToCommonMode(Electra_->Mode);
  result.celsius = true;
  result.degrees = electraAcGetTemp(Electra_);
  result.fanspeed = electraAcToCommonFanSpeed(Electra_->Fan);
  result.swingv = electraAcGetSwingV(Electra_) ? kAutoSwingV : kOffSwingV;
  result.swingh = electraAcGetSwingH(Electra_) ? kAutoSwingH : kOffSwingH;
  result.light = electraAcGetLightToggle(Electra_);
  result.turbo = Electra_->Turbo;
  result.clean = Electra_->Clean;
  result.model = -1;
  result.quiet = false;
  result.econo = false;
  result.filter = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void electraAcToString(ElectraProtocol *Electra_, char *buf, size_t cap) {
  if (!Electra_->SensorUpdate) {
    addBoolToString(buf, cap, Electra_->Power, kPowerStr, false);
    addModeToString(buf, cap, Electra_->Mode, kElectraAcAuto, kElectraAcCool,
                    kElectraAcHeat, kElectraAcDry, kElectraAcFan);
    addTempToString(buf, cap, electraAcGetTemp(Electra_), true, true);
    addFanToString(buf, cap, Electra_->Fan, kElectraAcFanHigh, kElectraAcFanLow,
                   kElectraAcFanAuto, kElectraAcFanAuto, kElectraAcFanMed,
                   kElectraAcFanHigh);
    addBoolToString(buf, cap, electraAcGetSwingV(Electra_), kSwingVStr, true);
    addBoolToString(buf, cap, electraAcGetSwingH(Electra_), kSwingHStr, true);
    addBoolToString(buf, cap, electraAcGetLightToggle(Electra_), kLightStr, true);
    addBoolToString(buf, cap, Electra_->Clean, kCleanStr, true);
    addBoolToString(buf, cap, Electra_->Turbo, kTurboStr, true);
    addBoolToString(buf, cap, Electra_->IFeel, kIFeelStr, true);
  }
  if (Electra_->IFeel || Electra_->SensorUpdate) {
    addIntToString(buf, cap, electraAcGetSensorTemp(Electra_), kSensorTempStr,
                   !Electra_->SensorUpdate);
  }
}
