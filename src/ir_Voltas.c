// Copyright 2020 crankyoldgit
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"

#define kVoltasBitMark    1026
#define kVoltasOneSpace   2553
#define kVoltasZeroSpace   554
#define kVoltasFreq         38

void sendVoltas(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, 0, 0,
               kVoltasBitMark, kVoltasOneSpace,
               kVoltasBitMark, kVoltasZeroSpace,
               kVoltasBitMark, kDefaultMessageGap,
               data, nbytes, kVoltasFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeVoltas(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (strict && nbits != kVoltasBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     0, 0,
                     kVoltasBitMark, kVoltasOneSpace,
                     kVoltasBitMark, kVoltasZeroSpace,
                     kVoltasBitMark, kDefaultMessageGap, true,
                     kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  if (strict) {
    const uint16_t length = nbits / 8;
    if (length) {
      uint8_t calc = (uint8_t)(~sumBytes8(results->state, length - 1, 0));
      if (results->state[length - 1] != calc) {
          return false;
      }
    }
  }

  results->decode_type = VOLTAS;
  results->bits = nbits;
  return true;
}

#include "ir_Voltas.h"
#include "irtext.h"
#include <string.h>
#include <stdio.h>

uint8_t voltasCalcChecksum(const uint8_t state[], const uint16_t length) {
  uint8_t result = 0;
  if (length) {
    result = sumBytes8(state, length - 1, 0);
  }
  return (uint8_t)~result;
}

bool voltasValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length) {
      return state[length - 1] == voltasCalcChecksum(state, length);
  }
  return true;
}

void voltasChecksum(VoltasProtocol *Voltas_) {
  Voltas_->Checksum = voltasCalcChecksum(Voltas_->raw, kVoltasStateLength);
}

void voltasStateReset(VoltasProtocol *Voltas_) {
  static const uint8_t kReset[kVoltasStateLength] = {
      0x33, 0x28, 0x00, 0x17, 0x3B, 0x3B, 0x3B, 0x11, 0x00, 0xCB};
  voltasSetRaw(Voltas_, kReset);
}

void voltasBegin(void) {  }

void voltasSend(ir_send_ctx_t *sctx, VoltasProtocol *Voltas_, const uint16_t repeat) {
  uint8_t tmp[kVoltasStateLength];

  voltasGetRaw(Voltas_, tmp);

  sendVoltas(sctx, tmp, kVoltasStateLength, repeat);
}

voltas_ac_remote_model_t voltasGetModel(VoltasProtocol *Voltas_,
                                        const bool raw) {
  if (raw) {
    switch (Voltas_->SwingHChange) {
      case kVoltasSwingHNoChange:
        return kVoltas122LZF;
      default:
        return kVoltasUnknown;
    }
  }
  return Voltas_->model;
}

void voltasSetModel(VoltasProtocol *Voltas_,
                    const voltas_ac_remote_model_t model) {
  switch (model) {
    case kVoltas122LZF:
      Voltas_->model = model;
      voltasSetSwingHChange(Voltas_, false);
      break;
    default:
      Voltas_->model = kVoltasUnknown;
  }
}

void voltasGetRaw(VoltasProtocol *Voltas_, uint8_t *output) {
  voltasChecksum(Voltas_);

  memcpy(output, Voltas_->raw, kVoltasStateLength);
}

void voltasSetRaw(VoltasProtocol *Voltas_, const uint8_t new_code[]) {
  memcpy(Voltas_->raw, new_code, kVoltasStateLength);
  voltasSetModel(Voltas_, voltasGetModel(Voltas_, true));
}

void voltasOn(VoltasProtocol *Voltas_)  { voltasSetPower(Voltas_, true); }
void voltasOff(VoltasProtocol *Voltas_) { voltasSetPower(Voltas_, false); }

void voltasSetPower(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->Power = on;
}
bool voltasGetPower(VoltasProtocol *Voltas_) { return Voltas_->Power; }

void voltasSetMode(VoltasProtocol *Voltas_, const uint8_t mode) {
  Voltas_->Mode = mode;
  switch (mode) {
    case kVoltasFan:
      voltasSetFan(Voltas_, voltasGetFan(Voltas_));
      break;
    case kVoltasDry:
      voltasSetFan(Voltas_, kVoltasFanLow);
      voltasSetTemp(Voltas_, kVoltasDryTemp);
      break;
    case kVoltasHeat:
    case kVoltasCool:
      break;
    default:
      voltasSetMode(Voltas_, kVoltasCool);
      return;
  }
  voltasSetEcono(Voltas_, voltasGetEcono(Voltas_));
  voltasSetTurbo(Voltas_, voltasGetTurbo(Voltas_));
  voltasSetSleep(Voltas_, voltasGetSleep(Voltas_));
}

