// Copyright 2020 Chandrashekar Shetty (iamDshetty)
// Copyright 2020 crankyoldgit
// Copyright 2021 siriuslzx
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Transcold.h"
#include "irtext.h"

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#define kTranscoldHdrMark    5944
#define kTranscoldBitMark     555
#define kTranscoldHdrSpace   7563
#define kTranscoldOneSpace   3556
#define kTranscoldZeroSpace  1526

void sendTranscold(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (nbits % 8 != 0) {
      return;
  }
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kTranscoldHdrMark, kTranscoldHdrSpace);

  for (uint16_t i = 8; i <= nbits; i += 8) {
    uint8_t segment = (data >> (nbits - i)) & 0xFF;
    uint16_t both = (uint16_t)(segment << 8) | (uint8_t)(~segment & 0xFF);
    sendData(sctx, kTranscoldBitMark, kTranscoldOneSpace,
             kTranscoldBitMark, kTranscoldZeroSpace, both, 16, true);
  }

  add_ir_single_mark(sctx, kTranscoldBitMark, kTranscoldHdrSpace);
  add_ir_single_mark(sctx, kTranscoldBitMark, kDefaultMessageGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTranscold(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen <= 2 * 2 * nbits + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kTranscoldBits) {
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

  if (!matchMark(results->rawbuf[offset++], kTranscoldHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kTranscoldHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  for (uint16_t i = 0; i < nbits * 2; i++, offset++) {
    bool flip = (i / 8) % 2;
    if (!matchMark(results->rawbuf[offset++], kTranscoldBitMark,
                   kUseDefTol, kMarkExcess)) {
        return false;
    }
    if (matchSpace(results->rawbuf[offset], kTranscoldOneSpace,
                   kUseDefTol, kMarkExcess)) {
      if (flip) {
          inverted = (inverted << 1) | 1;
      } else {
          data     = (data     << 1) | 1;
      }
    } else if (matchSpace(results->rawbuf[offset], kTranscoldZeroSpace,
                          kUseDefTol, kMarkExcess)) {
      if (flip) {
          inverted <<= 1;
      }
      else {
          data     <<= 1;
      }
    } else {
      return false;
    }
  }

  if (!matchMark(results->rawbuf[offset++], kTranscoldBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kTranscoldHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchMark(results->rawbuf[offset++], kTranscoldBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kDefaultMessageGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  if (strict && inverted != invertBits(data, nbits)) {
      return false;
  }

  results->decode_type = TRANSCOLD;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}

bool transcoldAcIsSpecialState(TranscoldProtocol *Transcold_);
bool transcoldAcHandleSpecialState(TranscoldProtocol *Transcold_,
                                          const uint32_t data);

void transcoldAcStateReset(TranscoldProtocol *Transcold_) {
  transcoldAcSetRaw(Transcold_, kTranscoldKnownGoodState);
  Transcold_->special_state = kTranscoldOff;
  Transcold_->swingFlag = false;
  Transcold_->swingHFlag = false;
  Transcold_->swingVFlag = false;
}

void transcoldAcBegin(void) {  }

void transcoldAcSend(ir_send_ctx_t *sctx, TranscoldProtocol *Transcold_, const uint16_t repeat) {
  sendTranscold(sctx, transcoldAcGetRaw(Transcold_), kTranscoldBits, repeat);
  if (transcoldAcIsSpecialState(Transcold_)) {

    Transcold_->special_state = kTranscoldKnownGoodState;
  }
}

uint32_t transcoldAcGetRaw(TranscoldProtocol *Transcold_) {
  if (transcoldAcIsSpecialState(Transcold_)) {
    return Transcold_->special_state;
  }
  return Transcold_->raw;
}

void transcoldAcSetRaw(TranscoldProtocol *Transcold_, const uint32_t new_code) {
  if (transcoldAcHandleSpecialState(Transcold_, new_code)) {
    Transcold_->special_state = new_code;
    Transcold_->raw = kTranscoldKnownGoodState;
  } else {

    Transcold_->raw = new_code;
    Transcold_->special_state = kTranscoldKnownGoodState;
    if (new_code == kTranscoldCmdFan) {
      transcoldAcSetMode(Transcold_, kTranscoldFan);
    }
  }
}

bool transcoldAcIsSpecialState(TranscoldProtocol *Transcold_) {
  switch (Transcold_->special_state) {
    case kTranscoldOff:
    case kTranscoldSwing: return true;
    default: return false;
  }
}

bool transcoldAcHandleSpecialState(TranscoldProtocol *Transcold_,
                                          const uint32_t data) {
  switch (data) {
    case kTranscoldOff:
      break;
    case kTranscoldSwing:
      Transcold_->swingFlag = !Transcold_->swingFlag;
      break;
    default:
      return false;
  }
  return true;
}

void transcoldAcSetTemp(TranscoldProtocol *Transcold_, const uint8_t desired) {
  uint8_t temp = MIN(desired, (uint8_t)kTranscoldTempMax);
  temp = MAX(temp, (uint8_t)kTranscoldTempMin) - kTranscoldTempMin + 1;
  Transcold_->Temp = (uint8_t)reverseBits(
      invertBits(temp, kTranscoldTempSize), kTranscoldTempSize);
}

uint8_t transcoldAcGetTemp(TranscoldProtocol *Transcold_) {
  return (uint8_t)reverseBits(invertBits(Transcold_->Temp, kTranscoldTempSize),
                              kTranscoldTempSize)
         + kTranscoldTempMin - 1;
}

bool transcoldAcGetPower(TranscoldProtocol *Transcold_) {

  return Transcold_->special_state != kTranscoldOff;
}

void transcoldAcSetPower(TranscoldProtocol *Transcold_, const bool on) {
  if (!on) {
    Transcold_->special_state = kTranscoldOff;
  } else {
    Transcold_->special_state = kTranscoldKnownGoodState;
  }
}

void transcoldAcOn(TranscoldProtocol *Transcold_)  { transcoldAcSetPower(Transcold_, true); }
void transcoldAcOff(TranscoldProtocol *Transcold_) { transcoldAcSetPower(Transcold_, false); }

bool transcoldAcGetSwing(TranscoldProtocol *Transcold_) { return Transcold_->swingFlag; }

void transcoldAcSetSwing(TranscoldProtocol *Transcold_) {

  Transcold_->special_state = kTranscoldSwing;
  Transcold_->swingFlag = !Transcold_->swingFlag;
}

void transcoldAcSetMode(TranscoldProtocol *Transcold_, const uint8_t mode) {
  uint32_t actualmode = mode;
  switch (actualmode) {
    case kTranscoldAuto:
    case kTranscoldDry:
      Transcold_->Fan = kTranscoldFanAuto0;
      break;
    case kTranscoldCool:
    case kTranscoldHeat:
    case kTranscoldFan:
      Transcold_->Fan = kTranscoldFanAuto;
      break;
    default:
      actualmode = kTranscoldAuto;
      Transcold_->Fan = kTranscoldFanAuto0;
  }
  transcoldAcSetTemp(Transcold_, transcoldAcGetTemp(Transcold_));

  if (actualmode == kTranscoldFan) {
    actualmode = kTranscoldDry;
    Transcold_->Temp = kTranscoldFanTempCode;
  }
  Transcold_->Mode = actualmode;
}

uint8_t transcoldAcGetMode(TranscoldProtocol *Transcold_) {
  uint8_t mode = Transcold_->Mode;
  if (mode == kTranscoldDry) {
    if (Transcold_->Temp == kTranscoldFanTempCode) {
        return kTranscoldFan;
    }
  }
  return mode;
}

uint8_t transcoldAcGetFan(TranscoldProtocol *Transcold_) {
  return Transcold_->Fan;
}

void transcoldAcSetFan(TranscoldProtocol *Transcold_, const uint8_t speed,
                       const bool modecheck) {
  uint8_t newspeed = speed;
  if (modecheck) {
    switch (transcoldAcGetMode(Transcold_)) {
      case kTranscoldAuto:
      case kTranscoldDry:
        if (speed == kTranscoldFanAuto) {
          newspeed = kTranscoldFanAuto0;
        }
        break;
      default:
        if (speed == kTranscoldFanAuto0) {
          newspeed = kTranscoldFanAuto;
        }
    }
  }
  switch (speed) {
    case kTranscoldFanAuto:
    case kTranscoldFanAuto0:
    case kTranscoldFanMin:
    case kTranscoldFanMed:
    case kTranscoldFanMax:
    case kTranscoldFanZoneFollow:
    case kTranscoldFanFixed:
      break;
    default:
      newspeed = kTranscoldFanAuto;
      break;
  }
  Transcold_->Fan = newspeed;
}

uint8_t transcoldAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kTranscoldCool;
    case kHeatOpMode: return kTranscoldHeat;
    case kDryOpMode:  return kTranscoldDry;
    case kFanOpMode:  return kTranscoldFan;
    default:          return kTranscoldAuto;
  }
}

uint8_t transcoldAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kTranscoldFanMin;
    case kMediumFanSpeed: return kTranscoldFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kTranscoldFanMax;
    default:              return kTranscoldFanAuto;
  }
}

opmode_t transcoldAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTranscoldCool: return kCoolOpMode;
    case kTranscoldHeat: return kHeatOpMode;
    case kTranscoldDry:  return kDryOpMode;
    case kTranscoldFan:  return kFanOpMode;
    default:             return kAutoOpMode;
  }
}

