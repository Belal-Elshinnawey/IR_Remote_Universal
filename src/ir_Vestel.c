// Copyright 2018 Erdem U. Altinyurt
// Copyright 2019 David Conran

#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "ir_Vestel.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kVestelAcHdrMark    3110
#define kVestelAcHdrSpace   9066
#define kVestelAcBitMark    520
#define kVestelAcOneSpace   1535
#define kVestelAcZeroSpace  480
#define kVestelAcTolerance  30

void sendVestelAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat) {
  if (nbits % 8 != 0) {
      return;
  }

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kVestelAcHdrMark, kVestelAcHdrSpace,
                kVestelAcBitMark, kVestelAcOneSpace,
                kVestelAcBitMark, kVestelAcZeroSpace,
                kVestelAcBitMark, 100000, 0,
                data, nbits, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeVestelAc(decode_results* results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (nbits % 8 != 0) {
      return false;
  }
  if (strict && nbits != kVestelAcBits) {
      return false;
  }
  if (nbits > 64) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kVestelAcHdrMark, kVestelAcHdrSpace,
                    kVestelAcBitMark, kVestelAcOneSpace,
                    kVestelAcBitMark, kVestelAcZeroSpace,
                    kVestelAcBitMark, 0, false,
                    kVestelAcTolerance, kMarkExcess, false)) {
      return false;
  }

  results->decode_type = VESTEL_AC;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}

void vestelAcStateReset(VestelProtocol *Vestel_) {
  Vestel_->raw = kVestelAcStateDefault;
  Vestel_->time_raw = kVestelAcTimeStateDefault;
}

void vestelAcBegin(void) {  }

uint8_t vestelAcCalcChecksum(const uint64_t state) {

  return 0xFF - countBits64(GETBITS64(state, 20, 44), 44, true, 2);
}

bool vestelAcValidChecksum(const uint64_t state) {
  VestelProtocol vp;
  vp.raw = state;
  return vp.CmdSum == vestelAcCalcChecksum(state);
}

void vestelAcChecksum(VestelProtocol *Vestel_) {
  Vestel_->CmdSum = vestelAcCalcChecksum(Vestel_->raw);
  Vestel_->TimeSum = vestelAcCalcChecksum(Vestel_->time_raw);
}

uint64_t vestelAcGetRaw(VestelProtocol *Vestel_) {
  vestelAcChecksum(Vestel_);
  if (!Vestel_->UseCmd) {
      return Vestel_->time_raw;
  }
  return Vestel_->raw;
}

bool vestelAcIsTimeCommand(VestelProtocol *Vestel_) {
  return !Vestel_->UseCmd;
}

void vestelAcSetRaw(VestelProtocol *Vestel_, const uint64_t newState) {
  Vestel_->raw = newState;
  Vestel_->time_raw = newState;
  if (vestelAcIsTimeCommand(Vestel_)) {
    Vestel_->raw = kVestelAcStateDefault;
    Vestel_->UseCmd = false;
  } else {
    Vestel_->time_raw = kVestelAcTimeStateDefault;
  }
}

void vestelAcSetRawBytes(VestelProtocol *Vestel_, const uint8_t* newState) {
  uint64_t upState = 0;
  for (int i = 0; i < 7; i++) {
    upState |= ((uint64_t)newState[i]) << (i * 8);
  }
  vestelAcSetRaw(Vestel_, upState);
}

void vestelAcSend(ir_send_ctx_t *sctx, VestelProtocol *Vestel_, const uint16_t repeat) {
  sendVestelAc(sctx, vestelAcGetRaw(Vestel_), kVestelAcBits, repeat);
}

void vestelAcOn(VestelProtocol *Vestel_)  { vestelAcSetPower(Vestel_, true); }
void vestelAcOff(VestelProtocol *Vestel_) { vestelAcSetPower(Vestel_, false); }

void vestelAcSetPower(VestelProtocol *Vestel_, const bool on) {
  Vestel_->Power = (on ? 0x3 : 0x0);
  Vestel_->UseCmd = true;
}

