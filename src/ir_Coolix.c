// Copyright bakrus
// Copyright 2017,2019 David Conran
#include "ir_Coolix.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

const uint8_t kCoolixTempMap[kCoolixTempRange] = {
    0b0000,
    0b0001,
    0b0011,
    0b0010,
    0b0110,
    0b0111,
    0b0101,
    0b0100,
    0b1100,
    0b1101,
    0b1001,
    0b1000,
    0b1010,
    0b1011
};

#define kCoolixTick            276
#define kCoolixBitMarkTicks    2
#define kCoolixBitMark         (kCoolixBitMarkTicks * kCoolixTick)
#define kCoolixOneSpaceTicks   6
#define kCoolixOneSpace        (kCoolixOneSpaceTicks * kCoolixTick)
#define kCoolixZeroSpaceTicks  2
#define kCoolixZeroSpace       (kCoolixZeroSpaceTicks * kCoolixTick)
#define kCoolixHdrMarkTicks    17
#define kCoolixHdrMark         (kCoolixHdrMarkTicks * kCoolixTick)
#define kCoolixHdrSpaceTicks   16
#define kCoolixHdrSpace        (kCoolixHdrSpaceTicks * kCoolixTick)
#define kCoolixMinGapTicks     (kCoolixHdrMarkTicks + kCoolixZeroSpaceTicks)
#define kCoolixMinGap          (kCoolixMinGapTicks * kCoolixTick)
#define kCoolixExtraTolerance  5

