// Copyright 2018 David Conran

#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Whirlpool.h"
#include "irtext.h"

#define kWhirlpoolAcHdrMark    8950
#define kWhirlpoolAcHdrSpace   4484
#define kWhirlpoolAcBitMark    597
#define kWhirlpoolAcOneSpace   1649
#define kWhirlpoolAcZeroSpace  533
#define kWhirlpoolAcGap        7920
#define kWhirlpoolAcMinGap     kDefaultMessageGap
#define kWhirlpoolAcSections   3

void sendWhirlpoolAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                     const uint16_t repeat) {
  if (nbytes < kWhirlpoolAcStateLength) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kWhirlpoolAcHdrMark, kWhirlpoolAcHdrSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcOneSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcZeroSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcGap,
               data, 6, 38, false, 0, 50);

  sendGeneric8(sctx, 0, 0,
               kWhirlpoolAcBitMark, kWhirlpoolAcOneSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcZeroSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcGap,
               data + 6, 8, 38, false, 0, 50);

  sendGeneric8(sctx, 0, 0,
               kWhirlpoolAcBitMark, kWhirlpoolAcOneSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcZeroSpace,
               kWhirlpoolAcBitMark, kWhirlpoolAcMinGap,
               data + 14, 7, 38, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeWhirlpoolAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + 4 + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kWhirlpoolAcBits) {
      return false;
  }

  const uint8_t sectionSize[kWhirlpoolAcSections] = {6, 8, 7};

  if (!matchMark(results->rawbuf[offset++], kWhirlpoolAcHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kWhirlpoolAcHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  uint16_t pos = 0;
  for (uint8_t section = 0; section < kWhirlpoolAcSections; section++) {
    uint16_t used;
    used = matchGeneric8(results->rawbuf + offset, results->state + pos,
                       results->rawlen - offset, sectionSize[section] * 8,
                       0, 0,
                       kWhirlpoolAcBitMark, kWhirlpoolAcOneSpace,
                       kWhirlpoolAcBitMark, kWhirlpoolAcZeroSpace,
                       kWhirlpoolAcBitMark, kWhirlpoolAcGap,
                       section >= kWhirlpoolAcSections - 1,
                       kUseDefTol, kMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += sectionSize[section];
  }

  if (strict) {
    if (pos * 8 != nbits) {
        return false;
    }

  }

  results->decode_type = WHIRLPOOL_AC;
  results->bits = nbits;
  return true;
}

int8_t whirlpoolAcGetTempOffset(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAc_setTemp(WhirlpoolProtocol *Whirlpool_,
                                const uint8_t temp, const bool remember);
void whirlpoolAc_setMode(WhirlpoolProtocol *Whirlpool_,
                                const uint8_t mode);
void whirlpoolAcChecksum(WhirlpoolProtocol *Whirlpool_,
                                const uint16_t length);

bool whirlpoolAcValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length > kWhirlpoolAcChecksumByte1 &&
      state[kWhirlpoolAcChecksumByte1] !=
          xorBytes(state + 2, kWhirlpoolAcChecksumByte1 - 1 - 2, 0)) {
    return false;
  }
  if (length > kWhirlpoolAcChecksumByte2 &&
      state[kWhirlpoolAcChecksumByte2] !=
          xorBytes(state + kWhirlpoolAcChecksumByte1 + 1,
                   kWhirlpoolAcChecksumByte2 - kWhirlpoolAcChecksumByte1 - 1,
                   0)) {
    return false;
  }
  return true;
}

void whirlpoolAcChecksum(WhirlpoolProtocol *Whirlpool_,
                                const uint16_t length) {
  if (length >= kWhirlpoolAcChecksumByte1) {
    Whirlpool_->Sum1 = xorBytes(Whirlpool_->raw + 2,
                                kWhirlpoolAcChecksumByte1 - 1 - 2, 0);
  }
  if (length >= kWhirlpoolAcChecksumByte2) {
    Whirlpool_->Sum2 = xorBytes(
        Whirlpool_->raw + kWhirlpoolAcChecksumByte1 + 1,
        kWhirlpoolAcChecksumByte2 - kWhirlpoolAcChecksumByte1 - 1, 0);
  }
}

void whirlpoolAcStateReset(WhirlpoolProtocol *Whirlpool_) {
  for (uint8_t i = 2; i < kWhirlpoolAcStateLength; i++) {
    Whirlpool_->raw[i] = 0x0;
  }
  Whirlpool_->raw[0] = 0x83;
  Whirlpool_->raw[1] = 0x06;
  Whirlpool_->raw[6] = 0x80;
  whirlpoolAc_setTemp(Whirlpool_, kWhirlpoolAcAutoTemp, true);
}

void whirlpoolAcBegin(void) {  }

void whirlpoolAcSend(ir_send_ctx_t *sctx, WhirlpoolProtocol *Whirlpool_, const uint16_t repeat,
                     const bool calcchecksum) {
  uint8_t tmp[kWhirlpoolAcStateLength];
  whirlpoolAcGetRaw(Whirlpool_, calcchecksum, tmp);
  sendWhirlpoolAC(sctx, tmp,
                  kWhirlpoolAcStateLength, repeat);
}

void whirlpoolAcGetRaw(WhirlpoolProtocol *Whirlpool_,
                       const bool calcchecksum, uint8_t *output) {
  if (calcchecksum) {
      whirlpoolAcChecksum(Whirlpool_, kWhirlpoolAcStateLength);
  }
  memcpy(output, Whirlpool_->raw, kWhirlpoolAcStateLength);
}

void whirlpoolAcSetRaw(WhirlpoolProtocol *Whirlpool_,
                       const uint8_t new_code[], const uint16_t length) {
  memcpy(Whirlpool_->raw, new_code,
         MIN(length, (uint16_t)kWhirlpoolAcStateLength));
}

whirlpool_ac_remote_model_t whirlpoolAcGetModel(WhirlpoolProtocol *Whirlpool_) {
  if (Whirlpool_->J191) {
    return DG11J191;
  }
  else {
    return DG11J13A;
  }
}

void whirlpoolAcSetModel(WhirlpoolProtocol *Whirlpool_,
                         const whirlpool_ac_remote_model_t model) {
  switch (model) {
    case DG11J191:
      Whirlpool_->J191 = true;
      break;
    case DG11J13A:
    default:
      Whirlpool_->J191 = false;
  }
  whirlpoolAc_setTemp(Whirlpool_, Whirlpool_->desiredtemp, true);
}

int8_t whirlpoolAcGetTempOffset(WhirlpoolProtocol *Whirlpool_) {
  switch (whirlpoolAcGetModel(Whirlpool_)) {
    case DG11J191: return -2;
    default:       return 0;
  }
}

void whirlpoolAc_setTemp(WhirlpoolProtocol *Whirlpool_,
                                const uint8_t temp, const bool remember) {
  if (remember) {
      Whirlpool_->desiredtemp = temp;
  }
  int8_t offset = whirlpoolAcGetTempOffset(Whirlpool_);
  uint8_t newtemp = MAX((uint8_t)(kWhirlpoolAcMinTemp + offset), temp);
  newtemp = MIN((uint8_t)(kWhirlpoolAcMaxTemp + offset), newtemp);
  Whirlpool_->Temp = newtemp - (kWhirlpoolAcMinTemp + offset);
}

void whirlpoolAcSetTemp(WhirlpoolProtocol *Whirlpool_, const uint8_t temp) {
  whirlpoolAc_setTemp(Whirlpool_, temp, true);
  whirlpoolAcSetSuper(Whirlpool_, false);
  Whirlpool_->Cmd = kWhirlpoolAcCommandTemp;
}

uint8_t whirlpoolAcGetTemp(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Temp + kWhirlpoolAcMinTemp +
         whirlpoolAcGetTempOffset(Whirlpool_);
}

void whirlpoolAc_setMode(WhirlpoolProtocol *Whirlpool_,
                                const uint8_t mode) {
  switch (mode) {
    case kWhirlpoolAcAuto:
      whirlpoolAcSetFan(Whirlpool_, kWhirlpoolAcFanAuto);
      whirlpoolAc_setTemp(Whirlpool_, kWhirlpoolAcAutoTemp, false);
      whirlpoolAcSetSleep(Whirlpool_, false);
      __attribute__((fallthrough));
    case kWhirlpoolAcHeat:
    case kWhirlpoolAcCool:
    case kWhirlpoolAcDry:
    case kWhirlpoolAcFan:
      Whirlpool_->Mode = mode;
      Whirlpool_->Cmd = kWhirlpoolAcCommandMode;
      break;
    default:
      return;
  }
  if (mode == kWhirlpoolAcAuto) {
      Whirlpool_->Cmd = kWhirlpoolAcCommand6thSense;
  }
}

void whirlpoolAcSetMode(WhirlpoolProtocol *Whirlpool_, const uint8_t mode) {
  whirlpoolAcSetSuper(Whirlpool_, false);
  whirlpoolAc_setMode(Whirlpool_, mode);
}

uint8_t whirlpoolAcGetMode(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Mode;
}

void whirlpoolAcSetFan(WhirlpoolProtocol *Whirlpool_, const uint8_t speed) {
  switch (speed) {
    case kWhirlpoolAcFanAuto:
    case kWhirlpoolAcFanLow:
    case kWhirlpoolAcFanMedium:
    case kWhirlpoolAcFanHigh:
      Whirlpool_->Fan = speed;
      whirlpoolAcSetSuper(Whirlpool_, false);
      Whirlpool_->Cmd = kWhirlpoolAcCommandFanSpeed;
      break;
  }
}

uint8_t whirlpoolAcGetFan(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Fan;
}

void whirlpoolAcSetSwing(WhirlpoolProtocol *Whirlpool_, const bool on) {
  Whirlpool_->Swing1 = on;
  Whirlpool_->Swing2 = on;
  Whirlpool_->Cmd = kWhirlpoolAcCommandSwing;
}

bool whirlpoolAcGetSwing(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Swing1 && Whirlpool_->Swing2;
}

void whirlpoolAcSetLight(WhirlpoolProtocol *Whirlpool_, const bool on) {
  Whirlpool_->LightOff = !on;
}
bool whirlpoolAcGetLight(WhirlpoolProtocol *Whirlpool_) {
  return !Whirlpool_->LightOff;
}

void whirlpoolAcSetClock(WhirlpoolProtocol *Whirlpool_,
                         const uint16_t minspastmidnight) {
  Whirlpool_->ClockHours = (minspastmidnight / 60) % 24;
  Whirlpool_->ClockMins = minspastmidnight % 60;
}

uint16_t whirlpoolAcGetClock(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->ClockHours * 60 + Whirlpool_->ClockMins;
}

void whirlpoolAcSetOffTimer(WhirlpoolProtocol *Whirlpool_,
                            const uint16_t minspastmidnight) {
  Whirlpool_->OffHours = (minspastmidnight / 60) % 24;
  Whirlpool_->OffMins = minspastmidnight % 60;
}

uint16_t whirlpoolAcGetOffTimer(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->OffHours * 60 + Whirlpool_->OffMins;
}

bool whirlpoolAcIsOffTimerEnabled(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->OffTimerEnabled;
}

void whirlpoolAcEnableOffTimer(WhirlpoolProtocol *Whirlpool_, const bool on) {
  Whirlpool_->OffTimerEnabled = on;
  Whirlpool_->Cmd = kWhirlpoolAcCommandOffTimer;
}

void whirlpoolAcSetOnTimer(WhirlpoolProtocol *Whirlpool_,
                           const uint16_t minspastmidnight) {
  Whirlpool_->OnHours = (minspastmidnight / 60) % 24;
  Whirlpool_->OnMins = minspastmidnight % 60;
}

uint16_t whirlpoolAcGetOnTimer(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->OnHours * 60 + Whirlpool_->OnMins;
}

bool whirlpoolAcIsOnTimerEnabled(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->OnTimerEnabled;
}

void whirlpoolAcEnableOnTimer(WhirlpoolProtocol *Whirlpool_, const bool on) {
  Whirlpool_->OnTimerEnabled = on;
  Whirlpool_->Cmd = kWhirlpoolAcCommandOnTimer;
}

void whirlpoolAcSetPowerToggle(WhirlpoolProtocol *Whirlpool_, const bool on) {
  Whirlpool_->Power = on;
  whirlpoolAcSetSuper(Whirlpool_, false);
  Whirlpool_->Cmd = kWhirlpoolAcCommandPower;
}

bool whirlpoolAcGetPowerToggle(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Power;
}

uint8_t whirlpoolAcGetCommand(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Cmd;
}

void whirlpoolAcSetSleep(WhirlpoolProtocol *Whirlpool_, const bool on) {
  Whirlpool_->Sleep = on;
  if (on) {
      whirlpoolAcSetFan(Whirlpool_, kWhirlpoolAcFanLow);
  }
  Whirlpool_->Cmd = kWhirlpoolAcCommandSleep;
}

bool whirlpoolAcGetSleep(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Sleep;
}

void whirlpoolAcSetSuper(WhirlpoolProtocol *Whirlpool_, const bool on) {
  if (on) {
    whirlpoolAcSetFan(Whirlpool_, kWhirlpoolAcFanHigh);
    switch (Whirlpool_->Mode) {
      case kWhirlpoolAcHeat:
        whirlpoolAcSetTemp(Whirlpool_,
                           kWhirlpoolAcMaxTemp +
                               whirlpoolAcGetTempOffset(Whirlpool_));
        break;
      case kWhirlpoolAcCool:
      default:
        whirlpoolAcSetTemp(Whirlpool_,
                           kWhirlpoolAcMinTemp +
                               whirlpoolAcGetTempOffset(Whirlpool_));
        whirlpoolAcSetMode(Whirlpool_, kWhirlpoolAcCool);
        break;
    }
    Whirlpool_->Super1 = 1;
    Whirlpool_->Super2 = 1;
  } else {
    Whirlpool_->Super1 = 0;
    Whirlpool_->Super2 = 0;
  }
  Whirlpool_->Cmd = kWhirlpoolAcCommandSuper;
}

bool whirlpoolAcGetSuper(WhirlpoolProtocol *Whirlpool_) {
  return Whirlpool_->Super1 && Whirlpool_->Super2;
}

void whirlpoolAcSetCommand(WhirlpoolProtocol *Whirlpool_, const uint8_t code) {
  Whirlpool_->Cmd = code;
}

uint8_t whirlpoolAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kAutoOpMode: return kWhirlpoolAcAuto;
    case kHeatOpMode: return kWhirlpoolAcHeat;
    case kDryOpMode:  return kWhirlpoolAcDry;
    case kFanOpMode:  return kWhirlpoolAcFan;
    default:          return kWhirlpoolAcCool;
  }
}