uint8_t voltasGetMode(VoltasProtocol *Voltas_) { return Voltas_->Mode; }

uint8_t voltasConvertMode(const opmode_t mode) {
  switch (mode) {
    case kHeatOpMode: return kVoltasHeat;
    case kDryOpMode:  return kVoltasDry;
    case kFanOpMode:  return kVoltasFan;
    default:          return kVoltasCool;
  }
}

opmode_t voltasToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kVoltasHeat: return kHeatOpMode;
    case kVoltasDry:  return kDryOpMode;
    case kVoltasFan:  return kFanOpMode;
    default:          return kCoolOpMode;
  }
}

void voltasSetTemp(VoltasProtocol *Voltas_, const uint8_t temp) {
  uint8_t new_temp = MAX((uint8_t)kVoltasMinTemp, temp);
  new_temp = MIN((uint8_t)kVoltasMaxTemp, new_temp);
  Voltas_->Temp = new_temp - kVoltasMinTemp;
}

uint8_t voltasGetTemp(VoltasProtocol *Voltas_) {
  return Voltas_->Temp + kVoltasMinTemp;
}

void voltasSetFan(VoltasProtocol *Voltas_, const uint8_t fan) {
  switch (fan) {
    case kVoltasFanAuto:
      if (Voltas_->Mode == kVoltasFan) {
        voltasSetFan(Voltas_, kVoltasFanHigh);
        return;
      }
      __attribute__((fallthrough));
    case kVoltasFanLow:
    case kVoltasFanMed:
    case kVoltasFanHigh:
      Voltas_->FanSpeed = fan;
      break;
    default:
      voltasSetFan(Voltas_, kVoltasFanAuto);
  }
}

uint8_t voltasGetFan(VoltasProtocol *Voltas_) { return Voltas_->FanSpeed; }

uint8_t voltasConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kVoltasFanLow;
    case kMediumFanSpeed: return kVoltasFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kVoltasFanHigh;
    default:              return kVoltasFanAuto;
  }
}

fanspeed_t voltasToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kVoltasFanHigh: return kMaxFanSpeed;
    case kVoltasFanMed:  return kMediumFanSpeed;
    case kVoltasFanLow:  return kMinFanSpeed;
    default:             return kAutoFanSpeed;
  }
}

void voltasSetSwingV(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->SwingV = on ? 0x7 : 0x0;
}
bool voltasGetSwingV(VoltasProtocol *Voltas_) {
  return Voltas_->SwingV == 0x7;
}

void voltasSetSwingH(VoltasProtocol *Voltas_, const bool on) {
  switch (Voltas_->model) {
    case kVoltas122LZF:
      break;
    default:
      Voltas_->SwingH = on;
      voltasSetSwingHChange(Voltas_, true);
  }
}

bool voltasGetSwingH(VoltasProtocol *Voltas_) {
  switch (Voltas_->model) {
    case kVoltas122LZF:
      return false;
    default:
      return Voltas_->SwingH;
  }
}

void voltasSetSwingHChange(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->SwingHChange = on ? kVoltasSwingHChange : kVoltasSwingHNoChange;
  if (!on) {
      Voltas_->SwingH = 1;
  }
}

bool voltasGetSwingHChange(VoltasProtocol *Voltas_) {
  return Voltas_->SwingHChange == kVoltasSwingHChange;
}

void voltasSetWifi(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->Wifi = on;
}
bool voltasGetWifi(VoltasProtocol *Voltas_) { return Voltas_->Wifi; }

void voltasSetTurbo(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->Turbo = (on && Voltas_->Mode == kVoltasCool) ? 1 : 0;
}
bool voltasGetTurbo(VoltasProtocol *Voltas_) { return Voltas_->Turbo; }

void voltasSetEcono(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->Econo = (on && Voltas_->Mode == kVoltasCool) ? 1 : 0;
}
bool voltasGetEcono(VoltasProtocol *Voltas_) { return Voltas_->Econo; }

void voltasSetLight(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->Light = on;
}
bool voltasGetLight(VoltasProtocol *Voltas_) { return Voltas_->Light; }

void voltasSetSleep(VoltasProtocol *Voltas_, const bool on) {
  Voltas_->Sleep = (on && Voltas_->Mode == kVoltasCool) ? 1 : 0;
}
bool voltasGetSleep(VoltasProtocol *Voltas_) { return Voltas_->Sleep; }