void sendCOOLIX(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (nbits % 8 != 0) {
      return;
  }

  enableIROut(sctx, 38, 50);
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kCoolixHdrMark, kCoolixHdrSpace);

  for (uint16_t i = 8; i <= nbits; i += 8) {
    uint8_t segment = (data >> (nbits - i)) & 0xFF;
    sendData(sctx, kCoolixBitMark, kCoolixOneSpace, kCoolixBitMark,
             kCoolixZeroSpace, segment, 8, true);
    sendData(sctx, kCoolixBitMark, kCoolixOneSpace, kCoolixBitMark,
             kCoolixZeroSpace, segment ^ 0xFF, 8, true);
  }

  add_ir_single_mark(sctx, kCoolixBitMark, kCoolixMinGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeCOOLIX(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * 2 * nbits + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kCoolixBits) {
      return false;
  }
  if (nbits % 8 != 0) {
      return false;
  }
  if (nbits > 64) {
      return false;
  }

  uint64_t data = 0;
  uint64_t inverted = 0;

  if (!matchMark(results->rawbuf[offset++], kCoolixHdrMark,
                 kTolerance + kCoolixExtraTolerance, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kCoolixHdrSpace,
                  kTolerance + kCoolixExtraTolerance, kMarkExcess)) {
      return false;
  }

  for (uint16_t i = 0; i < nbits * 2; i += 8) {
    const bool flip = (i / 8) % 2;
    uint64_t result = 0;
    const uint16_t used = matchGeneric64(results->rawbuf + offset, &result,
                                         results->rawlen - offset, 8,
                                         0, 0,
                                         kCoolixBitMark, kCoolixOneSpace,
                                         kCoolixBitMark, kCoolixZeroSpace,
                                         0, 0, false,
                                         kTolerance + kCoolixExtraTolerance,
                                         0, true);
    if (!used) {
        return false;
    }
    offset += used;
    if (flip) {
      inverted <<= 8;
      inverted |= result;
    } else {
      data <<= 8;
      data |= result;
    }
  }

  if (!matchMark(results->rawbuf[offset++], kCoolixBitMark,
                 kTolerance + kCoolixExtraTolerance, kMarkExcess)) {
      return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kCoolixMinGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  uint64_t orig = data;
  if (strict) {
    for (uint16_t i = 0; i < nbits; i += 8, data >>= 8, inverted >>= 8) {
      if ((data & 0xFF) != ((inverted & 0xFF) ^ 0xFF)) {
          return false;
      }
    }
  }

  results->decode_type = COOLIX;
  results->bits = nbits;
  results->value = orig;
  results->address = 0;
  results->command = 0;
  return true;
}

void sendCoolix48(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kCoolixHdrMark, kCoolixHdrSpace,
                kCoolixBitMark, kCoolixOneSpace,
                kCoolixBitMark, kCoolixZeroSpace,
                kCoolixBitMark, kCoolixMinGap, 0,
                data, nbits, 38, true, 0, 33);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeCoolix48(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (strict && nbits != kCoolix48Bits) {
      return false;
  }

  if (!matchGeneric64(results->rawbuf + offset, &(results->value),
                    results->rawlen - offset, nbits,
                    kCoolixHdrMark, kCoolixHdrSpace,
                    kCoolixBitMark, kCoolixOneSpace,
                    kCoolixBitMark, kCoolixZeroSpace,
                    kCoolixBitMark, kCoolixMinGap, true,
                    kTolerance + kCoolixExtraTolerance, 0, true)) {
    return false;
  }

  results->decode_type = COOLIX48;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}

bool coolixIsSpecialState(CoolixProtocol *Coolix_) {
  switch (Coolix_->raw) {
    case kCoolixClean:
    case kCoolixLed:
    case kCoolixOff:
    case kCoolixSwing:
    case kCoolixSwingV:
    case kCoolixSleep:
    case kCoolixTurbo: return true;
    default: return false;
  }
}

bool coolixHandleSpecialState(CoolixProtocol *Coolix_,
                                     const uint32_t data) {
  switch (data) {
    case kCoolixClean: Coolix_->cleanFlag = !Coolix_->cleanFlag; break;
    case kCoolixLed:   Coolix_->ledFlag   = !Coolix_->ledFlag;   break;
    case kCoolixOff:   Coolix_->powerFlag = false;               break;
    case kCoolixSwing: Coolix_->swingFlag = !Coolix_->swingFlag; break;
    case kCoolixSleep: Coolix_->sleepFlag = !Coolix_->sleepFlag; break;
    case kCoolixTurbo: Coolix_->turboFlag = !Coolix_->turboFlag; break;
    default: return false;
  }
  return true;
}

void coolixUpdateAndSaveState(CoolixProtocol *Coolix_,
                                     const uint32_t raw_state) {
  if (!coolixIsSpecialState(Coolix_)) {
      Coolix_->saved_raw = Coolix_->raw;
  }
  Coolix_->raw = raw_state;
}

void coolixRecoverSavedState(CoolixProtocol *Coolix_) {
  if (coolixIsSpecialState(Coolix_)) {
      Coolix_->raw = Coolix_->saved_raw;
  }
  if (coolixIsSpecialState(Coolix_)) {
      coolixStateReset(Coolix_);
  }
}

void coolixSetTempRaw(CoolixProtocol *Coolix_, const uint8_t code) {
  Coolix_->Temp = code;
}
uint8_t coolixGetTempRaw(CoolixProtocol *Coolix_) {
  return Coolix_->Temp;
}
void coolixSetSensorTempRaw(CoolixProtocol *Coolix_,
                                   const uint8_t code) {
  Coolix_->SensorTemp = code;
}

void coolixSetZoneFollow(CoolixProtocol *Coolix_, const bool on) {
  Coolix_->ZoneFollow1 = on;
  Coolix_->ZoneFollow2 = on;
  coolixSetFan(Coolix_, on ? kCoolixFanZoneFollow : Coolix_->savedFan, true);
}

void IRCoolixAc(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
}

void coolixStateReset(CoolixProtocol *Coolix_) {
  coolixSetRaw(Coolix_, kCoolixDefaultState);
  Coolix_->savedFan = coolixGetFan(Coolix_);
  coolixClearSensorTemp(Coolix_);
  Coolix_->powerFlag = false;
  Coolix_->turboFlag = false;
  Coolix_->ledFlag = false;
  Coolix_->cleanFlag = false;
  Coolix_->sleepFlag = false;
  Coolix_->swingFlag = false;
}

void coolixBegin(void) { return; }

void coolixSend(ir_send_ctx_t *sctx, CoolixProtocol *Coolix_, const uint16_t repeat) {
  uint16_t r = repeat - (coolixGetSwingVStep(Coolix_) && repeat > 0) ? 1 : 0;
  sendCOOLIX(sctx, coolixGetRaw(Coolix_), kCoolixBits, r);
  coolixRecoverSavedState(Coolix_);
}

uint32_t coolixGetRaw(CoolixProtocol *Coolix_) { return Coolix_->raw; }

void coolixSetRaw(CoolixProtocol *Coolix_, const uint32_t new_code) {
  Coolix_->powerFlag = true;
  if (!coolixHandleSpecialState(Coolix_, new_code)) {
    if (new_code == kCoolixCmdFan) {
      coolixSetMode(Coolix_, kCoolixFan);
      return;
    }
  }
  Coolix_->raw = new_code;
}

void coolixSetTemp(CoolixProtocol *Coolix_, const uint8_t desired) {
  uint8_t temp = MIN(desired, kCoolixTempMax);
  temp = MAX(temp, kCoolixTempMin);
  coolixSetTempRaw(Coolix_, kCoolixTempMap[temp - kCoolixTempMin]);
}

uint8_t coolixGetTemp(CoolixProtocol *Coolix_) {
  const uint8_t code = coolixGetTempRaw(Coolix_);
  for (uint8_t i = 0; i < kCoolixTempRange; i++) {
    if (kCoolixTempMap[i] == code) {
        return kCoolixTempMin + i;
    }
  }
  return kCoolixTempMax;
}

void coolixSetSensorTemp(CoolixProtocol *Coolix_, const uint8_t temp) {
  coolixSetSensorTempRaw(Coolix_, MIN(temp, kCoolixSensorTempMax));
  coolixSetZoneFollow(Coolix_, true);
}

uint8_t coolixGetSensorTemp(CoolixProtocol *Coolix_) {
  return Coolix_->SensorTemp;
}

bool coolixGetPower(CoolixProtocol *Coolix_) {
  return Coolix_->powerFlag;
}

void coolixSetPower(CoolixProtocol *Coolix_, const bool on) {
  if (!on) {
    coolixUpdateAndSaveState(Coolix_, kCoolixOff);
  }
  else if (!Coolix_->powerFlag) {
    coolixRecoverSavedState(Coolix_);
  }
  Coolix_->powerFlag = on;
}

void coolixOn(CoolixProtocol *Coolix_) { coolixSetPower(Coolix_, true); }
void coolixOff(CoolixProtocol *Coolix_) { coolixSetPower(Coolix_, false); }

bool coolixGetSwing(CoolixProtocol *Coolix_) {
  return Coolix_->swingFlag;
}
void coolixSetSwing(CoolixProtocol *Coolix_) {
  coolixUpdateAndSaveState(Coolix_, kCoolixSwing);
  Coolix_->swingFlag = !Coolix_->swingFlag;
}

bool coolixGetSwingVStep(CoolixProtocol *Coolix_) {
  return Coolix_->raw == kCoolixSwingV;
}
void coolixSetSwingVStep(CoolixProtocol *Coolix_) {
  coolixUpdateAndSaveState(Coolix_, kCoolixSwingV);
}

bool coolixGetSleep(CoolixProtocol *Coolix_) {
  return Coolix_->sleepFlag;
}
void coolixSetSleep(CoolixProtocol *Coolix_) {
  coolixUpdateAndSaveState(Coolix_, kCoolixSleep);
  Coolix_->sleepFlag = !Coolix_->sleepFlag;
}

bool coolixGetTurbo(CoolixProtocol *Coolix_) {
  return Coolix_->turboFlag;
}
void coolixSetTurbo(CoolixProtocol *Coolix_) {
  coolixUpdateAndSaveState(Coolix_, kCoolixTurbo);
  Coolix_->turboFlag = !Coolix_->turboFlag;
}

bool coolixGetLed(CoolixProtocol *Coolix_) {
  return Coolix_->ledFlag;
}
void coolixSetLed(CoolixProtocol *Coolix_) {
  coolixUpdateAndSaveState(Coolix_, kCoolixLed);
  Coolix_->ledFlag = !Coolix_->ledFlag;
}

bool coolixGetClean(CoolixProtocol *Coolix_) {
  return Coolix_->cleanFlag;
}
void coolixSetClean(CoolixProtocol *Coolix_) {
  coolixUpdateAndSaveState(Coolix_, kCoolixClean);
  Coolix_->cleanFlag = !Coolix_->cleanFlag;
}

bool coolixGetZoneFollow(CoolixProtocol *Coolix_) {
  return Coolix_->ZoneFollow1 && Coolix_->ZoneFollow2;
}

void coolixClearSensorTemp(CoolixProtocol *Coolix_) {
  coolixSetZoneFollow(Coolix_, false);
  coolixSetSensorTempRaw(Coolix_, kCoolixSensorTempIgnoreCode);
}

void coolixSetMode(CoolixProtocol *Coolix_, const uint8_t mode) {
  uint32_t actualmode = mode;
  switch (actualmode) {
    case kCoolixAuto:
    case kCoolixDry:
      coolixSetFan(Coolix_, kCoolixFanAuto0, false);
      break;
    case kCoolixCool:
    case kCoolixHeat:
    case kCoolixFan:
      coolixSetFan(Coolix_, kCoolixFanAuto, false);
      break;
    default:
      coolixSetMode(Coolix_, kCoolixAuto);
      coolixSetFan(Coolix_, kCoolixFanAuto0, false);
      return;
  }
  coolixSetTemp(Coolix_, coolixGetTemp(Coolix_));
  if (mode == kCoolixFan) {
    actualmode = kCoolixDry;
    coolixSetTempRaw(Coolix_, kCoolixFanTempCode);
  }
  Coolix_->Mode = actualmode;
}

uint8_t coolixGetMode(CoolixProtocol *Coolix_) {
  const uint8_t mode = Coolix_->Mode;
  if (mode == kCoolixDry) {
    if (coolixGetTempRaw(Coolix_) == kCoolixFanTempCode) {
        return kCoolixFan;
    }
  }
  return mode;
}

uint8_t coolixGetFan(CoolixProtocol *Coolix_) { return Coolix_->Fan; }

void coolixSetFan(CoolixProtocol *Coolix_, const uint8_t speed,
                  const bool modecheck) {
  uint8_t newspeed = speed;
  switch (speed) {
    case kCoolixFanAuto:
      if (modecheck) {
        switch (coolixGetMode(Coolix_)) {
          case kCoolixAuto:
          case kCoolixDry:
            newspeed = kCoolixFanAuto0;
            break;
        }
      }
      break;
    case kCoolixFanAuto0:
      if (modecheck) {
        switch (coolixGetMode(Coolix_)) {
          case kCoolixAuto:
          case kCoolixDry: break;
          default: newspeed = kCoolixFanAuto;
        }
      }
      break;
    case kCoolixFanMin:
    case kCoolixFanMed:
    case kCoolixFanMax:
    case kCoolixFanZoneFollow:
    case kCoolixFanFixed:
      break;
    default:
      newspeed = kCoolixFanAuto;
      break;
  }
  Coolix_->savedFan = (Coolix_->Fan == kCoolixFanZoneFollow) ? Coolix_->savedFan
                                                              : Coolix_->Fan;
  Coolix_->Fan = newspeed;
}

uint8_t coolixConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kCoolixCool;
    case kHeatOpMode: return kCoolixHeat;
    case kDryOpMode:  return kCoolixDry;
    case kFanOpMode:  return kCoolixFan;
    default:          return kCoolixAuto;
  }
}

