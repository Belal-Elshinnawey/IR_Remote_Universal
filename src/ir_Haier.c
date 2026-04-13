// Copyright 2018 crankyoldgit
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "ir_Haier.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kHaierAcHdr            3000
#define kHaierAcHdrGap         4300
#define kHaierAcBitMark         520
#define kHaierAcOneSpace       1650
#define kHaierAcZeroSpace       650
#define kHaierAcMinGap       150000
#define kHaierAcFreq             38

void sendHaierAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat) {
  if (nbytes < kHaierACStateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  add_ir_single_mark(sctx, kHaierAcHdr, kHaierAcHdr);
  sendGeneric8(sctx, kHaierAcHdr, kHaierAcHdrGap,
               kHaierAcBitMark, kHaierAcOneSpace,
               kHaierAcBitMark, kHaierAcZeroSpace,
               kHaierAcBitMark, kHaierAcMinGap,
               data, nbytes, kHaierAcFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendHaierACYRW02(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  if (nbytes >= kHaierACYRW02StateLength) {
      sendHaierAC(sctx, data, nbytes, repeat);
  }
}

void sendHaierAC176(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  if (nbytes >= kHaierAC176StateLength) {
      sendHaierAC(sctx, data, nbytes, repeat);
  }
}

void sendHaierAC160(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  if (nbytes >= kHaierAC160StateLength) {
      sendHaierAC(sctx, data, nbytes, repeat);
  }
}

bool haierAcValidChecksum(const uint8_t state[], const uint16_t length);

bool haier176ValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return false;
  }
  if (length < kHaierAC160StateLength) {
    return state[length - 1] == sumBytes8(state, length - 1, 0);
  }
  return (state[kHaierACYRW02StateLength - 1] ==
              sumBytes8(state, kHaierACYRW02StateLength - 1, 0)) &&
         (state[length - 1] ==
              sumBytes8(state + kHaierACYRW02StateLength,
                        length - kHaierACYRW02StateLength - 1, 0));
}

bool decodeHaierAC(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (strict && nbits != kHaierACBits) {
      return false;
  }
  if (results->rawlen <= (2 * nbits + kHeader) + kFooter - 1 + offset) {
    return false;
  }

  if (!matchMark(results->rawbuf[offset++], kHaierAcHdr,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kHaierAcHdr,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kHaierAcHdr, kHaierAcHdrGap,
                     kHaierAcBitMark, kHaierAcOneSpace,
                     kHaierAcBitMark, kHaierAcZeroSpace,
                     kHaierAcBitMark, kHaierAcMinGap, true,
                     kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  if (strict) {
    if (results->state[0] != kHaierAcPrefix) {
        return false;
    }
    if (!haierAcValidChecksum(results->state, nbits / 8)) {
        return false;
    }
  }

  results->decode_type = HAIER_AC;
  results->bits = nbits;
  return true;
}

bool decodeHaierACYRW02(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict) {
  if (strict && nbits != kHaierACYRW02Bits) {
      return false;
  }
  if (!decodeHaierAC(results, offset, nbits, false)) {
      return false;
  }
  if (strict) {
    if (results->state[0] != kHaierAcYrw02ModelA) {
        return false;
    }
    if (!haier176ValidChecksum(results->state, nbits / 8)) {
        return false;
    }
  }
  results->decode_type = HAIER_AC_YRW02;
  return true;
}

bool decodeHaierAC176(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (strict && nbits != kHaierAC176Bits) {
      return false;
  }
  if (!decodeHaierAC(results, offset, nbits, false)) {
      return false;
  }
  if (strict) {
    if ((results->state[0] != kHaierAcYrw02ModelA) &&
        (results->state[0] != kHaierAcYrw02ModelB)) {
        return false;
    }
    if (!haier176ValidChecksum(results->state, nbits / 8)) {
        return false;
    }
  }
  results->decode_type = HAIER_AC176;
  return true;
}

bool decodeHaierAC160(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (strict && nbits != kHaierAC160Bits) {
      return false;
  }
  if (!decodeHaierAC(results, offset, nbits, false)) {
      return false;
  }
  if (strict) {
    if (!haier176ValidChecksum(results->state, nbits / 8)) {
        return false;
    }
  }
  results->decode_type = HAIER_AC160;
  return true;
}

void haierAcChecksum(HaierProtocol *Haier_) {
  Haier_->Sum = sumBytes8(Haier_->remote_state, kHaierACStateLength - 1, 0);
}

bool haierAcValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return false;
  }
  return (state[length - 1] == sumBytes8(state, length - 1, 0));
}

void haierAcStateReset(HaierProtocol *Haier_) {
  memset(Haier_->remote_state, 0, sizeof Haier_->remote_state);
  Haier_->Prefix = kHaierAcPrefix;
  Haier_->unknown = 1;
  Haier_->OffHours = 12;
  Haier_->Temp = kHaierAcDefTemp - kHaierAcMinTemp;
  Haier_->Fan = 3;
  Haier_->Command = kHaierAcCmdOn;
}

void haierAcBegin(void) {  }

void haierAcSend(ir_send_ctx_t *sctx, HaierProtocol *Haier_, const uint16_t repeat) {
  uint8_t tmp[kHaierACStateLength];

  haierAcGetRaw(Haier_, tmp);

  sendHaierAC(sctx, tmp, kHaierACStateLength, repeat);
}

void haierAcGetRaw(HaierProtocol *Haier_, uint8_t *output) {
  haierAcChecksum(Haier_);

  memcpy(output, Haier_->remote_state, kHaierACStateLength);
}

void haierAcSetRaw(HaierProtocol *Haier_, const uint8_t new_code[]) {
  memcpy(Haier_->remote_state, new_code, kHaierACStateLength);
}

void haierAcSetCommand(HaierProtocol *Haier_, const uint8_t command) {
  switch (command) {
    case kHaierAcCmdOff:
    case kHaierAcCmdOn:
    case kHaierAcCmdMode:
    case kHaierAcCmdFan:
    case kHaierAcCmdTempUp:
    case kHaierAcCmdTempDown:
    case kHaierAcCmdSleep:
    case kHaierAcCmdTimerSet:
    case kHaierAcCmdTimerCancel:
    case kHaierAcCmdHealth:
    case kHaierAcCmdSwing:
      Haier_->Command = command;
  }
}

uint8_t haierAcGetCommand(HaierProtocol *Haier_) { return Haier_->Command; }

void haierAcSetFan(HaierProtocol *Haier_, const uint8_t speed) {
  uint8_t new_speed = kHaierAcFanAuto;
  switch (speed) {
    case kHaierAcFanLow:  new_speed = 3; break;
    case kHaierAcFanMed:  new_speed = 2; break;
    case kHaierAcFanHigh: new_speed = 1; break;
    default:              new_speed = kHaierAcFanAuto;
  }
  if (speed != haierAcGetFan(Haier_)) {
      Haier_->Command = kHaierAcCmdFan;
  }
  Haier_->Fan = new_speed;
}

uint8_t haierAcGetFan(HaierProtocol *Haier_) {
  switch (Haier_->Fan) {
    case 1:  return kHaierAcFanHigh;
    case 2:  return kHaierAcFanMed;
    case 3:  return kHaierAcFanLow;
    default: return kHaierAcFanAuto;
  }
}

void haierAcSetMode(HaierProtocol *Haier_, const uint8_t mode) {
  uint8_t new_mode = mode;
  Haier_->Command = kHaierAcCmdMode;
  if (mode > kHaierAcFan) {
      new_mode = kHaierAcAuto;
  }
  Haier_->Mode = new_mode;
}

uint8_t haierAcGetMode(HaierProtocol *Haier_) { return Haier_->Mode; }

void haierAcSetTemp(HaierProtocol *Haier_, const uint8_t degrees) {
  uint8_t temp = degrees;
  if (temp < kHaierAcMinTemp) {
      temp = kHaierAcMinTemp;
  }
  else if (temp > kHaierAcMaxTemp) {
      temp = kHaierAcMaxTemp;
  }

  uint8_t old_temp = haierAcGetTemp(Haier_);
  if (old_temp == temp) {
      return;
  }
  if (old_temp > temp) {
      Haier_->Command = kHaierAcCmdTempDown;
  }
  else {
      Haier_->Command = kHaierAcCmdTempUp;
  }
  Haier_->Temp = temp - kHaierAcMinTemp;
}

uint8_t haierAcGetTemp(HaierProtocol *Haier_) { return Haier_->Temp + kHaierAcMinTemp; }

void haierAcSetHealth(HaierProtocol *Haier_, const bool on) {
  Haier_->Command = kHaierAcCmdHealth;
  Haier_->Health = on;
}

bool haierAcGetHealth(HaierProtocol *Haier_) { return Haier_->Health; }

void haierAcSetSleep(HaierProtocol *Haier_, const bool on) {
  Haier_->Command = kHaierAcCmdSleep;
  Haier_->Sleep = on;
}

bool haierAcGetSleep(HaierProtocol *Haier_) { return Haier_->Sleep; }

int16_t haierAcGetOnTimer(HaierProtocol *Haier_) {
  if (Haier_->OnTimer) {
    return Haier_->OnHours * 60 + Haier_->OnMins;
  }
  return -1;
}

int16_t haierAcGetOffTimer(HaierProtocol *Haier_) {
  if (Haier_->OffTimer) {
    return Haier_->OffHours * 60 + Haier_->OffMins;
  }
  return -1;
}

uint16_t haierAcGetCurrTime(HaierProtocol *Haier_) {
  return Haier_->CurrHours * 60 + Haier_->CurrMins;
}

void haierAcSetOnTimer(HaierProtocol *Haier_, const uint16_t nr_mins) {
  Haier_->Command = kHaierAcCmdTimerSet;
  Haier_->OnTimer = 1;
  uint16_t mins = nr_mins;
  if (mins > kHaierAcMaxTime) {
      mins = kHaierAcMaxTime;
  }
  Haier_->OnHours = mins / 60;
  Haier_->OnMins = mins % 60;
}

void haierAcSetOffTimer(HaierProtocol *Haier_, const uint16_t nr_mins) {
  Haier_->Command = kHaierAcCmdTimerSet;
  Haier_->OffTimer = 1;
  uint16_t mins = nr_mins;
  if (mins > kHaierAcMaxTime) {
      mins = kHaierAcMaxTime;
  }
  Haier_->OffHours = mins / 60;
  Haier_->OffMins = mins % 60;
}

void haierAcCancelTimers(HaierProtocol *Haier_) {
  Haier_->Command = kHaierAcCmdTimerCancel;
  Haier_->OffTimer = 0;
  Haier_->OnTimer = 0;
}

void haierAcSetCurrTime(HaierProtocol *Haier_, const uint16_t nr_mins) {
  uint16_t mins = nr_mins;
  if (mins > kHaierAcMaxTime) {
      mins = kHaierAcMaxTime;
  }
  Haier_->CurrHours = mins / 60;
  Haier_->CurrMins = mins % 60;
}

uint8_t haierAcGetSwingV(HaierProtocol *Haier_) { return Haier_->SwingV; }

void haierAcSetSwingV(HaierProtocol *Haier_, const uint8_t state) {
  if (state == Haier_->SwingV) {
      return;
  }
  switch (state) {
    case kHaierAcSwingVOff:
    case kHaierAcSwingVUp:
    case kHaierAcSwingVDown:
    case kHaierAcSwingVChg:
      Haier_->Command = kHaierAcCmdSwing;
      Haier_->SwingV = state;
      break;
  }
}

uint8_t haierAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHaierAcCool;
    case kHeatOpMode: return kHaierAcHeat;
    case kDryOpMode:  return kHaierAcDry;
    case kFanOpMode:  return kHaierAcFan;
    default:          return kHaierAcAuto;
  }
}