fanspeed_t transcoldAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kTranscoldFanMax: return kMaxFanSpeed;
    case kTranscoldFanMed: return kMediumFanSpeed;
    case kTranscoldFanMin: return kMinFanSpeed;
    default:               return kAutoFanSpeed;
  }
}

state_t transcoldAcToCommon(TranscoldProtocol *Transcold_, const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
    result = *prev;
  } else {
    result.swingv = kOffSwingV;
  }

  result.model = -1;
  result.swingh = kOffSwingH;
  result.turbo = false;
  result.clean = false;
  result.light = false;
  result.quiet = false;
  result.econo = false;
  result.filter = false;
  result.beep = false;
  result.clock = -1;
  result.sleep = -1;

  result.protocol = TRANSCOLD;
  result.celsius = true;
  result.power = transcoldAcGetPower(Transcold_);
  if (!result.power) {
      return result;
  }
  if (transcoldAcGetSwing(Transcold_)) {
    result.swingv = (result.swingv != kOffSwingV) ? kOffSwingV : kAutoSwingV;
    return result;
  }
  result.mode = transcoldAcToCommonMode(transcoldAcGetMode(Transcold_));
  result.degrees = transcoldAcGetTemp(Transcold_);
  result.fanspeed = transcoldAcToCommonFanSpeed(Transcold_->Fan);
  return result;
}

