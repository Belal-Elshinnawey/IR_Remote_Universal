// Copyright 2019 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Tcl.h"
#include "irtext.h"

#define kTcl112AcHdrMark   3000
#define kTcl112AcHdrSpace  1650
#define kTcl112AcBitMark    500
#define kTcl112AcOneSpace  1050
#define kTcl112AcZeroSpace  325
#define kTcl112AcGap       kDefaultMessageGap
#define kTcl112AcFreq        38

#define kTcl96AcHdrMark    1056
#define kTcl96AcHdrSpace    550
#define kTcl96AcBitMark     600
#define kTcl96AcGap        kDefaultMessageGap
#define kTcl96AcFreq         38
#define kTcl96AcSpaceCount    4

static const uint16_t kTcl96AcBitSpaces[kTcl96AcSpaceCount] = {
  360,
  838,
  2182,
  1444
};

void sendTcl112Ac(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kTcl112AcHdrMark, kTcl112AcHdrSpace,
               kTcl112AcBitMark, kTcl112AcOneSpace,
               kTcl112AcBitMark, kTcl112AcZeroSpace,
               kTcl112AcBitMark, kTcl112AcGap,
               data, nbytes, kTcl112AcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendTcl96Ac(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat) {
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kTcl96AcHdrMark, kTcl96AcHdrSpace);

  for (uint16_t pos = 0; pos < nbytes; pos++) {
    uint8_t databyte = data[pos];
    for (uint8_t bits = 0; bits < 8; bits += 2) {
      add_ir_single_mark(sctx, kTcl96AcBitMark,
                         kTcl96AcBitSpaces[GETBITS8(databyte, 8 - 2, 2)]);
      databyte <<= 2;
    }
  }

  add_ir_single_mark(sctx, kTcl96AcBitMark, kTcl96AcGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTcl96Ac(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (results->rawlen < nbits + kHeader + kFooter - 1 + offset) {
      return false;
  }
  if (strict && nbits != kTcl96AcBits) {
      return false;
  }

  uint8_t data = 0;

  if (!matchMark(results->rawbuf[offset++], kTcl96AcHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kTcl96AcHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  for (uint16_t bits_so_far = 0; bits_so_far < nbits; bits_so_far += 2) {
    if (bits_so_far % 8) {
        data <<= 2;
    }
    else {
        data = 0;
    }
    if (!matchMark(results->rawbuf[offset++], kTcl96AcBitMark,
                   kUseDefTol, kMarkExcess)) {
        return false;
    }
    uint8_t value = 0;
    while (value < kTcl96AcSpaceCount) {
      if (matchSpace(results->rawbuf[offset], kTcl96AcBitSpaces[value],
                     kUseDefTol, kMarkExcess)) {
        data += value;
        break;
      }
      value++;
    }
    if (value >= kTcl96AcSpaceCount) {
        return false;
    }
    offset++;
    *(results->state + bits_so_far / 8) = data;
  }

  if (!matchMark(results->rawbuf[offset++], kTcl96AcBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kTcl96AcGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  results->decode_type = TCL96AC;
  results->bits = nbits;
  return true;
}

uint8_t tcl112AcCalcChecksum(const uint8_t *state, const uint16_t length) {
  if (length) {
    if (length > 4 && state[3] == 0x02) {
      return sumBytes8(state, length - 1, 0xF);
    } else {
      return sumBytes8(state, length - 1, 0);
    }
  } else {
    return 0;
  }
}

bool tcl112AcValidChecksum(const uint8_t *state, const uint16_t length) {
  return (length > 1 &&
          state[length - 1] == tcl112AcCalcChecksum(state, length));
}

void tcl112AcChecksum(Tcl112Protocol *Tcl112_) {
  Tcl112_->Sum = tcl112AcCalcChecksum(Tcl112_->raw, kTcl112AcStateLength);
}

bool tcl112AcIsTcl(const uint8_t *state) {
  Tcl112Protocol mesg;
  memcpy(mesg.raw, state, kTcl112AcStateLength);
  return (mesg.MsgType != kTcl112AcNormal) || mesg.isTcl;
}

void tcl112AcStateReset(Tcl112Protocol *Tcl112_) {
  static const uint8_t reset[kTcl112AcStateLength] = {
      0x23, 0xCB, 0x26, 0x01, 0x00, 0x24, 0x03, 0x07, 0x40, 0x00, 0x00, 0x00,
      0x00, 0x03};
  memcpy(Tcl112_->raw, reset, kTcl112AcStateLength);
  Tcl112_->quiet = false;
  Tcl112_->quiet_prev = false;
  Tcl112_->quiet_explictly_set = false;
}

void tcl112AcBegin(void) {  }

void tcl112AcSend(ir_send_ctx_t *sctx, Tcl112Protocol *Tcl112_, const uint16_t repeat) {
  uint8_t save[kTcl112AcStateLength];

  if (Tcl112_->quiet != Tcl112_->quiet_prev) {

    memcpy(save, Tcl112_->raw, kTcl112AcStateLength);
    static const uint8_t quiet_off[kTcl112AcStateLength] = {
        0x23, 0xCB, 0x26, 0x02, 0x00, 0x40, 0x00,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65};
    tcl112AcSetRaw(Tcl112_, quiet_off, kTcl112AcStateLength);
    tcl112AcSetQuiet(Tcl112_, Tcl112_->quiet);

    uint8_t tmp[kTcl112AcStateLength];

    tcl112AcGetRaw(Tcl112_, tmp);

    sendTcl112Ac(sctx, tmp, kTcl112AcStateLength, repeat);
    Tcl112_->quiet_prev = Tcl112_->quiet;

    tcl112AcSetRaw(Tcl112_, save, kTcl112AcStateLength);
    if (Tcl112_->MsgType == kTcl112AcNormal) {
        Tcl112_->isTcl = true;
    }
  }

  uint8_t tmp[kTcl112AcStateLength];

  tcl112AcGetRaw(Tcl112_, tmp);

  sendTcl112Ac(sctx, tmp, kTcl112AcStateLength, repeat);
}

void tcl112AcGetRaw(Tcl112Protocol *Tcl112_, uint8_t *output) {
  tcl112AcChecksum(Tcl112_);

  memcpy(output, Tcl112_->raw, kTcl112AcStateLength);
}

void tcl112AcSetRaw(Tcl112Protocol *Tcl112_, const uint8_t *new_code, const uint16_t length) {
  memcpy(Tcl112_->raw, new_code, MIN(length, (uint16_t)kTcl112AcStateLength));
}

tcl_ac_remote_model_t tcl112AcGetModel(Tcl112Protocol *Tcl112_) {
  return tcl112AcIsTcl(Tcl112_->raw) ? TAC09CHSD : GZ055BE1;
}

void tcl112AcSetModel(Tcl112Protocol *Tcl112_, const tcl_ac_remote_model_t model) {
  Tcl112_->isTcl = (model != GZ055BE1);
}

void tcl112AcOn(Tcl112Protocol *Tcl112_)  { tcl112AcSetPower(Tcl112_, true); }
void tcl112AcOff(Tcl112Protocol *Tcl112_) { tcl112AcSetPower(Tcl112_, false); }

void tcl112AcSetPower(Tcl112Protocol *Tcl112_, const bool on) { Tcl112_->Power = on; }
bool tcl112AcGetPower(Tcl112Protocol *Tcl112_)                { return Tcl112_->Power; }

uint8_t tcl112AcGetMode(Tcl112Protocol *Tcl112_) { return Tcl112_->Mode; }

void tcl112AcSetMode(Tcl112Protocol *Tcl112_, const uint8_t mode) {
  switch (mode) {
    case kTcl112AcFan:
      tcl112AcSetFan(Tcl112_, kTcl112AcFanHigh);
      __attribute__((fallthrough));
    case kTcl112AcAuto:
    case kTcl112AcCool:
    case kTcl112AcHeat:
    case kTcl112AcDry:
      Tcl112_->Mode = mode;
      break;
    default:
      Tcl112_->Mode = kTcl112AcAuto;
  }
}

void tcl112AcSetTemp(Tcl112Protocol *Tcl112_, const float celsius) {
  float safecelsius = MAX(celsius, kTcl112AcTempMin);
  safecelsius = MIN(safecelsius, kTcl112AcTempMax);

  uint8_t nrHalfDegrees = (uint8_t)(safecelsius * 2);
  Tcl112_->HalfDegree = nrHalfDegrees & 1;
  Tcl112_->Temp = (uint8_t)((uint8_t)kTcl112AcTempMax - nrHalfDegrees / 2);
}

float tcl112AcGetTemp(Tcl112Protocol *Tcl112_) {
  float result = (float)kTcl112AcTempMax - (float)Tcl112_->Temp;
  if (Tcl112_->HalfDegree) {
      result += 0.5f;
  }
  return result;
}

void tcl112AcSetFan(Tcl112Protocol *Tcl112_, const uint8_t speed) {
  switch (speed) {
    case kTcl112AcFanAuto:
    case kTcl112AcFanMin:
    case kTcl112AcFanLow:
    case kTcl112AcFanMed:
    case kTcl112AcFanHigh:
      Tcl112_->Fan = speed;
      break;
    default:
      Tcl112_->Fan = kTcl112AcFanAuto;
  }
}

uint8_t tcl112AcGetFan(Tcl112Protocol *Tcl112_) { return Tcl112_->Fan; }

void tcl112AcSetEcono(Tcl112Protocol *Tcl112_, const bool on) { Tcl112_->Econo = on; }
bool tcl112AcGetEcono(Tcl112Protocol *Tcl112_)                { return Tcl112_->Econo; }

void tcl112AcSetHealth(Tcl112Protocol *Tcl112_, const bool on) { Tcl112_->Health = on; }
bool tcl112AcGetHealth(Tcl112Protocol *Tcl112_)                { return Tcl112_->Health; }

void tcl112AcSetLight(Tcl112Protocol *Tcl112_, const bool on) { Tcl112_->Light = !on; }
bool tcl112AcGetLight(Tcl112Protocol *Tcl112_)                { return !Tcl112_->Light; }

void tcl112AcSetSwingHorizontal(Tcl112Protocol *Tcl112_, const bool on) { Tcl112_->SwingH = on; }
bool tcl112AcGetSwingHorizontal(Tcl112Protocol *Tcl112_)                { return Tcl112_->SwingH; }

void tcl112AcSetSwingVertical(Tcl112Protocol *Tcl112_, const uint8_t setting) {
  switch (setting) {
    case kTcl112AcSwingVOff:
    case kTcl112AcSwingVHighest:
    case kTcl112AcSwingVHigh:
    case kTcl112AcSwingVMiddle:
    case kTcl112AcSwingVLow:
    case kTcl112AcSwingVLowest:
    case kTcl112AcSwingVOn:
      Tcl112_->SwingV = setting;
  }
}

uint8_t tcl112AcGetSwingVertical(Tcl112Protocol *Tcl112_) { return Tcl112_->SwingV; }

void tcl112AcSetTurbo(Tcl112Protocol *Tcl112_, const bool on) {
  Tcl112_->Turbo = on;
  if (on) {
    Tcl112_->Fan = kTcl112AcFanHigh;
    Tcl112_->SwingV = kTcl112AcSwingVOn;
  }
}
bool tcl112AcGetTurbo(Tcl112Protocol *Tcl112_) { return Tcl112_->Turbo; }

void tcl112AcSetQuiet(Tcl112Protocol *Tcl112_, const bool on) {
  Tcl112_->quiet_explictly_set = true;
  Tcl112_->quiet = on;
  if (Tcl112_->MsgType == kTcl112AcSpecial) {
      Tcl112_->Quiet = on;
  }
}

bool tcl112AcGetQuiet(Tcl112Protocol *Tcl112_, const bool def) {
  if (Tcl112_->MsgType == kTcl112AcSpecial) {
    return Tcl112_->Quiet;
  }
  else {
    return Tcl112_->quiet_explictly_set ? Tcl112_->quiet : def;
  }
}

uint16_t tcl112AcGetOnTimer(Tcl112Protocol *Tcl112_) {
  return Tcl112_->OnTimer * kTcl112AcTimerResolution;
}

void tcl112AcSetOnTimer(Tcl112Protocol *Tcl112_, const uint16_t mins) {
  Tcl112_->OnTimer = MIN(mins, (uint16_t)kTcl112AcTimerMax) /
                    kTcl112AcTimerResolution;
  Tcl112_->OnTimerEnabled = Tcl112_->OnTimer > 0;
  Tcl112_->TimerIndicator = Tcl112_->OnTimerEnabled || Tcl112_->OffTimerEnabled;
}

uint16_t tcl112AcGetOffTimer(Tcl112Protocol *Tcl112_) {
  return Tcl112_->OffTimer * kTcl112AcTimerResolution;
}

void tcl112AcSetOffTimer(Tcl112Protocol *Tcl112_, const uint16_t mins) {
  Tcl112_->OffTimer = MIN(mins, (uint16_t)kTcl112AcTimerMax) /
                     kTcl112AcTimerResolution;
  Tcl112_->OffTimerEnabled = Tcl112_->OffTimer > 0;
  Tcl112_->TimerIndicator = Tcl112_->OnTimerEnabled || Tcl112_->OffTimerEnabled;
}

uint8_t tcl112AcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kTcl112AcCool;
    case kHeatOpMode: return kTcl112AcHeat;
    case kDryOpMode:  return kTcl112AcDry;
    case kFanOpMode:  return kTcl112AcFan;
    default:          return kTcl112AcAuto;
  }
}

uint8_t tcl112AcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kTcl112AcFanMin;
    case kLowFanSpeed:    return kTcl112AcFanLow;
    case kMediumFanSpeed: return kTcl112AcFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kTcl112AcFanHigh;
    default:              return kTcl112AcFanAuto;
  }
}

opmode_t tcl112AcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTcl112AcCool: return kCoolOpMode;
    case kTcl112AcHeat: return kHeatOpMode;
    case kTcl112AcDry:  return kDryOpMode;
    case kTcl112AcFan:  return kFanOpMode;
    default:            return kAutoOpMode;
  }
}