uint8_t coolixConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kCoolixFanMin;
    case kMediumFanSpeed: return kCoolixFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kCoolixFanMax;
    default:              return kCoolixFanAuto;
  }
}

opmode_t coolixToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kCoolixCool: return kCoolOpMode;
    case kCoolixHeat: return kHeatOpMode;
    case kCoolixDry:  return kDryOpMode;
    case kCoolixFan:  return kFanOpMode;
    default:          return kAutoOpMode;
  }
}

fanspeed_t coolixToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kCoolixFanMax: return kMaxFanSpeed;
    case kCoolixFanMed: return kMediumFanSpeed;
    case kCoolixFanMin: return kMinFanSpeed;
    default:            return kAutoFanSpeed;
  }
}

state_t coolixToCommon(CoolixProtocol *Coolix_, const state_t *prev) {
  state_t result = {};
  if (prev != NULL) {
    result = *prev;
  } else {
    result.swingv = kOffSwingV;
    result.turbo = false;
    result.clean = false;
    result.light = false;
    result.sleep = -1;
  }
  result.model = -1;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.econo = false;
  result.filter = false;
  result.beep = false;
  result.clock = -1;

  result.protocol = COOLIX;
  result.celsius = true;
  result.power = coolixGetPower(Coolix_);
  if (!result.power) {
      return result;
  }
  if (coolixGetSwing(Coolix_)) {
    result.swingv = (result.swingv != kOffSwingV) ? kOffSwingV : kAutoSwingV;
    return result;
  } else if (coolixGetTurbo(Coolix_)) {
    result.turbo = !result.turbo;
    return result;
  } else if (coolixGetLed(Coolix_)) {
    result.light = !result.light;
    return result;
  } else if (coolixGetClean(Coolix_)) {
    result.clean = !result.clean;
    return result;
  } else if (coolixGetSleep(Coolix_)) {
    result.sleep = result.sleep >= 0 ? -1 : 0;
    return result;
  }
  result.mode = coolixToCommonMode(coolixGetMode(Coolix_));
  result.degrees = coolixGetTemp(Coolix_);
  result.fanspeed = coolixToCommonFanSpeed(coolixGetFan(Coolix_));
  return result;
}

void coolixToString(CoolixProtocol *Coolix_, char *buf, size_t cap) {
  addBoolToString(buf, cap, coolixGetPower(Coolix_), kPowerStr, false);
  if (!coolixGetPower(Coolix_)) {
      return;
  }
  addModeToString(buf, cap, coolixGetMode(Coolix_), kCoolixAuto, kCoolixCool,
                  kCoolixHeat, kCoolixDry, kCoolixFan);
  addIntToString(buf, cap, coolixGetFan(Coolix_), kFanStr, true);
  if (coolixGetMode(Coolix_) != kCoolixFan) {
    addTempToString(buf, cap, coolixGetTemp(Coolix_), true, true);
  }
  addBoolToString(buf, cap, coolixGetZoneFollow(Coolix_), kZoneFollowStr, true);
}