uint8_t haierAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kHaierAcFanLow;
    case kMediumFanSpeed: return kHaierAcFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kHaierAcFanHigh;
    default:              return kHaierAcFanAuto;
  }
}

uint8_t haierAcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV:
    case kHighSwingV:
    case kMiddleSwingV: return kHaierAcSwingVUp;
    case kLowSwingV:
    case kLowestSwingV: return kHaierAcSwingVDown;
    case kOffSwingV:    return kHaierAcSwingVOff;
    default:            return kHaierAcSwingVChg;
  }
}

opmode_t haierAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHaierAcCool: return kCoolOpMode;
    case kHaierAcHeat: return kHeatOpMode;
    case kHaierAcDry:  return kDryOpMode;
    case kHaierAcFan:  return kFanOpMode;
    default:           return kAutoOpMode;
  }
}

fanspeed_t haierAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHaierAcFanHigh: return kMaxFanSpeed;
    case kHaierAcFanMed:  return kMediumFanSpeed;
    case kHaierAcFanLow:  return kMinFanSpeed;
    default:              return kAutoFanSpeed;
  }
}

swingv_t haierAcToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kHaierAcSwingVUp:   return kHighestSwingV;
    case kHaierAcSwingVDown: return kLowestSwingV;
    case kHaierAcSwingVOff:  return kOffSwingV;
    default:                 return kAutoSwingV;
  }
}

state_t haierAcToCommon(HaierProtocol *Haier_) {
  state_t result;
  result.protocol = HAIER_AC;
  result.model = -1;
  result.power = true;
  if (Haier_->Command == kHaierAcCmdOff) {
      result.power = false;
  }
  result.mode = haierAcToCommonMode(Haier_->Mode);
  result.celsius = true;
  result.degrees = haierAcGetTemp(Haier_);
  result.fanspeed = haierAcToCommonFanSpeed(haierAcGetFan(Haier_));
  result.swingv = haierAcToCommonSwingV(Haier_->SwingV);
  result.filter = Haier_->Health;
  result.sleep = Haier_->Sleep ? 0 : -1;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.turbo = false;
  result.econo = false;
  result.light = false;
  result.clean = false;
  result.beep = true;
  result.clock = -1;
  return result;
}

void haierAppendStr(char *buf, size_t cap, const char *s) {
  strncat(buf, s, cap - strlen(buf) - 1);
}

