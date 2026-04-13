// Copyright 2019 Fabien Valthier
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Teco.h"
#include "irtext.h"

#define kTecoHdrMark    9000
#define kTecoHdrSpace   4440
#define kTecoBitMark     620
#define kTecoOneSpace   1650
#define kTecoZeroSpace   580
#define kTecoGap        kDefaultMessageGap

void sendTeco(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
              const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kTecoHdrMark, kTecoHdrSpace,
                kTecoBitMark, kTecoOneSpace,
                kTecoBitMark, kTecoZeroSpace,
                kTecoBitMark, kTecoGap, 0,
                data, nbits, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTeco(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kTecoBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      kTecoHdrMark, kTecoHdrSpace,
                      kTecoBitMark, kTecoOneSpace,
                      kTecoBitMark, kTecoZeroSpace,
                      kTecoBitMark, kTecoGap, true,
                      kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  results->decode_type = TECO;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}

void tecoAcStateReset(TecoProtocol *Teco_) {
  Teco_->raw = kTecoReset;
}

void tecoAcBegin(void) {  }

void tecoAcSend(ir_send_ctx_t *sctx, TecoProtocol *Teco_, const uint16_t repeat) {
  sendTeco(sctx, Teco_->raw, kTecoBits, repeat);
}

uint64_t tecoAcGetRaw(TecoProtocol *Teco_) { return Teco_->raw; }
void tecoAcSetRaw(TecoProtocol *Teco_, const uint64_t new_code) {
  Teco_->raw = new_code;
}

void tecoAcOn(TecoProtocol *Teco_)  { tecoAcSetPower(Teco_, true); }
void tecoAcOff(TecoProtocol *Teco_) { tecoAcSetPower(Teco_, false); }

void tecoAcSetPower(TecoProtocol *Teco_, const bool on) { Teco_->Power = on; }
bool tecoAcGetPower(TecoProtocol *Teco_) { return Teco_->Power; }

void tecoAcSetTemp(TecoProtocol *Teco_, const uint8_t temp) {
  uint8_t newtemp = temp;
  newtemp = MIN(newtemp, (uint8_t)kTecoMaxTemp);
  newtemp = MAX(newtemp, (uint8_t)kTecoMinTemp);
  Teco_->Temp = newtemp - kTecoMinTemp;
}

uint8_t tecoAcGetTemp(TecoProtocol *Teco_) {
  return Teco_->Temp + kTecoMinTemp;
}

void tecoAcSetFan(TecoProtocol *Teco_, const uint8_t speed) {
  uint8_t newspeed = speed;
  switch (speed) {
    case kTecoFanAuto:
    case kTecoFanHigh:
    case kTecoFanMed:
    case kTecoFanLow: break;
    default: newspeed = kTecoFanAuto;
  }
  Teco_->Fan = newspeed;
}

uint8_t tecoAcGetFan(TecoProtocol *Teco_) { return Teco_->Fan; }

void tecoAcSetMode(TecoProtocol *Teco_, const uint8_t mode) {
  uint8_t newmode = mode;
  switch (mode) {
    case kTecoAuto:
    case kTecoCool:
    case kTecoDry:
    case kTecoFan:
    case kTecoHeat: break;
    default: newmode = kTecoAuto;
  }
  Teco_->Mode = newmode;
}

uint8_t tecoAcGetMode(TecoProtocol *Teco_) { return Teco_->Mode; }

void tecoAcSetSwing(TecoProtocol *Teco_, const bool on) { Teco_->Swing = on; }
bool tecoAcGetSwing(TecoProtocol *Teco_) { return Teco_->Swing; }

void tecoAcSetSleep(TecoProtocol *Teco_, const bool on) { Teco_->Sleep = on; }
bool tecoAcGetSleep(TecoProtocol *Teco_) { return Teco_->Sleep; }

void tecoAcSetLight(TecoProtocol *Teco_, const bool on) { Teco_->Light = on; }
bool tecoAcGetLight(TecoProtocol *Teco_) { return Teco_->Light; }

void tecoAcSetHumid(TecoProtocol *Teco_, const bool on) { Teco_->Humid = on; }
bool tecoAcGetHumid(TecoProtocol *Teco_) { return Teco_->Humid; }

void tecoAcSetSave(TecoProtocol *Teco_, const bool on) { Teco_->Save = on; }
bool tecoAcGetSave(TecoProtocol *Teco_) { return Teco_->Save; }

bool tecoAcGetTimerEnabled(TecoProtocol *Teco_) {
  return Teco_->TimerOn;
}

uint16_t tecoAcGetTimer(TecoProtocol *Teco_) {
  uint16_t mins = 0;
  if (tecoAcGetTimerEnabled(Teco_)) {
    mins = (Teco_->TensHours * 10 + Teco_->UnitHours) * 60;
    if (Teco_->HalfHour) {
        mins += 30;
    }
  }
  return mins;
}

void tecoAcSetTimer(TecoProtocol *Teco_, const uint16_t nr_mins) {
  uint16_t mins = MIN(nr_mins, (uint16_t)(24 * 60));
  uint8_t hours = mins / 60;
  Teco_->TimerOn = mins > 0;
  Teco_->HalfHour = (mins % 60) >= 30;
  Teco_->UnitHours = hours % 10;
  Teco_->TensHours = hours / 10;
}

uint8_t tecoAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kTecoCool;
    case kHeatOpMode: return kTecoHeat;
    case kDryOpMode:  return kTecoDry;
    case kFanOpMode:  return kTecoFan;
    default:          return kTecoAuto;
  }
}