uint16_t voltasGetOnTime(VoltasProtocol *Voltas_) {
  unsigned hrs = (unsigned)(12 * Voltas_->OnTimer12Hr + Voltas_->OnTimerHrs) - 1;
  if (hrs > 23U) {
      hrs = 23U;
  }
  return (uint16_t)(hrs * 60 + Voltas_->OnTimerMins);
}

void voltasSetOnTime(VoltasProtocol *Voltas_, const uint16_t nr_of_mins) {
  uint16_t mins = MIN(nr_of_mins, (uint16_t)(23 * 60 + 59));
  uint16_t hrs = (mins / 60) + 1;
  Voltas_->OnTimerMins = mins % 60;
  Voltas_->OnTimer12Hr = hrs / 12;
  Voltas_->OnTimerHrs = hrs % 12;
  Voltas_->OnTimerEnable = (mins > 0);
}

uint16_t voltasGetOffTime(VoltasProtocol *Voltas_) {
  unsigned hrs = (unsigned)(12 * Voltas_->OffTimer12Hr + Voltas_->OffTimerHrs) - 1;
  if (hrs > 23U) {
      hrs = 23U;
  }
  return (uint16_t)(hrs * 60 + Voltas_->OffTimerMins);
}

void voltasSetOffTime(VoltasProtocol *Voltas_, const uint16_t nr_of_mins) {
  uint16_t mins = MIN(nr_of_mins, (uint16_t)(23 * 60 + 59));
  uint16_t hrs = (mins / 60) + 1;
  Voltas_->OffTimerMins = mins % 60;
  Voltas_->OffTimer12Hr = hrs / 12;
  Voltas_->OffTimerHrs = hrs % 12;
  Voltas_->OffTimerEnable = (mins > 0);
}

state_t voltasToCommon(VoltasProtocol *Voltas_, const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
    result = *prev;
  } else {
    result.swingh = kOffSwingH;
  }
  result.model = voltasGetModel(Voltas_, false);
  result.protocol = VOLTAS;
  result.power = Voltas_->Power;
  result.mode = voltasToCommonMode(Voltas_->Mode);
  result.celsius = true;
  result.degrees = voltasGetTemp(Voltas_);
  result.fanspeed = voltasToCommonFanSpeed(Voltas_->FanSpeed);
  result.swingv = voltasGetSwingV(Voltas_) ? kAutoSwingV : kOffSwingV;
  if (voltasGetSwingHChange(Voltas_)) {
    result.swingh = Voltas_->SwingH ? kAutoSwingH : kOffSwingH;
  }
  result.turbo = Voltas_->Turbo;
  result.econo = Voltas_->Econo;
  result.light = Voltas_->Light;
  result.sleep = Voltas_->Sleep ? 0 : -1;
  result.quiet = false;
  result.filter = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void voltasToString(VoltasProtocol *Voltas_, char *buf, size_t cap) {
  addModelToString(buf, cap, VOLTAS, voltasGetModel(Voltas_, false), false);
  addBoolToString(buf, cap, Voltas_->Power, kPowerStr, true);
  addModeToString(buf, cap, Voltas_->Mode, 255, kVoltasCool, kVoltasHeat,
                  kVoltasDry, kVoltasFan);
  addTempToString(buf, cap, voltasGetTemp(Voltas_), true, true);
  addFanToString(buf, cap, Voltas_->FanSpeed, kVoltasFanHigh, kVoltasFanLow,
                 kVoltasFanAuto, kVoltasFanAuto, kVoltasFanMed, kVoltasFanHigh);
  addBoolToString(buf, cap, voltasGetSwingV(Voltas_), kSwingVStr, true);
  if (voltasGetSwingHChange(Voltas_)) {
    addBoolToString(buf, cap, Voltas_->SwingH, kSwingHStr, true);
  }
  else {
    addLabeledString(buf, cap, kNAStr, kSwingHStr, true);
  }
  addBoolToString(buf, cap, Voltas_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, Voltas_->Econo, kEconoStr, true);
  addBoolToString(buf, cap, Voltas_->Wifi, kWifiStr, true);
  addBoolToString(buf, cap, Voltas_->Light, kLightStr, true);
  addBoolToString(buf, cap, Voltas_->Sleep, kSleepStr, true);
  {
    char tmp[64];
    tmp[0] = '\0';
    if (Voltas_->OnTimerEnable) {
      minsToString(tmp, sizeof(tmp), voltasGetOnTime(Voltas_));
    } else {
      snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOnTimerStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (Voltas_->OffTimerEnable) {
      minsToString(tmp, sizeof(tmp), voltasGetOffTime(Voltas_));
    } else {
      snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOffTimerStr, true);
  }
}