void haierAcToString(HaierProtocol *Haier_, char *buf, size_t cap) {
  uint8_t cmd = Haier_->Command;
  addIntToString(buf, cap, cmd, kCommandStr, false);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (cmd) {
    case kHaierAcCmdOff:         haierAppendStr(buf, cap, kOffStr); break;
    case kHaierAcCmdOn:          haierAppendStr(buf, cap, kOnStr); break;
    case kHaierAcCmdMode:        haierAppendStr(buf, cap, kModeStr); break;
    case kHaierAcCmdFan:         haierAppendStr(buf, cap, kFanStr); break;
    case kHaierAcCmdTempUp:      haierAppendStr(buf, cap, kTempUpStr); break;
    case kHaierAcCmdTempDown:    haierAppendStr(buf, cap, kTempDownStr); break;
    case kHaierAcCmdSleep:       haierAppendStr(buf, cap, kSleepStr); break;
    case kHaierAcCmdTimerSet:
      haierAppendStr(buf, cap, kTimerStr);
      haierAppendStr(buf, cap, " ");
      haierAppendStr(buf, cap, kSetStr);
      break;
    case kHaierAcCmdTimerCancel:
      haierAppendStr(buf, cap, kTimerStr);
      haierAppendStr(buf, cap, " ");
      haierAppendStr(buf, cap, kCancelStr);
      break;
    case kHaierAcCmdHealth:      haierAppendStr(buf, cap, kHealthStr); break;
    case kHaierAcCmdSwing:       haierAppendStr(buf, cap, kSwingVStr); break;
    default:                     haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  addModeToString(buf, cap, Haier_->Mode, kHaierAcAuto, kHaierAcCool, kHaierAcHeat,
                  kHaierAcDry, kHaierAcFan);
  addTempToString(buf, cap, haierAcGetTemp(Haier_), true, true);
  addFanToString(buf, cap, haierAcGetFan(Haier_), kHaierAcFanHigh, kHaierAcFanLow,
                 kHaierAcFanAuto, kHaierAcFanAuto, kHaierAcFanMed,
                 kHaierAcFanHigh);
  addIntToString(buf, cap, Haier_->SwingV, kSwingVStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (Haier_->SwingV) {
    case kHaierAcSwingVOff:  haierAppendStr(buf, cap, kOffStr); break;
    case kHaierAcSwingVUp:   haierAppendStr(buf, cap, kUpStr); break;
    case kHaierAcSwingVDown: haierAppendStr(buf, cap, kDownStr); break;
    case kHaierAcSwingVChg:  haierAppendStr(buf, cap, kChangeStr); break;
    default:                 haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  addBoolToString(buf, cap, Haier_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, Haier_->Health, kHealthStr, true);
  {
    char tmp[64];
    tmp[0] = '\0';
    minsToString(tmp, sizeof(tmp), haierAcGetCurrTime(Haier_));
    addLabeledString(buf, cap, tmp, kClockStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (haierAcGetOnTimer(Haier_) >= 0) {
        minsToString(tmp, sizeof(tmp), haierAcGetOnTimer(Haier_));
    }
    else {
        snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOnTimerStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (haierAcGetOffTimer(Haier_) >= 0) {
        minsToString(tmp, sizeof(tmp), haierAcGetOffTimer(Haier_));
    }
    else {
        snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOffTimerStr, true);
  }
}

void haierAc176Checksum(HaierAc176Protocol *Haier176_) {
  Haier176_->Sum = sumBytes8(Haier176_->raw, kHaierACYRW02StateLength - 1, 0);
  Haier176_->Sum2 = sumBytes8(Haier176_->raw + kHaierACYRW02StateLength,
                             kHaierAC176StateLength -
                                 kHaierACYRW02StateLength - 1,
                             0);
}

bool haierAc176ValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return false;
  }
  if (length < kHaierAC160StateLength) {
    return (state[length - 1] == sumBytes8(state, length - 1, 0));
  }
  return (state[kHaierACYRW02StateLength - 1] ==
          sumBytes8(state, kHaierACYRW02StateLength - 1, 0)) &&
         (state[length - 1] ==
          sumBytes8(state + kHaierACYRW02StateLength,
                    length - kHaierACYRW02StateLength - 1, 0));
}

void haierAc176StateReset(HaierAc176Protocol *Haier176_) {
  memset(Haier176_->raw, 0, sizeof Haier176_->raw);
  Haier176_->Model = kHaierAcYrw02ModelA;
  Haier176_->Prefix2 = kHaierAc176Prefix;
  Haier176_->Temp = kHaierAcYrw02DefTempC - kHaierAcYrw02MinTempC;
  Haier176_->Health = true;
  haierAc176SetFan(Haier176_, kHaierAcYrw02FanAuto);
  Haier176_->Power = true;
  Haier176_->Button = kHaierAcYrw02ButtonPower;
}

void haierAc176Begin(void) {  }

void haierAc176Send(ir_send_ctx_t *sctx, HaierAc176Protocol *Haier176_, const uint16_t repeat) {
  uint8_t tmp[kHaierAC176StateLength];

  haierAc176GetRaw(Haier176_, tmp);

  sendHaierAC176(sctx, tmp, kHaierAC176StateLength, repeat);
}

void haierAc176GetRaw(HaierAc176Protocol *Haier176_, uint8_t *output) {
  haierAc176Checksum(Haier176_);
  memcpy(output, Haier176_->raw, kHaierAC176StateLength);
}

void haierAc176SetRaw(HaierAc176Protocol *Haier176_, const uint8_t new_code[]) {
  memcpy(Haier176_->raw, new_code, kHaierAC176StateLength);
}

void haierAc176SetButton(HaierAc176Protocol *Haier176_, const uint8_t button) {
  switch (button) {
    case kHaierAcYrw02ButtonTempUp:
    case kHaierAcYrw02ButtonTempDown:
    case kHaierAcYrw02ButtonSwingV:
    case kHaierAcYrw02ButtonSwingH:
    case kHaierAcYrw02ButtonFan:
    case kHaierAcYrw02ButtonPower:
    case kHaierAcYrw02ButtonMode:
    case kHaierAcYrw02ButtonHealth:
    case kHaierAcYrw02ButtonTurbo:
    case kHaierAcYrw02ButtonSleep:
    case kHaierAcYrw02ButtonLock:
    case kHaierAcYrw02ButtonCFAB:
      Haier176_->Button = button;
  }
}

haier_ac176_remote_model_t haierAc176GetModel(HaierAc176Protocol *Haier176_) {
  switch (Haier176_->Model) {
    case kHaierAcYrw02ModelB: return V9014557_B;
    default:                  return V9014557_A;
  }
}

void haierAc176SetModel(HaierAc176Protocol *Haier176_, const haier_ac176_remote_model_t model) {
  Haier176_->Button = kHaierAcYrw02ButtonCFAB;
  switch (model) {
    case V9014557_B: Haier176_->Model = kHaierAcYrw02ModelB; break;
    default:         Haier176_->Model = kHaierAcYrw02ModelA;
  }
}

uint8_t haierAc176GetButton(HaierAc176Protocol *Haier176_) { return Haier176_->Button; }

void haierAc176SetMode(HaierAc176Protocol *Haier176_, const uint8_t mode) {
  switch (mode) {
    case kHaierAcYrw02Auto:
    case kHaierAcYrw02Dry:
    case kHaierAcYrw02Fan:
      Haier176_->Turbo = false;
      Haier176_->Quiet = false;
      __attribute__((fallthrough));
    case kHaierAcYrw02Cool:
    case kHaierAcYrw02Heat:
      Haier176_->Button = kHaierAcYrw02ButtonMode;
      Haier176_->Mode = mode;
      break;
    default:
      haierAc176SetMode(Haier176_, kHaierAcYrw02Auto);
  }
}

uint8_t haierAc176GetMode(HaierAc176Protocol *Haier176_) { return Haier176_->Mode; }

void haierAc176SetUseFahrenheit(HaierAc176Protocol *Haier176_, const bool on) { Haier176_->UseFahrenheit = on; }
bool haierAc176GetUseFahrenheit(HaierAc176Protocol *Haier176_) { return Haier176_->UseFahrenheit; }

void haierAc176SetTemp(HaierAc176Protocol *Haier176_, const uint8_t degree, const bool fahrenheit) {
  uint8_t old_temp = haierAc176GetTemp(Haier176_);
  if (old_temp == degree) {
      return;
  }

  if (Haier176_->UseFahrenheit == fahrenheit) {
    if (old_temp > degree) {
        Haier176_->Button = kHaierAcYrw02ButtonTempDown;
    }
    else {
        Haier176_->Button = kHaierAcYrw02ButtonTempUp;
    }
  } else {
    Haier176_->Button = kHaierAcYrw02ButtonCFAB;
  }
  Haier176_->UseFahrenheit = fahrenheit;

  uint8_t temp = degree;
  if (fahrenheit) {
    if (temp < kHaierAcYrw02MinTempF) {
        temp = kHaierAcYrw02MinTempF;
    }
    else if (temp > kHaierAcYrw02MaxTempF) {
        temp = kHaierAcYrw02MaxTempF;
    }
    if (degree >= 77) { temp++; }
    if (degree >= 79) { temp++; }
    Haier176_->ExtraDegreeF = temp % 2;
    Haier176_->Temp = (temp - kHaierAcYrw02MinTempF - Haier176_->ExtraDegreeF) >> 1;
  } else {
    if (temp < kHaierAcYrw02MinTempC) {
        temp = kHaierAcYrw02MinTempC;
    }
    else if (temp > kHaierAcYrw02MaxTempC) {
        temp = kHaierAcYrw02MaxTempC;
    }
    Haier176_->Temp = temp - kHaierAcYrw02MinTempC;
  }
}

uint8_t haierAc176GetTemp(HaierAc176Protocol *Haier176_) {
  if (!Haier176_->UseFahrenheit) {
      return Haier176_->Temp + kHaierAcYrw02MinTempC;
  }
  uint8_t degree = Haier176_->Temp * 2 + kHaierAcYrw02MinTempF +
                   Haier176_->ExtraDegreeF;
  if (degree >= 77) {
      degree--;
  }
  if (degree >= 79) {
      degree--;
  }
  return degree;
}

void haierAc176SetHealth(HaierAc176Protocol *Haier176_, const bool on) {
  Haier176_->Button = kHaierAcYrw02ButtonHealth;
  Haier176_->Health = on;
}

bool haierAc176GetHealth(HaierAc176Protocol *Haier176_) { return Haier176_->Health; }

bool haierAc176GetPower(HaierAc176Protocol *Haier176_) { return Haier176_->Power; }

void haierAc176SetPower(HaierAc176Protocol *Haier176_, const bool on) {
  Haier176_->Button = kHaierAcYrw02ButtonPower;
  Haier176_->Power = on;
}

void haierAc176On(HaierAc176Protocol *Haier176_) { haierAc176SetPower(Haier176_, true); }
void haierAc176Off(HaierAc176Protocol *Haier176_) { haierAc176SetPower(Haier176_, false); }

bool haierAc176GetSleep(HaierAc176Protocol *Haier176_) { return Haier176_->Sleep; }
void haierAc176SetSleep(HaierAc176Protocol *Haier176_, const bool on) {
  Haier176_->Button = kHaierAcYrw02ButtonSleep;
  Haier176_->Sleep = on;
}

bool haierAc176GetTurbo(HaierAc176Protocol *Haier176_) { return Haier176_->Turbo; }
void haierAc176SetTurbo(HaierAc176Protocol *Haier176_, const bool on) {
  switch (haierAc176GetMode(Haier176_)) {
    case kHaierAcYrw02Cool:
    case kHaierAcYrw02Heat:
      Haier176_->Turbo = on;
      Haier176_->Button = kHaierAcYrw02ButtonTurbo;
      if (on) {
          Haier176_->Quiet = false;
      }
  }
}

bool haierAc176GetQuiet(HaierAc176Protocol *Haier176_) { return Haier176_->Quiet; }
void haierAc176SetQuiet(HaierAc176Protocol *Haier176_, const bool on) {
  switch (haierAc176GetMode(Haier176_)) {
    case kHaierAcYrw02Cool:
    case kHaierAcYrw02Heat:
      Haier176_->Quiet = on;
      Haier176_->Button = kHaierAcYrw02ButtonTurbo;
      if (on) {
          Haier176_->Turbo = false;
      }
  }
}

uint8_t haierAc176GetFan(HaierAc176Protocol *Haier176_) { return Haier176_->Fan; }

void haierAc176SetFan(HaierAc176Protocol *Haier176_, const uint8_t speed) {
  switch (speed) {
    case kHaierAcYrw02FanLow:
    case kHaierAcYrw02FanMed:
    case kHaierAcYrw02FanHigh:
    case kHaierAcYrw02FanAuto:
      Haier176_->Fan = speed;
      Haier176_->Fan2 = (speed == kHaierAcYrw02FanAuto) ? 0 : speed;
      Haier176_->Button = kHaierAcYrw02ButtonFan;
  }
}

uint8_t haierAc176GetSwing(HaierAc176Protocol *Haier176_) { return haierAc176GetSwingV(Haier176_); }
void haierAc176SetSwing(HaierAc176Protocol *Haier176_, const uint8_t pos) { haierAc176SetSwingV(Haier176_, pos); }

uint8_t haierAc176GetSwingV(HaierAc176Protocol *Haier176_) { return Haier176_->SwingV; }

void haierAc176SetSwingV(HaierAc176Protocol *Haier176_, const uint8_t pos) {
  uint8_t newpos = pos;
  switch (pos) {
    case kHaierAcYrw02SwingVOff:
    case kHaierAcYrw02SwingVAuto:
    case kHaierAcYrw02SwingVTop:
    case kHaierAcYrw02SwingVMiddle:
    case kHaierAcYrw02SwingVBottom:
    case kHaierAcYrw02SwingVDown:
      Haier176_->Button = kHaierAcYrw02ButtonSwingV;
      break;
    default: return;
  }
  if (pos == kHaierAcYrw02SwingVMiddle && Haier176_->Mode == kHaierAcYrw02Heat) {
    newpos = kHaierAcYrw02SwingVBottom;
  }
  if (pos == kHaierAcYrw02SwingVBottom && Haier176_->Mode != kHaierAcYrw02Heat) {
    newpos = kHaierAcYrw02SwingVMiddle;
  }
  Haier176_->SwingV = newpos;
}

uint8_t haierAc176GetSwingH(HaierAc176Protocol *Haier176_) { return Haier176_->SwingH; }

void haierAc176SetSwingH(HaierAc176Protocol *Haier176_, const uint8_t pos) {
  switch (pos) {
    case kHaierAcYrw02SwingHMiddle:
    case kHaierAcYrw02SwingHLeftMax:
    case kHaierAcYrw02SwingHLeft:
    case kHaierAcYrw02SwingHRight:
    case kHaierAcYrw02SwingHRightMax:
    case kHaierAcYrw02SwingHAuto:
      Haier176_->Button = kHaierAcYrw02ButtonSwingH;
      break;
    default: return;
  }
  Haier176_->SwingH = pos;
}

void haierAc176SetTimerMode(HaierAc176Protocol *Haier176_, const uint8_t mode) {
  Haier176_->TimerMode = (mode > kHaierAcYrw02OffThenOnTimer) ?
                            kHaierAcYrw02NoTimers : mode;
  switch (Haier176_->TimerMode) {
    case kHaierAcYrw02NoTimers:
      haierAc176SetOnTimer(Haier176_, 0);
      haierAc176SetOffTimer(Haier176_, 0);
      break;
    case kHaierAcYrw02OffTimer:
      haierAc176SetOnTimer(Haier176_, 0);
      break;
    case kHaierAcYrw02OnTimer:
      haierAc176SetOffTimer(Haier176_, 0);
      break;
  }
}

uint8_t haierAc176GetTimerMode(HaierAc176Protocol *Haier176_) { return Haier176_->TimerMode; }

void haierAc176SetOnTimer(HaierAc176Protocol *Haier176_, const uint16_t mins) {
  const uint16_t nr_mins = MIN((uint16_t)(23 * 60 + 59), mins);
  Haier176_->OnTimerHrs = nr_mins / 60;
  Haier176_->OnTimerMins = nr_mins % 60;

  const bool enabled = (nr_mins > 0);
  uint8_t mode = haierAc176GetTimerMode(Haier176_);
  switch (mode) {
    case kHaierAcYrw02OffTimer:
      mode = enabled ? kHaierAcYrw02OffThenOnTimer : mode;
      break;
    case kHaierAcYrw02OnThenOffTimer:
    case kHaierAcYrw02OffThenOnTimer:
      mode = enabled ? kHaierAcYrw02OffThenOnTimer : kHaierAcYrw02OffTimer;
      break;
    default:
      mode = enabled << 1;
  }
  Haier176_->TimerMode = mode;
}

uint16_t haierAc176GetOnTimer(HaierAc176Protocol *Haier176_) {
  return Haier176_->OnTimerHrs * 60 + Haier176_->OnTimerMins;
}

void haierAc176SetOffTimer(HaierAc176Protocol *Haier176_, const uint16_t mins) {
  const uint16_t nr_mins = MIN((uint16_t)(23 * 60 + 59), mins);
  Haier176_->OffTimerHrs = nr_mins / 60;
  Haier176_->OffTimerMins = nr_mins % 60;

  const bool enabled = (nr_mins > 0);
  uint8_t mode = haierAc176GetTimerMode(Haier176_);
  switch (mode) {
    case kHaierAcYrw02OnTimer:
      mode = enabled ? kHaierAcYrw02OnThenOffTimer : mode;
      break;
    case kHaierAcYrw02OnThenOffTimer:
    case kHaierAcYrw02OffThenOnTimer:
      mode = enabled ? kHaierAcYrw02OnThenOffTimer : kHaierAcYrw02OnTimer;
      break;
    default:
      mode = enabled;
  }
  Haier176_->TimerMode = mode;
}

uint16_t haierAc176GetOffTimer(HaierAc176Protocol *Haier176_) {
  return Haier176_->OffTimerHrs * 60 + Haier176_->OffTimerMins;
}

bool haierAc176GetLock(HaierAc176Protocol *Haier176_) { return Haier176_->Lock; }
void haierAc176SetLock(HaierAc176Protocol *Haier176_, const bool on) {
  Haier176_->Button = kHaierAcYrw02ButtonLock;
  Haier176_->Lock = on;
}

uint8_t haierAc176ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHaierAcYrw02Cool;
    case kHeatOpMode: return kHaierAcYrw02Heat;
    case kDryOpMode:  return kHaierAcYrw02Dry;
    case kFanOpMode:  return kHaierAcYrw02Fan;
    default:          return kHaierAcYrw02Auto;
  }
}

uint8_t haierAc176ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kHaierAcYrw02FanLow;
    case kMediumFanSpeed: return kHaierAcYrw02FanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kHaierAcYrw02FanHigh;
    default:              return kHaierAcYrw02FanAuto;
  }
}