uint8_t whirlpoolAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kWhirlpoolAcFanLow;
    case kMediumFanSpeed: return kWhirlpoolAcFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kWhirlpoolAcFanHigh;
    default:              return kWhirlpoolAcFanAuto;
  }
}

opmode_t whirlpoolAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kWhirlpoolAcCool: return kCoolOpMode;
    case kWhirlpoolAcHeat: return kHeatOpMode;
    case kWhirlpoolAcDry:  return kDryOpMode;
    case kWhirlpoolAcFan:  return kFanOpMode;
    default:               return kAutoOpMode;
  }
}

fanspeed_t whirlpoolAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kWhirlpoolAcFanHigh:   return kMaxFanSpeed;
    case kWhirlpoolAcFanMedium: return kMediumFanSpeed;
    case kWhirlpoolAcFanLow:    return kMinFanSpeed;
    default:                    return kAutoFanSpeed;
  }
}

state_t whirlpoolAcToCommon(WhirlpoolProtocol *Whirlpool_,
                            const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
    result = *prev;
  } else {
    result.power = false;
  }
  result.protocol = WHIRLPOOL_AC;
  result.model = whirlpoolAcGetModel(Whirlpool_);
  if (Whirlpool_->Power) {
      result.power = !result.power;
  }
  result.mode = whirlpoolAcToCommonMode(Whirlpool_->Mode);
  result.celsius = true;
  result.degrees = whirlpoolAcGetTemp(Whirlpool_);
  result.fanspeed = whirlpoolAcToCommonFanSpeed(Whirlpool_->Fan);
  result.swingv = whirlpoolAcGetSwing(Whirlpool_) ? kAutoSwingV : kOffSwingV;
  result.turbo = whirlpoolAcGetSuper(Whirlpool_);
  result.light = whirlpoolAcGetLight(Whirlpool_);
  result.sleep = Whirlpool_->Sleep ? 0 : -1;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.filter = false;
  result.econo = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void whirlpoolAcToString(WhirlpoolProtocol *Whirlpool_, char *buf, size_t cap) {
  addModelToString(buf, cap, WHIRLPOOL_AC, whirlpoolAcGetModel(Whirlpool_),
                   false);
  addBoolToString(buf, cap, Whirlpool_->Power, kPowerToggleStr, true);
  addModeToString(buf, cap, Whirlpool_->Mode, kWhirlpoolAcAuto, kWhirlpoolAcCool,
                  kWhirlpoolAcHeat, kWhirlpoolAcDry, kWhirlpoolAcFan);
  addTempToString(buf, cap, whirlpoolAcGetTemp(Whirlpool_), true, true);
  addFanToString(buf, cap, Whirlpool_->Fan, kWhirlpoolAcFanHigh,
                 kWhirlpoolAcFanLow, kWhirlpoolAcFanAuto, kWhirlpoolAcFanAuto,
                 kWhirlpoolAcFanMedium, kWhirlpoolAcFanHigh);
  addBoolToString(buf, cap, whirlpoolAcGetSwing(Whirlpool_), kSwingStr, true);
  addBoolToString(buf, cap, whirlpoolAcGetLight(Whirlpool_), kLightStr, true);
  char tbuf[16];
  tbuf[0] = '\0';
  minsToString(tbuf, sizeof(tbuf), whirlpoolAcGetClock(Whirlpool_));
  addLabeledString(buf, cap, tbuf, kClockStr, true);
  if (Whirlpool_->OnTimerEnabled) {
    char onbuf[16];
    onbuf[0] = '\0';
    minsToString(onbuf, sizeof(onbuf), whirlpoolAcGetOnTimer(Whirlpool_));
    addLabeledString(buf, cap, onbuf, kOnTimerStr, true);
  } else {
    addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
  }
  if (Whirlpool_->OffTimerEnabled) {
    char offbuf[16];
    offbuf[0] = '\0';
    minsToString(offbuf, sizeof(offbuf), whirlpoolAcGetOffTimer(Whirlpool_));
    addLabeledString(buf, cap, offbuf, kOffTimerStr, true);
  } else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
  addBoolToString(buf, cap, Whirlpool_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, whirlpoolAcGetSuper(Whirlpool_), kSuperStr, true);
  addIntToString(buf, cap, Whirlpool_->Cmd, kCommandStr, true);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  const char *cmd_str;
  switch (Whirlpool_->Cmd) {
    case kWhirlpoolAcCommandLight:    cmd_str = kLightStr; break;
    case kWhirlpoolAcCommandPower:    cmd_str = kPowerStr; break;
    case kWhirlpoolAcCommandTemp:     cmd_str = kTempStr; break;
    case kWhirlpoolAcCommandSleep:    cmd_str = kSleepStr; break;
    case kWhirlpoolAcCommandSuper:    cmd_str = kSuperStr; break;
    case kWhirlpoolAcCommandOnTimer:  cmd_str = kOnTimerStr; break;
    case kWhirlpoolAcCommandMode:     cmd_str = kModeStr; break;
    case kWhirlpoolAcCommandSwing:    cmd_str = kSwingStr; break;
    case kWhirlpoolAcCommandIFeel:    cmd_str = kIFeelStr; break;
    case kWhirlpoolAcCommandFanSpeed: cmd_str = kFanStr; break;
    case kWhirlpoolAcCommand6thSense: cmd_str = k6thSenseStr; break;
    case kWhirlpoolAcCommandOffTimer: cmd_str = kOffTimerStr; break;
    default:                          cmd_str = kUnknownStr; break;
  }
  addLabeledString(buf, cap, cmd_str, "", false);
  addLabeledString(buf, cap, ")", "", false);
}