bool vestelAcGetPower(VestelProtocol *Vestel_) {
  return Vestel_->Power;
}

void vestelAcSetTemp(VestelProtocol *Vestel_, const uint8_t temp) {
  uint8_t new_temp = MAX((uint8_t)kVestelAcMinTempC, temp);
  new_temp = MIN((uint8_t)kVestelAcMaxTemp, new_temp);
  Vestel_->Temp = new_temp - kVestelAcMinTempH;
  Vestel_->UseCmd = true;
}

uint8_t vestelAcGetTemp(VestelProtocol *Vestel_) {
  return Vestel_->Temp + kVestelAcMinTempH;
}

void vestelAcSetFan(VestelProtocol *Vestel_, const uint8_t fan) {
  switch (fan) {
    case kVestelAcFanLow:
    case kVestelAcFanMed:
    case kVestelAcFanHigh:
    case kVestelAcFanAutoCool:
    case kVestelAcFanAutoHot:
    case kVestelAcFanAuto:
      Vestel_->Fan = fan;
      break;
    default:
      Vestel_->Fan = kVestelAcFanAuto;
  }
  Vestel_->UseCmd = true;
}

uint8_t vestelAcGetFan(VestelProtocol *Vestel_) { return Vestel_->Fan; }

uint8_t vestelAcGetMode(VestelProtocol *Vestel_) { return Vestel_->Mode; }

void vestelAcSetMode(VestelProtocol *Vestel_, const uint8_t mode) {
  switch (mode) {
    case kVestelAcAuto:
    case kVestelAcCool:
    case kVestelAcHeat:
    case kVestelAcDry:
    case kVestelAcFan:
      Vestel_->Mode = mode;
      break;
    default:
      Vestel_->Mode = kVestelAcAuto;
  }
  Vestel_->UseCmd = true;
}

void vestelAcSetAuto(VestelProtocol *Vestel_, const int8_t autoLevel) {
  if (autoLevel < -2 || autoLevel > 2) {
      return;
  }
  Vestel_->Mode = kVestelAcAuto;
  Vestel_->Fan = (autoLevel < 0 ? kVestelAcFanAutoCool : kVestelAcFanAutoHot);
  if (autoLevel == 2) {
      vestelAcSetTemp(Vestel_, 30);
  }
  else if (autoLevel == 1) {
      vestelAcSetTemp(Vestel_, 31);
  }
  else if (autoLevel == 0) {
      vestelAcSetTemp(Vestel_, 25);
  }
  else if (autoLevel == -1) {
      vestelAcSetTemp(Vestel_, 16);
  }
  else if (autoLevel == -2) {
      vestelAcSetTemp(Vestel_, 17);
  }
}

void vestelAcSetTimerActive(VestelProtocol *Vestel_, const bool on) {
  Vestel_->Timer = on;
  Vestel_->UseCmd = false;
}

bool vestelAcIsTimerActive(VestelProtocol *Vestel_) {
  return Vestel_->Timer;
}

void vestelAcSetTimer(VestelProtocol *Vestel_, const uint16_t minutes) {
  Vestel_->OnHours = 0;
  Vestel_->OnTenMins = 0;
  Vestel_->OffHours = minutes / 60;
  Vestel_->OffTenMins = (minutes % 60) / 10;
  vestelAcSetOffTimerActive(Vestel_, false);
  vestelAcSetOnTimerActive(Vestel_, minutes != 0);
  vestelAcSetTimerActive(Vestel_, minutes != 0);
}

uint16_t vestelAcGetTimer(VestelProtocol *Vestel_) {
  return vestelAcGetOffTimer(Vestel_);
}

void vestelAcSetTime(VestelProtocol *Vestel_, const uint16_t minutes) {
  Vestel_->Hours = minutes / 60;
  Vestel_->Minutes = minutes % 60;
  Vestel_->UseCmd = false;
}

uint16_t vestelAcGetTime(VestelProtocol *Vestel_) {
  return Vestel_->Hours * 60 + Vestel_->Minutes;
}

void vestelAcSetOnTimerActive(VestelProtocol *Vestel_, const bool on) {
  Vestel_->OnTimer = on;
  Vestel_->UseCmd = false;
}