uint8_t haierAc176ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV:
    case kHighSwingV:   return kHaierAcYrw02SwingVTop;
    case kMiddleSwingV: return kHaierAcYrw02SwingVMiddle;
    case kLowSwingV:    return kHaierAcYrw02SwingVDown;
    case kLowestSwingV: return kHaierAcYrw02SwingVBottom;
    case kOffSwingV:    return kHaierAcYrw02SwingVOff;
    default:            return kHaierAcYrw02SwingVAuto;
  }
}

uint8_t haierAc176ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kMiddleSwingH:   return kHaierAcYrw02SwingHMiddle;
    case kLeftMaxSwingH:  return kHaierAcYrw02SwingHLeftMax;
    case kLeftSwingH:     return kHaierAcYrw02SwingHLeft;
    case kRightSwingH:    return kHaierAcYrw02SwingHRight;
    case kRightMaxSwingH: return kHaierAcYrw02SwingHRightMax;
    case kAutoSwingH:     return kHaierAcYrw02SwingHAuto;
    default:              return kHaierAcYrw02SwingHMiddle;
  }
}

opmode_t haierAc176ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHaierAcYrw02Cool: return kCoolOpMode;
    case kHaierAcYrw02Heat: return kHeatOpMode;
    case kHaierAcYrw02Dry:  return kDryOpMode;
    case kHaierAcYrw02Fan:  return kFanOpMode;
    default:                return kAutoOpMode;
  }
}