uint8_t tcl112AcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kOffSwingV:     return kTcl112AcSwingVOff;
    case kHighestSwingV: return kTcl112AcSwingVHighest;
    case kHighSwingV:    return kTcl112AcSwingVHigh;
    case kMiddleSwingV:  return kTcl112AcSwingVMiddle;
    case kLowSwingV:     return kTcl112AcSwingVLow;
    case kLowestSwingV:  return kTcl112AcSwingVLowest;
    default:             return kTcl112AcSwingVOn;
  }
}

fanspeed_t tcl112AcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kTcl112AcFanHigh: return kMaxFanSpeed;
    case kTcl112AcFanMed:  return kMediumFanSpeed;
    case kTcl112AcFanLow:  return kLowFanSpeed;
    case kTcl112AcFanMin:  return kMinFanSpeed;
    default:               return kAutoFanSpeed;
  }
}

swingv_t tcl112AcToCommonSwingV(const uint8_t setting) {
  switch (setting) {
    case kTcl112AcSwingVOff: return kOffSwingV;
    default:                 return kAutoSwingV;
  }
}

state_t tcl112AcToCommon(Tcl112Protocol *Tcl112_, const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
      result = *prev;
  }
  result.protocol = TCL112AC;
  result.model = tcl112AcGetModel(Tcl112_);
  result.quiet = tcl112AcGetQuiet(Tcl112_, result.quiet);
  if (Tcl112_->MsgType == kTcl112AcNormal) {
    result.power = Tcl112_->Power;
    result.mode = tcl112AcToCommonMode(Tcl112_->Mode);
    result.celsius = true;
    result.degrees = tcl112AcGetTemp(Tcl112_);
    result.fanspeed = tcl112AcToCommonFanSpeed(Tcl112_->Fan);
    result.swingv = tcl112AcToCommonSwingV(Tcl112_->SwingV);
    result.swingh = Tcl112_->SwingH ? kAutoSwingH : kOffSwingH;
    result.turbo = Tcl112_->Turbo;
    result.filter = Tcl112_->Health;
    result.econo = Tcl112_->Econo;
    result.light = tcl112AcGetLight(Tcl112_);
  }
  result.clean = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void tcl112AcToString(Tcl112Protocol *Tcl112_, char *buf, size_t cap) {
  tcl_ac_remote_model_t model = tcl112AcGetModel(Tcl112_);
  addModelToString(buf, cap, TCL112AC, (int16_t)model, false);
  addIntToString(buf, cap, Tcl112_->MsgType, kTypeStr, true);
  switch (Tcl112_->MsgType) {
    case kTcl112AcNormal:
      addBoolToString(buf, cap, Tcl112_->Power, kPowerStr, true);
      addModeToString(buf, cap, Tcl112_->Mode, kTcl112AcAuto, kTcl112AcCool,
                      kTcl112AcHeat, kTcl112AcDry, kTcl112AcFan);
      addTempFloatToString(buf, cap, tcl112AcGetTemp(Tcl112_), true, true);
      addFanToString(buf, cap, Tcl112_->Fan, kTcl112AcFanHigh, kTcl112AcFanLow,
                     kTcl112AcFanAuto, kTcl112AcFanMin, kTcl112AcFanMed,
                     kTcl112AcFanHigh);
      addSwingVToString(buf, cap, Tcl112_->SwingV,
                        kTcl112AcSwingVOn,
                        kTcl112AcSwingVHighest,
                        kTcl112AcSwingVHigh,
                        0xFF,
                        kTcl112AcSwingVMiddle,
                        0xFF,
                        kTcl112AcSwingVLow,
                        kTcl112AcSwingVLowest,
                        kTcl112AcSwingVOff,
                        kTcl112AcSwingVOn,
                        0xFF, 0xFF);
      if (model != GZ055BE1) {
        addBoolToString(buf, cap, Tcl112_->SwingH, kSwingHStr, true);
        addBoolToString(buf, cap, Tcl112_->Econo, kEconoStr, true);
        addBoolToString(buf, cap, Tcl112_->Health, kHealthStr, true);
        addBoolToString(buf, cap, Tcl112_->Turbo, kTurboStr, true);
        addBoolToString(buf, cap, tcl112AcGetLight(Tcl112_), kLightStr, true);
      }
      if (Tcl112_->OnTimerEnabled) {
        addLabeledString(buf, cap, "", kOnTimerStr, true);
        minsToString(buf, cap, tcl112AcGetOnTimer(Tcl112_));
      } else {
        addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
      }
      if (Tcl112_->OffTimerEnabled) {
        addLabeledString(buf, cap, "", kOffTimerStr, true);
        minsToString(buf, cap, tcl112AcGetOffTimer(Tcl112_));
      } else {
        addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
      }
      break;
    case kTcl112AcSpecial:
      addBoolToString(buf, cap, Tcl112_->Quiet, kQuietStr, true);
      break;
  }
}