bool vestelAcIsOnTimerActive(VestelProtocol *Vestel_) {
  return Vestel_->OnTimer;
}

void vestelAcSetOnTimer(VestelProtocol *Vestel_, const uint16_t minutes) {
  vestelAcSetOnTimerActive(Vestel_, minutes);
  Vestel_->OnHours = minutes / 60;
  Vestel_->OnTenMins = (minutes % 60) / 10;
  vestelAcSetTimerActive(Vestel_, false);
}

uint16_t vestelAcGetOnTimer(VestelProtocol *Vestel_) {
  return Vestel_->OnHours * 60 + Vestel_->OnTenMins * 10;
}

void vestelAcSetOffTimerActive(VestelProtocol *Vestel_, const bool on) {
  Vestel_->OffTimer = on;
  Vestel_->UseCmd = false;
}

bool vestelAcIsOffTimerActive(VestelProtocol *Vestel_) {
  return Vestel_->OffTimer;
}

void vestelAcSetOffTimer(VestelProtocol *Vestel_, const uint16_t minutes) {
  vestelAcSetOffTimerActive(Vestel_, minutes);
  Vestel_->OffHours = minutes / 60;
  Vestel_->OffTenMins = (minutes % 60) / 10;
  vestelAcSetTimerActive(Vestel_, false);
}

uint16_t vestelAcGetOffTimer(VestelProtocol *Vestel_) {
  return Vestel_->OffHours * 60 + Vestel_->OffTenMins * 10;
}

void vestelAcSetSleep(VestelProtocol *Vestel_, const bool on) {
  Vestel_->TurboSleep = (on ? kVestelAcSleep : kVestelAcNormal);
  Vestel_->UseCmd = true;
}

bool vestelAcGetSleep(VestelProtocol *Vestel_) {
  return Vestel_->TurboSleep == kVestelAcSleep;
}

void vestelAcSetTurbo(VestelProtocol *Vestel_, const bool on) {
  Vestel_->TurboSleep = (on ? kVestelAcTurbo : kVestelAcNormal);
  Vestel_->UseCmd = true;
}

bool vestelAcGetTurbo(VestelProtocol *Vestel_) {
  return Vestel_->TurboSleep == kVestelAcTurbo;
}

void vestelAcSetIon(VestelProtocol *Vestel_, const bool on) {
  Vestel_->Ion = on;
  Vestel_->UseCmd = true;
}

bool vestelAcGetIon(VestelProtocol *Vestel_) {
  return Vestel_->Ion;
}

void vestelAcSetSwing(VestelProtocol *Vestel_, const bool on) {
  Vestel_->Swing = (on ? kVestelAcSwing : 0xF);
  Vestel_->UseCmd = true;
}

bool vestelAcGetSwing(VestelProtocol *Vestel_) {
  return Vestel_->Swing == kVestelAcSwing;
}

uint8_t vestelAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kVestelAcCool;
    case kHeatOpMode: return kVestelAcHeat;
    case kDryOpMode:  return kVestelAcDry;
    case kFanOpMode:  return kVestelAcFan;
    default:          return kVestelAcAuto;
  }
}

uint8_t vestelAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kVestelAcFanLow;
    case kMediumFanSpeed: return kVestelAcFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kVestelAcFanHigh;
    default:              return kVestelAcFanAuto;
  }
}

opmode_t vestelAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kVestelAcCool: return kCoolOpMode;
    case kVestelAcHeat: return kHeatOpMode;
    case kVestelAcDry:  return kDryOpMode;
    case kVestelAcFan:  return kFanOpMode;
    default:            return kAutoOpMode;
  }
}

fanspeed_t vestelAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kVestelAcFanHigh: return kMaxFanSpeed;
    case kVestelAcFanMed:  return kMediumFanSpeed;
    case kVestelAcFanLow:  return kMinFanSpeed;
    default:               return kAutoFanSpeed;
  }
}