fanspeed_t haierAc176ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHaierAcYrw02FanHigh: return kMaxFanSpeed;
    case kHaierAcYrw02FanMed:  return kMediumFanSpeed;
    case kHaierAcYrw02FanLow:  return kMinFanSpeed;
    default:                   return kAutoFanSpeed;
  }
}

swingv_t haierAc176ToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kHaierAcYrw02SwingVTop:    return kHighestSwingV;
    case kHaierAcYrw02SwingVMiddle: return kMiddleSwingV;
    case kHaierAcYrw02SwingVDown:   return kLowSwingV;
    case kHaierAcYrw02SwingVBottom: return kLowestSwingV;
    case kHaierAcYrw02SwingVOff:    return kOffSwingV;
    default:                        return kAutoSwingV;
  }
}

swingh_t haierAc176ToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kHaierAcYrw02SwingHMiddle:   return kMiddleSwingH;
    case kHaierAcYrw02SwingHLeftMax:  return kLeftMaxSwingH;
    case kHaierAcYrw02SwingHLeft:     return kLeftSwingH;
    case kHaierAcYrw02SwingHRight:    return kRightSwingH;
    case kHaierAcYrw02SwingHRightMax: return kRightMaxSwingH;
    case kHaierAcYrw02SwingHAuto:     return kAutoSwingH;
    default:                          return kOffSwingH;
  }
}

bool haierAc176ToCommonTurbo(const uint8_t speed) { (void)speed; return false; }
bool haierAc176ToCommonQuiet(const uint8_t speed) { (void)speed; return false; }

state_t haierAc176ToCommon(HaierAc176Protocol *Haier176_) {
  state_t result;
  result.protocol = HAIER_AC_YRW02;
  result.model = haierAc176GetModel(Haier176_);
  result.power = Haier176_->Power;
  result.mode = haierAc176ToCommonMode(Haier176_->Mode);
  result.celsius = !Haier176_->UseFahrenheit;
  result.degrees = haierAc176GetTemp(Haier176_);
  result.fanspeed = haierAc176ToCommonFanSpeed(Haier176_->Fan);
  result.swingv = haierAc176ToCommonSwingV(Haier176_->SwingV);
  result.swingh = haierAc176ToCommonSwingH(Haier176_->SwingH);
  result.filter = Haier176_->Health;
  result.sleep = Haier176_->Sleep ? 0 : -1;
  result.turbo = Haier176_->Turbo;
  result.quiet = Haier176_->Quiet;
  result.econo = false;
  result.light = false;
  result.clean = false;
  result.beep = true;
  result.clock = -1;
  return result;
}