uint8_t tecoAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kTecoFanLow;
    case kMediumFanSpeed: return kTecoFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kTecoFanHigh;
    default:              return kTecoFanAuto;
  }
}

opmode_t tecoAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTecoCool: return kCoolOpMode;
    case kTecoHeat: return kHeatOpMode;
    case kTecoDry:  return kDryOpMode;
    case kTecoFan:  return kFanOpMode;
    default:        return kAutoOpMode;
  }
}

fanspeed_t tecoAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kTecoFanHigh: return kMaxFanSpeed;
    case kTecoFanMed:  return kMediumFanSpeed;
    case kTecoFanLow:  return kMinFanSpeed;
    default:           return kAutoFanSpeed;
  }
}

state_t tecoAcToCommon(TecoProtocol *Teco_) {
  state_t result = state_t_init;
  result.protocol = TECO;
  result.model = -1;
  result.power = Teco_->Power;
  result.mode = tecoAcToCommonMode(Teco_->Mode);
  result.celsius = true;
  result.degrees = tecoAcGetTemp(Teco_);
  result.fanspeed = tecoAcToCommonFanSpeed(Teco_->Fan);
  result.swingv = Teco_->Swing ? kAutoSwingV : kOffSwingV;
  result.sleep = Teco_->Sleep ? 0 : -1;
  result.light = Teco_->Light;

  result.swingh = kOffSwingH;
  result.turbo = false;
  result.filter = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void tecoAcToString(TecoProtocol *Teco_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Teco_->Power, kPowerStr, false);
  addModeToString(buf, cap, Teco_->Mode, kTecoAuto, kTecoCool, kTecoHeat,
                  kTecoDry, kTecoFan);
  addTempToString(buf, cap, tecoAcGetTemp(Teco_), true, true);
  addFanToString(buf, cap, Teco_->Fan, kTecoFanHigh, kTecoFanLow,
                 kTecoFanAuto, kTecoFanAuto, kTecoFanMed, kTecoFanHigh);
  addBoolToString(buf, cap, Teco_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, Teco_->Swing, kSwingStr, true);
  addBoolToString(buf, cap, Teco_->Light, kLightStr, true);
  addBoolToString(buf, cap, Teco_->Humid, kHumidStr, true);
  addBoolToString(buf, cap, Teco_->Save, kSaveStr, true);
  if (tecoAcGetTimerEnabled(Teco_)) {
    char tmp[64];
    tmp[0] = '\0';
    minsToString(tmp, sizeof(tmp), tecoAcGetTimer(Teco_));
    addLabeledString(buf, cap, tmp, kTimerStr, true);
  } else {
    addBoolToString(buf, cap, false, kTimerStr, true);
  }
}