state_t vestelAcToCommon(VestelProtocol *Vestel_) {
  state_t result = state_t_init;
  result.protocol = VESTEL_AC;
  result.model = -1;
  result.power = Vestel_->Power;
  result.mode = vestelAcToCommonMode(Vestel_->Mode);
  result.celsius = true;
  result.degrees = vestelAcGetTemp(Vestel_);
  result.fanspeed = vestelAcToCommonFanSpeed(Vestel_->Fan);
  result.swingv = (vestelAcGetSwing(Vestel_) ? kAutoSwingV : kOffSwingV);
  result.turbo = vestelAcGetTurbo(Vestel_);
  result.filter = Vestel_->Ion;
  result.sleep = (vestelAcGetSleep(Vestel_) ? 0 : -1);
  result.swingh = kOffSwingH;
  result.light = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void vestelAcToString(VestelProtocol *Vestel_, char *buf, size_t cap) {
  if (vestelAcIsTimeCommand(Vestel_)) {
    {
      char tmp[64];
      tmp[0] = '\0';
      minsToString(tmp, sizeof(tmp), vestelAcGetTime(Vestel_));
      addLabeledString(buf, cap, tmp, kClockStr, false);
    }
    {
      char tmp[64];
      tmp[0] = '\0';
      if (Vestel_->Timer) {
          minsToString(tmp, sizeof(tmp), vestelAcGetTimer(Vestel_));
      }
      else {
          snprintf(tmp, sizeof(tmp), "%s", kOffStr);
      }
      addLabeledString(buf, cap, tmp, kTimerStr, true);
    }
    {
      char tmp[64];
      tmp[0] = '\0';
      if (Vestel_->OnTimer && !Vestel_->Timer) {
        minsToString(tmp, sizeof(tmp), vestelAcGetOnTimer(Vestel_));
      }
      else {
          snprintf(tmp, sizeof(tmp), "%s", kOffStr);
      }
      addLabeledString(buf, cap, tmp, kOnTimerStr, true);
    }
    {
      char tmp[64];
      tmp[0] = '\0';
      if (Vestel_->OffTimer) {
          minsToString(tmp, sizeof(tmp), vestelAcGetOffTimer(Vestel_));
      }
      else {
          snprintf(tmp, sizeof(tmp), "%s", kOffStr);
      }
      addLabeledString(buf, cap, tmp, kOffTimerStr, true);
    }
    return;
  }

  addBoolToString(buf, cap, Vestel_->Power, kPowerStr, false);
  addModeToString(buf, cap, Vestel_->Mode, kVestelAcAuto, kVestelAcCool,
                  kVestelAcHeat, kVestelAcDry, kVestelAcFan);
  addTempToString(buf, cap, vestelAcGetTemp(Vestel_), true, true);
  addIntToString(buf, cap, Vestel_->Fan, kFanStr, true);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  switch (Vestel_->Fan) {
    case kVestelAcFanAuto:
      addLabeledString(buf, cap, kAutoStr, "", false); break;
    case kVestelAcFanLow:
      addLabeledString(buf, cap, kLowStr, "", false); break;
    case kVestelAcFanMed:
      addLabeledString(buf, cap, kMedStr, "", false); break;
    case kVestelAcFanHigh:
      addLabeledString(buf, cap, kHighStr, "", false); break;
    case kVestelAcFanAutoCool:
      addLabeledString(buf, cap, kAutoStr, "", false);
      addLabeledString(buf, cap, kCoolStr, " ", false);
      break;
    case kVestelAcFanAutoHot:
      addLabeledString(buf, cap, kAutoStr, "", false);
      addLabeledString(buf, cap, kHeatStr, " ", false);
      break;
    default:
      addLabeledString(buf, cap, kUnknownStr, "", false);
  }
  addLabeledString(buf, cap, ")", "", false);
  addBoolToString(buf, cap, vestelAcGetSleep(Vestel_), kSleepStr, true);
  addBoolToString(buf, cap, vestelAcGetTurbo(Vestel_), kTurboStr, true);
  addBoolToString(buf, cap, Vestel_->Ion, kIonStr, true);
  addBoolToString(buf, cap, vestelAcGetSwing(Vestel_), kSwingStr, true);
}