void haierAc176ToString(HaierAc176Protocol *Haier176_, char *buf, size_t cap) {
  addModelToString(buf, cap, HAIER_AC176, haierAc176GetModel(Haier176_), false);
  addBoolToString(buf, cap, Haier176_->Power, kPowerStr, true);
  uint8_t cmd = Haier176_->Button;
  addIntToString(buf, cap, cmd, kButtonStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (cmd) {
    case kHaierAcYrw02ButtonPower:    haierAppendStr(buf, cap, kPowerStr); break;
    case kHaierAcYrw02ButtonMode:     haierAppendStr(buf, cap, kModeStr); break;
    case kHaierAcYrw02ButtonFan:      haierAppendStr(buf, cap, kFanStr); break;
    case kHaierAcYrw02ButtonTempUp:   haierAppendStr(buf, cap, kTempUpStr); break;
    case kHaierAcYrw02ButtonTempDown: haierAppendStr(buf, cap, kTempDownStr); break;
    case kHaierAcYrw02ButtonSleep:    haierAppendStr(buf, cap, kSleepStr); break;
    case kHaierAcYrw02ButtonHealth:   haierAppendStr(buf, cap, kHealthStr); break;
    case kHaierAcYrw02ButtonSwingV:   haierAppendStr(buf, cap, kSwingVStr); break;
    case kHaierAcYrw02ButtonSwingH:   haierAppendStr(buf, cap, kSwingHStr); break;
    case kHaierAcYrw02ButtonTurbo:    haierAppendStr(buf, cap, kTurboStr); break;
    case kHaierAcYrw02ButtonTimer:    haierAppendStr(buf, cap, kTimerStr); break;
    case kHaierAcYrw02ButtonLock:     haierAppendStr(buf, cap, kLockStr); break;
    case kHaierAcYrw02ButtonCFAB:
      haierAppendStr(buf, cap, kCelsiusFahrenheitStr); break;
    default:                          haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  addModeToString(buf, cap, Haier176_->Mode, kHaierAcYrw02Auto, kHaierAcYrw02Cool,
                  kHaierAcYrw02Heat, kHaierAcYrw02Dry, kHaierAcYrw02Fan);
  addTempToString(buf, cap, haierAc176GetTemp(Haier176_), !Haier176_->UseFahrenheit, true);
  addFanToString(buf, cap, Haier176_->Fan, kHaierAcYrw02FanHigh,
                 kHaierAcYrw02FanLow, kHaierAcYrw02FanAuto,
                 kHaierAcYrw02FanAuto, kHaierAcYrw02FanMed,
                 kHaierAcYrw02FanHigh);
  addBoolToString(buf, cap, Haier176_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, Haier176_->Quiet, kQuietStr, true);
  addIntToString(buf, cap, Haier176_->SwingV, kSwingVStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (Haier176_->SwingV) {
    case kHaierAcYrw02SwingVOff:    haierAppendStr(buf, cap, kOffStr); break;
    case kHaierAcYrw02SwingVAuto:   haierAppendStr(buf, cap, kAutoStr); break;
    case kHaierAcYrw02SwingVBottom: haierAppendStr(buf, cap, kLowestStr); break;
    case kHaierAcYrw02SwingVDown:   haierAppendStr(buf, cap, kLowStr); break;
    case kHaierAcYrw02SwingVTop:    haierAppendStr(buf, cap, kHighestStr); break;
    case kHaierAcYrw02SwingVMiddle: haierAppendStr(buf, cap, kMiddleStr); break;
    default:                        haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  addSwingHToString(buf, cap, Haier176_->SwingH, kHaierAcYrw02SwingHAuto,
                    kHaierAcYrw02SwingHLeftMax, kHaierAcYrw02SwingHLeft,
                    kHaierAcYrw02SwingHMiddle, kHaierAcYrw02SwingHRight,
                    kHaierAcYrw02SwingHRightMax,
                    kHaierAcYrw02SwingHMiddle, kHaierAcYrw02SwingHMiddle,
                    kHaierAcYrw02SwingHMiddle, kHaierAcYrw02SwingHMiddle,
                    kHaierAcYrw02SwingHMiddle);
  addBoolToString(buf, cap, Haier176_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, Haier176_->Health, kHealthStr, true);
  const uint8_t tmode = haierAc176GetTimerMode(Haier176_);
  addIntToString(buf, cap, tmode, kTimerModeStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (tmode) {
    case kHaierAcYrw02NoTimers:       haierAppendStr(buf, cap, kNAStr); break;
    case kHaierAcYrw02OnTimer:        haierAppendStr(buf, cap, kOnStr); break;
    case kHaierAcYrw02OffTimer:       haierAppendStr(buf, cap, kOffStr); break;
    case kHaierAcYrw02OnThenOffTimer:
      haierAppendStr(buf, cap, kOnStr);
      haierAppendStr(buf, cap, "-");
      haierAppendStr(buf, cap, kOffStr);
      break;
    case kHaierAcYrw02OffThenOnTimer:
      haierAppendStr(buf, cap, kOffStr);
      haierAppendStr(buf, cap, "-");
      haierAppendStr(buf, cap, kOnStr);
      break;
    default: haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  {
    char tmp[64];
    tmp[0] = '\0';
    if (tmode != kHaierAcYrw02NoTimers && tmode != kHaierAcYrw02OffTimer) {
      minsToString(tmp, sizeof(tmp), haierAc176GetOnTimer(Haier176_));
    }
    else {
        snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOnTimerStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (tmode != kHaierAcYrw02NoTimers && tmode != kHaierAcYrw02OnTimer) {
      minsToString(tmp, sizeof(tmp), haierAc176GetOffTimer(Haier176_));
    }
    else {
        snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOffTimerStr, true);
  }
  addBoolToString(buf, cap, Haier176_->Lock, kLockStr, true);
}

void haierAcYrw02StateReset(HaierAc176Protocol *Haier176_) { haierAc176StateReset(Haier176_); }

void haierAcYrw02Send(ir_send_ctx_t *sctx, HaierAc176Protocol *Haier176_, const uint16_t repeat) {
  uint8_t tmp[kHaierAC176StateLength];
  haierAc176GetRaw(Haier176_, tmp);
  sendHaierACYRW02(sctx, tmp, kHaierACYRW02StateLength, repeat);
}

void haierAcYrw02SetRaw(HaierAc176Protocol *Haier176_, const uint8_t new_code[]) {
  memcpy(Haier176_->raw, new_code, kHaierACYRW02StateLength);
}

bool haierAcYrw02ValidChecksum(const uint8_t state[], const uint16_t length) {
  return haierAc176ValidChecksum(state, length);
}

void haierAc160Checksum(HaierAc160Protocol *Haier160_) {
  Haier160_->Sum = sumBytes8(Haier160_->raw, kHaierACYRW02StateLength - 1, 0);
  Haier160_->Sum2 = sumBytes8(Haier160_->raw + kHaierACYRW02StateLength,
                             kHaierAC160StateLength -
                                 kHaierACYRW02StateLength - 1,
                             0);
}

bool haierAc160ValidChecksum(const uint8_t state[], const uint16_t length) {
  return haierAc176ValidChecksum(state, length);
}

void haierAc160StateReset(HaierAc160Protocol *Haier160_) {
  memset(Haier160_->raw, 0, sizeof Haier160_->raw);
  Haier160_->Model = kHaierAcYrw02ModelA;
  Haier160_->Prefix = kHaierAc160Prefix;
  Haier160_->Temp = kHaierAcYrw02DefTempC - kHaierAcYrw02MinTempC;
  haierAc160SetClean(Haier160_, false);
  haierAc160SetFan(Haier160_, kHaierAcYrw02FanAuto);
  Haier160_->Power = true;
  Haier160_->Button = kHaierAcYrw02ButtonPower;
}

void haierAc160Begin(void) {  }

void haierAc160Send(ir_send_ctx_t *sctx, HaierAc160Protocol *Haier160_, const uint16_t repeat) {
  uint8_t tmp[kHaierAC160StateLength];

  haierAc160GetRaw(Haier160_, tmp);

  sendHaierAC160(sctx, tmp, kHaierAC160StateLength, repeat);
}

void haierAc160GetRaw(HaierAc160Protocol *Haier160_, uint8_t *output) {
  haierAc160Checksum(Haier160_);
  memcpy(output, Haier160_->raw, kHaierAC160StateLength);
}

void haierAc160SetRaw(HaierAc160Protocol *Haier160_, const uint8_t new_code[]) {
  memcpy(Haier160_->raw, new_code, kHaierAC160StateLength);
}

void haierAc160SetButton(HaierAc160Protocol *Haier160_, const uint8_t button) {
  switch (button) {
    case kHaierAcYrw02ButtonTempUp:
    case kHaierAcYrw02ButtonTempDown:
    case kHaierAcYrw02ButtonSwingV:
    case kHaierAcYrw02ButtonSwingH:
    case kHaierAcYrw02ButtonFan:
    case kHaierAcYrw02ButtonPower:
    case kHaierAcYrw02ButtonMode:
    case kHaierAcYrw02ButtonHealth:
    case kHaierAcYrw02ButtonTurbo:
    case kHaierAcYrw02ButtonSleep:
    case kHaierAcYrw02ButtonLock:
    case kHaierAc160ButtonClean:
    case kHaierAcYrw02ButtonCFAB:
      Haier160_->Button = button;
  }
}

uint8_t haierAc160GetButton(HaierAc160Protocol *Haier160_) { return Haier160_->Button; }

void haierAc160SetMode(HaierAc160Protocol *Haier160_, const uint8_t mode) {
  switch (mode) {
    case kHaierAcYrw02Auto:
    case kHaierAcYrw02Dry:
    case kHaierAcYrw02Fan:
      Haier160_->Turbo = false;
      Haier160_->Quiet = false;
      __attribute__((fallthrough));
    case kHaierAcYrw02Cool:
    case kHaierAcYrw02Heat:
      Haier160_->Button = kHaierAcYrw02ButtonMode;
      Haier160_->Mode = mode;
      break;
    default:
      haierAc160SetMode(Haier160_, kHaierAcYrw02Auto);
  }
  Haier160_->AuxHeating = (Haier160_->Mode == kHaierAcYrw02Heat);
}

uint8_t haierAc160GetMode(HaierAc160Protocol *Haier160_) { return Haier160_->Mode; }

void haierAc160SetUseFahrenheit(HaierAc160Protocol *Haier160_, const bool on) { Haier160_->UseFahrenheit = on; }
bool haierAc160GetUseFahrenheit(HaierAc160Protocol *Haier160_) { return Haier160_->UseFahrenheit; }

void haierAc160SetTemp(HaierAc160Protocol *Haier160_, const uint8_t degree, const bool fahrenheit) {
  uint8_t old_temp = haierAc160GetTemp(Haier160_);
  if (old_temp == degree) {
      return;
  }

  if (Haier160_->UseFahrenheit == fahrenheit) {
    if (old_temp > degree) {
        Haier160_->Button = kHaierAcYrw02ButtonTempDown;
    }
    else {
        Haier160_->Button = kHaierAcYrw02ButtonTempUp;
    }
  } else {
    Haier160_->Button = kHaierAcYrw02ButtonCFAB;
  }
  Haier160_->UseFahrenheit = fahrenheit;

  uint8_t temp = degree;
  if (fahrenheit) {
    if (temp < kHaierAcYrw02MinTempF) {
        temp = kHaierAcYrw02MinTempF;
    }
    else if (temp > kHaierAcYrw02MaxTempF) {
        temp = kHaierAcYrw02MaxTempF;
    }
    if (degree >= 77) { temp++; }
    if (degree >= 79) { temp++; }
    Haier160_->ExtraDegreeF = temp % 2;
    Haier160_->Temp = (temp - kHaierAcYrw02MinTempF - Haier160_->ExtraDegreeF) >> 1;
  } else {
    if (temp < kHaierAcYrw02MinTempC) {
        temp = kHaierAcYrw02MinTempC;
    }
    else if (temp > kHaierAcYrw02MaxTempC) {
        temp = kHaierAcYrw02MaxTempC;
    }
    Haier160_->Temp = temp - kHaierAcYrw02MinTempC;
  }
}

uint8_t haierAc160GetTemp(HaierAc160Protocol *Haier160_) {
  if (!Haier160_->UseFahrenheit) {
      return Haier160_->Temp + kHaierAcYrw02MinTempC;
  }
  uint8_t degree = Haier160_->Temp * 2 + kHaierAcYrw02MinTempF +
                   Haier160_->ExtraDegreeF;
  if (degree >= 77) {
      degree--;
  }
  if (degree >= 79) {
      degree--;
  }
  return degree;
}

void haierAc160SetClean(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = kHaierAc160ButtonClean;
  Haier160_->Clean = on;
  Haier160_->Clean2 = on;
}

bool haierAc160GetClean(HaierAc160Protocol *Haier160_) { return Haier160_->Clean && Haier160_->Clean2; }

bool haierAc160GetPower(HaierAc160Protocol *Haier160_) { return Haier160_->Power; }
void haierAc160SetPower(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = kHaierAcYrw02ButtonPower;
  Haier160_->Power = on;
}

void haierAc160On(HaierAc160Protocol *Haier160_) { haierAc160SetPower(Haier160_, true); }
void haierAc160Off(HaierAc160Protocol *Haier160_) { haierAc160SetPower(Haier160_, false); }

bool haierAc160GetSleep(HaierAc160Protocol *Haier160_) { return Haier160_->Sleep; }
void haierAc160SetSleep(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = kHaierAcYrw02ButtonSleep;
  Haier160_->Sleep = on;
}

bool haierAc160GetTurbo(HaierAc160Protocol *Haier160_) { return Haier160_->Turbo; }
void haierAc160SetTurbo(HaierAc160Protocol *Haier160_, const bool on) {
  switch (haierAc160GetMode(Haier160_)) {
    case kHaierAcYrw02Cool:
    case kHaierAcYrw02Heat:
      Haier160_->Turbo = on;
      Haier160_->Button = kHaierAcYrw02ButtonTurbo;
      if (on) {
          Haier160_->Quiet = false;
      }
  }
}

bool haierAc160GetQuiet(HaierAc160Protocol *Haier160_) { return Haier160_->Quiet; }
void haierAc160SetQuiet(HaierAc160Protocol *Haier160_, const bool on) {
  switch (haierAc160GetMode(Haier160_)) {
    case kHaierAcYrw02Cool:
    case kHaierAcYrw02Heat:
      Haier160_->Quiet = on;
      Haier160_->Button = kHaierAcYrw02ButtonTurbo;
      if (on) {
          Haier160_->Turbo = false;
      }
  }
}

bool haierAc160GetAuxHeating(HaierAc160Protocol *Haier160_) { return Haier160_->AuxHeating; }
void haierAc160SetAuxHeating(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = kHaierAc160ButtonAuxHeating;
  Haier160_->AuxHeating = on;
}

bool haierAc160GetLightToggle(HaierAc160Protocol *Haier160_) {
  return Haier160_->Button == kHaierAc160ButtonLight;
}

void haierAc160SetLightToggle(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = on ? kHaierAc160ButtonLight : kHaierAcYrw02ButtonPower;
}

uint8_t haierAc160GetFan(HaierAc160Protocol *Haier160_) { return Haier160_->Fan; }

void haierAc160SetFan(HaierAc160Protocol *Haier160_, const uint8_t speed) {
  switch (speed) {
    case kHaierAcYrw02FanLow:
    case kHaierAcYrw02FanMed:
    case kHaierAcYrw02FanHigh:
    case kHaierAcYrw02FanAuto:
      Haier160_->Fan = speed;
      Haier160_->Fan2 = (speed == kHaierAcYrw02FanAuto) ? 0 : speed;
      Haier160_->Button = kHaierAcYrw02ButtonFan;
  }
}

void haierAc160SetHealth(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = kHaierAcYrw02ButtonHealth;
  Haier160_->Health = on;
}

bool haierAc160GetHealth(HaierAc160Protocol *Haier160_) { return Haier160_->Health; }

uint8_t haierAc160GetSwingV(HaierAc160Protocol *Haier160_) { return Haier160_->SwingV; }

void haierAc160SetSwingV(HaierAc160Protocol *Haier160_, const uint8_t pos) {
  switch (pos) {
    case kHaierAc160SwingVOff:
    case kHaierAc160SwingVAuto:
    case kHaierAc160SwingVTop:
    case kHaierAc160SwingVHighest:
    case kHaierAc160SwingVHigh:
    case kHaierAc160SwingVMiddle:
    case kHaierAc160SwingVLow:
    case kHaierAc160SwingVLowest:
      Haier160_->Button = kHaierAcYrw02ButtonSwingV;
      Haier160_->SwingV = pos;
      break;
    default: return;
  }
}

void haierAc160SetTimerMode(HaierAc160Protocol *Haier160_, const uint8_t mode) {
  Haier160_->TimerMode = (mode > kHaierAcYrw02OffThenOnTimer) ?
                            kHaierAcYrw02NoTimers : mode;
  switch (Haier160_->TimerMode) {
    case kHaierAcYrw02NoTimers:
      haierAc160SetOnTimer(Haier160_, 0);
      haierAc160SetOffTimer(Haier160_, 0);
      break;
    case kHaierAcYrw02OffTimer:
      haierAc160SetOnTimer(Haier160_, 0);
      break;
    case kHaierAcYrw02OnTimer:
      haierAc160SetOffTimer(Haier160_, 0);
      break;
  }
}

uint8_t haierAc160GetTimerMode(HaierAc160Protocol *Haier160_) { return Haier160_->TimerMode; }

void haierAc160SetOnTimer(HaierAc160Protocol *Haier160_, const uint16_t mins) {
  const uint16_t nr_mins = MIN((uint16_t)(23 * 60 + 59), mins);
  Haier160_->OnTimerHrs = nr_mins / 60;
  Haier160_->OnTimerMins = nr_mins % 60;

  const bool enabled = (nr_mins > 0);
  uint8_t mode = haierAc160GetTimerMode(Haier160_);
  switch (mode) {
    case kHaierAcYrw02OffTimer:
      mode = enabled ? kHaierAcYrw02OffThenOnTimer : mode;
      break;
    case kHaierAcYrw02OnThenOffTimer:
    case kHaierAcYrw02OffThenOnTimer:
      mode = enabled ? kHaierAcYrw02OffThenOnTimer : kHaierAcYrw02OffTimer;
      break;
    default:
      mode = enabled << 1;
  }
  Haier160_->TimerMode = mode;
}

uint16_t haierAc160GetOnTimer(HaierAc160Protocol *Haier160_) {
  return Haier160_->OnTimerHrs * 60 + Haier160_->OnTimerMins;
}

void haierAc160SetOffTimer(HaierAc160Protocol *Haier160_, const uint16_t mins) {
  const uint16_t nr_mins = MIN((uint16_t)(23 * 60 + 59), mins);
  Haier160_->OffTimerHrs = nr_mins / 60;
  Haier160_->OffTimerMins = nr_mins % 60;

  const bool enabled = (nr_mins > 0);
  uint8_t mode = haierAc160GetTimerMode(Haier160_);
  switch (mode) {
    case kHaierAcYrw02OnTimer:
      mode = enabled ? kHaierAcYrw02OnThenOffTimer : mode;
      break;
    case kHaierAcYrw02OnThenOffTimer:
    case kHaierAcYrw02OffThenOnTimer:
      mode = enabled ? kHaierAcYrw02OnThenOffTimer : kHaierAcYrw02OnTimer;
      break;
    default:
      mode = enabled;
  }
  Haier160_->TimerMode = mode;
}

uint16_t haierAc160GetOffTimer(HaierAc160Protocol *Haier160_) {
  return Haier160_->OffTimerHrs * 60 + Haier160_->OffTimerMins;
}

bool haierAc160GetLock(HaierAc160Protocol *Haier160_) { return Haier160_->Lock; }
void haierAc160SetLock(HaierAc160Protocol *Haier160_, const bool on) {
  Haier160_->Button = kHaierAcYrw02ButtonLock;
  Haier160_->Lock = on;
}

uint8_t haierAc160ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHaierAcYrw02Cool;
    case kHeatOpMode: return kHaierAcYrw02Heat;
    case kDryOpMode:  return kHaierAcYrw02Dry;
    case kFanOpMode:  return kHaierAcYrw02Fan;
    default:          return kHaierAcYrw02Auto;
  }
}

uint8_t haierAc160ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kHaierAcYrw02FanLow;
    case kMediumFanSpeed: return kHaierAcYrw02FanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kHaierAcYrw02FanHigh;
    default:              return kHaierAcYrw02FanAuto;
  }
}

uint8_t haierAc160ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kHaierAc160SwingVTop;
    case kHighSwingV:    return kHaierAc160SwingVHigh;
    case kMiddleSwingV:  return kHaierAc160SwingVMiddle;
    case kLowSwingV:     return kHaierAc160SwingVLow;
    case kLowestSwingV:  return kHaierAc160SwingVLowest;
    case kOffSwingV:     return kHaierAc160SwingVOff;
    default:             return kHaierAc160SwingVAuto;
  }
}

opmode_t haierAc160ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHaierAcYrw02Cool: return kCoolOpMode;
    case kHaierAcYrw02Heat: return kHeatOpMode;
    case kHaierAcYrw02Dry:  return kDryOpMode;
    case kHaierAcYrw02Fan:  return kFanOpMode;
    default:                return kAutoOpMode;
  }
}