void transcoldAcToString(TranscoldProtocol *Transcold_, char *buf, size_t cap) {
  addBoolToString(buf, cap, transcoldAcGetPower(Transcold_), kPowerStr, false);
  if (!transcoldAcGetPower(Transcold_)) {
      return;
  }

  if (transcoldAcGetSwing(Transcold_)) {
    addToggleToString(buf, cap, true, kSwingStr, true);
    return;
  }
  addModeToString(buf, cap, transcoldAcGetMode(Transcold_), kTranscoldAuto, kTranscoldCool,
                  kTranscoldHeat, kTranscoldDry, kTranscoldFan);
  addIntToString(buf, cap, Transcold_->Fan, kFanStr, true);

  {
    const char *label;
    switch (Transcold_->Fan) {
      case kTranscoldFanAuto:       label = kAutoStr;       break;
      case kTranscoldFanAuto0:      label = kAutoStr;       break;
      case kTranscoldFanMax:        label = kMaxStr;        break;
      case kTranscoldFanMin:        label = kMinStr;        break;
      case kTranscoldFanMed:        label = kMedStr;        break;
      case kTranscoldFanZoneFollow: label = kZoneFollowStr; break;
      case kTranscoldFanFixed:      label = kFixedStr;      break;
      default:                      label = kUnknownStr;    break;
    }
    strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    strncat(buf, label, cap - strlen(buf) - 1);
    if (Transcold_->Fan == kTranscoldFanAuto0) {
      strncat(buf, "0", cap - strlen(buf) - 1);
    }
    strncat(buf, ")", cap - strlen(buf) - 1);
  }

  if (transcoldAcGetMode(Transcold_) != kTranscoldFan) {
    addTempToString(buf, cap, transcoldAcGetTemp(Transcold_), true, true);
  }
}