fanspeed_t haierAc160ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHaierAcYrw02FanHigh: return kMaxFanSpeed;
    case kHaierAcYrw02FanMed:  return kMediumFanSpeed;
    case kHaierAcYrw02FanLow:  return kMinFanSpeed;
    default:                   return kAutoFanSpeed;
  }
}

swingv_t haierAc160ToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kHaierAc160SwingVTop:
    case kHaierAc160SwingVHighest: return kHighestSwingV;
    case kHaierAc160SwingVHigh:    return kHighSwingV;
    case kHaierAc160SwingVMiddle:  return kMiddleSwingV;
    case kHaierAc160SwingVLow:     return kLowSwingV;
    case kHaierAc160SwingVLowest:  return kLowestSwingV;
    case kHaierAc160SwingVOff:     return kOffSwingV;
    default:                       return kAutoSwingV;
  }
}

bool haierAc160ToCommonTurbo(const uint8_t speed) { (void)speed; return false; }
bool haierAc160ToCommonQuiet(const uint8_t speed) { (void)speed; return false; }

state_t haierAc160ToCommon(HaierAc160Protocol *Haier160_, const state_t *prev) {
  state_t result;
  if (prev != NULL) {
    result = *prev;
  } else {
    result = state_t_init;
    result.light = false;
  }
  result.protocol = HAIER_AC160;
  result.power = Haier160_->Power;
  result.mode = haierAc160ToCommonMode(Haier160_->Mode);
  result.celsius = !Haier160_->UseFahrenheit;
  result.degrees = haierAc160GetTemp(Haier160_);
  result.fanspeed = haierAc160ToCommonFanSpeed(Haier160_->Fan);
  result.swingv = haierAc160ToCommonSwingV(Haier160_->SwingV);
  result.swingh = kOffSwingH;
  result.sleep = Haier160_->Sleep ? 0 : -1;
  result.turbo = Haier160_->Turbo;
  result.quiet = Haier160_->Quiet;
  result.clean = Haier160_->Clean && Haier160_->Clean2;
  result.light ^= haierAc160GetLightToggle(Haier160_);
  result.filter = Haier160_->Health;
  result.model = -1;
  result.econo = false;
  result.beep = true;
  result.clock = -1;
  return result;
}

void haierAc160ToString(HaierAc160Protocol *Haier160_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Haier160_->Power, kPowerStr, false);
  uint8_t cmd = Haier160_->Button;
  addIntToString(buf, cap, cmd, kButtonStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (cmd) {
    case kHaierAcYrw02ButtonPower:    haierAppendStr(buf, cap, kPowerStr); break;
    case kHaierAcYrw02ButtonMode:     haierAppendStr(buf, cap, kModeStr); break;
    case kHaierAcYrw02ButtonFan:      haierAppendStr(buf, cap, kFanStr); break;
    case kHaierAcYrw02ButtonTempUp:   haierAppendStr(buf, cap, kTempUpStr); break;
    case kHaierAcYrw02ButtonTempDown: haierAppendStr(buf, cap, kTempDownStr); break;
    case kHaierAcYrw02ButtonSleep:    haierAppendStr(buf, cap, kSleepStr); break;
    case kHaierAcYrw02ButtonHealth:   haierAppendStr(buf, cap, kHealthStr); break;
    case kHaierAcYrw02ButtonSwingV:   haierAppendStr(buf, cap, kSwingVStr); break;
    case kHaierAcYrw02ButtonSwingH:   haierAppendStr(buf, cap, kSwingHStr); break;
    case kHaierAcYrw02ButtonTurbo:    haierAppendStr(buf, cap, kTurboStr); break;
    case kHaierAcYrw02ButtonTimer:    haierAppendStr(buf, cap, kTimerStr); break;
    case kHaierAcYrw02ButtonLock:     haierAppendStr(buf, cap, kLockStr); break;
    case kHaierAc160ButtonClean:      haierAppendStr(buf, cap, kCleanStr); break;
    case kHaierAc160ButtonLight:      haierAppendStr(buf, cap, kLightStr); break;
    case kHaierAc160ButtonAuxHeating: haierAppendStr(buf, cap, kHeatingStr); break;
    case kHaierAcYrw02ButtonCFAB:
      haierAppendStr(buf, cap, kCelsiusFahrenheitStr); break;
    default:                          haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  addModeToString(buf, cap, Haier160_->Mode, kHaierAcYrw02Auto, kHaierAcYrw02Cool,
                  kHaierAcYrw02Heat, kHaierAcYrw02Dry, kHaierAcYrw02Fan);
  addTempToString(buf, cap, haierAc160GetTemp(Haier160_), !Haier160_->UseFahrenheit, true);
  addFanToString(buf, cap, Haier160_->Fan, kHaierAcYrw02FanHigh,
                 kHaierAcYrw02FanLow, kHaierAcYrw02FanAuto,
                 kHaierAcYrw02FanAuto, kHaierAcYrw02FanMed,
                 kHaierAcYrw02FanHigh);
  addBoolToString(buf, cap, Haier160_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, Haier160_->Quiet, kQuietStr, true);
  addBoolToString(buf, cap, Haier160_->Health, kHealthStr, true);
  addIntToString(buf, cap, Haier160_->SwingV, kSwingVStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (Haier160_->SwingV) {
    case kHaierAc160SwingVOff:     haierAppendStr(buf, cap, kOffStr); break;
    case kHaierAc160SwingVAuto:    haierAppendStr(buf, cap, kAutoStr); break;
    case kHaierAc160SwingVTop:     haierAppendStr(buf, cap, kTopStr); break;
    case kHaierAc160SwingVHighest: haierAppendStr(buf, cap, kHighestStr); break;
    case kHaierAc160SwingVHigh:    haierAppendStr(buf, cap, kHighStr); break;
    case kHaierAc160SwingVMiddle:  haierAppendStr(buf, cap, kMiddleStr); break;
    case kHaierAc160SwingVLow:     haierAppendStr(buf, cap, kLowStr); break;
    case kHaierAc160SwingVLowest:  haierAppendStr(buf, cap, kLowestStr); break;
    default:                       haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  addBoolToString(buf, cap, Haier160_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, haierAc160GetClean(Haier160_), kCleanStr, true);
  const uint8_t tmode = haierAc160GetTimerMode(Haier160_);
  addIntToString(buf, cap, tmode, kTimerModeStr, true);
  haierAppendStr(buf, cap, kSpaceLBraceStr);
  switch (tmode) {
    case kHaierAcYrw02NoTimers:       haierAppendStr(buf, cap, kNAStr); break;
    case kHaierAcYrw02OnTimer:        haierAppendStr(buf, cap, kOnStr); break;
    case kHaierAcYrw02OffTimer:       haierAppendStr(buf, cap, kOffStr); break;
    case kHaierAcYrw02OnThenOffTimer:
      haierAppendStr(buf, cap, kOnStr);
      haierAppendStr(buf, cap, "-");
      haierAppendStr(buf, cap, kOffStr);
      break;
    case kHaierAcYrw02OffThenOnTimer:
      haierAppendStr(buf, cap, kOffStr);
      haierAppendStr(buf, cap, "-");
      haierAppendStr(buf, cap, kOnStr);
      break;
    default: haierAppendStr(buf, cap, kUnknownStr);
  }
  haierAppendStr(buf, cap, ")");
  {
    char tmp[64];
    tmp[0] = '\0';
    if (tmode != kHaierAcYrw02NoTimers && tmode != kHaierAcYrw02OffTimer) {
      minsToString(tmp, sizeof(tmp), haierAc160GetOnTimer(Haier160_));
    }
    else {
        snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOnTimerStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (tmode != kHaierAcYrw02NoTimers && tmode != kHaierAcYrw02OnTimer) {
      minsToString(tmp, sizeof(tmp), haierAc160GetOffTimer(Haier160_));
    }
    else {
        snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOffTimerStr, true);
  }
  addBoolToString(buf, cap, Haier160_->Lock, kLockStr, true);
  addBoolToString(buf, cap, Haier160_->AuxHeating, kHeatingStr, true);
}
