// Copyright 2021 Tom Rosenback
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Rhoss.h"
#include "irtext.h"
#include <string.h>

#define kRhossHdrMark    3042
#define kRhossHdrSpace   4248
#define kRhossBitMark     648
#define kRhossOneSpace   1545
#define kRhossZeroSpace   457
#define kRhossGap        kDefaultMessageGap
#define kRhossFreq         38

void sendRhoss(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
               const uint16_t repeat) {
  if (nbytes < kRhossStateLength) {
      return;
  }

  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kRhossHdrMark, kRhossHdrSpace,
               kRhossBitMark, kRhossOneSpace,
               kRhossBitMark, kRhossZeroSpace,
               kRhossBitMark, kRhossZeroSpace,
               data, nbytes, kRhossFreq, false, 0, 50);
  add_ir_single_mark(sctx, kRhossBitMark, kRhossGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeRhoss(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (strict && nbits != kRhossBits) {
      return false;
  }
  if (results->rawlen <= 2 * nbits + kHeader + kFooter - 1 + offset) {
      return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, kRhossBits,
                                kRhossHdrMark, kRhossHdrSpace,
                                kRhossBitMark, kRhossOneSpace,
                                kRhossBitMark, kRhossZeroSpace,
                                kRhossBitMark, kRhossZeroSpace, false,
                                kUseDefTol, kMarkExcess, false);
  if (!used) {
      return false;
  }
  offset += used;

  if (!matchMark(results->rawbuf[offset++], kRhossBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kRhossGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  if (strict) {
    const uint16_t length = kRhossStateLength;
    if (results->state[length - 1] !=
        sumBytes8(results->state, length - 1, 0)) {
        return false;
    }
  }

  results->decode_type = RHOSS;
  results->bits = nbits;
  return true;
}

uint8_t rhossAcCalcChecksum(const uint8_t state[], const uint16_t length) {
  return sumBytes8(state, length - 1, 0);
}

bool rhossAcValidChecksum(const uint8_t state[], const uint16_t length) {
  return state[length - 1] == rhossAcCalcChecksum(state, length);
}

void rhossAcChecksum(RhossProtocol *Rhoss_) {
  Rhoss_->Sum = rhossAcCalcChecksum(Rhoss_->remote_state, kRhossStateLength);
  Rhoss_->remote_state[kRhossStateLength - 1] = Rhoss_->Sum;
}

void rhossAcStateReset(RhossProtocol *Rhoss_) {
  for (uint8_t i = 1; i < kRhossStateLength; i++) {
      Rhoss_->remote_state[i] = 0x0;
  }
  Rhoss_->remote_state[0] = 0xAA;
  Rhoss_->remote_state[2] = 0x60;
  Rhoss_->remote_state[6] = 0x54;
  Rhoss_->Power = kRhossDefaultPower ? kRhossPowerOn : kRhossPowerOff;
  Rhoss_->Fan = kRhossDefaultFan;
  Rhoss_->Mode = kRhossDefaultMode;
  Rhoss_->Swing = kRhossDefaultSwing ? kRhossSwingOn : kRhossSwingOff;
  Rhoss_->Temp = kRhossDefaultTemp - kRhossTempMin;
}

void rhossAcBegin(void) {  }

void rhossAcSend(ir_send_ctx_t *sctx, RhossProtocol *Rhoss_, const uint16_t repeat) {
  uint8_t tmp[kRhossStateLength];

  rhossAcGetRaw(Rhoss_, tmp);

  sendRhoss(sctx, tmp, kRhossStateLength, repeat);
}

void rhossAcGetRaw(RhossProtocol *Rhoss_, uint8_t *output) {
  rhossAcChecksum(Rhoss_);

  memcpy(output, Rhoss_->remote_state, kRhossStateLength);
}

void rhossAcSetRaw(RhossProtocol *Rhoss_, const uint8_t state[]) {
  memcpy(Rhoss_->remote_state, state, kRhossStateLength);
}

void rhossAcOn(RhossProtocol *Rhoss_) { rhossAcSetPower(Rhoss_, true); }
void rhossAcOff(RhossProtocol *Rhoss_) { rhossAcSetPower(Rhoss_, false); }

void rhossAcSetPower(RhossProtocol *Rhoss_, const bool state) {
  Rhoss_->Power = state ? kRhossPowerOn : kRhossPowerOff;
}

bool rhossAcGetPower(RhossProtocol *Rhoss_) { return Rhoss_->Power == kRhossPowerOn; }

void rhossAcSetTemp(RhossProtocol *Rhoss_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kRhossTempMin, degrees);
  Rhoss_->Temp = MIN((uint8_t)kRhossTempMax, temp) - kRhossTempMin;
}

uint8_t rhossAcGetTemp(RhossProtocol *Rhoss_) { return Rhoss_->Temp + kRhossTempMin; }

void rhossAcSetFan(RhossProtocol *Rhoss_, const uint8_t speed) {
  switch (speed) {
    case kRhossFanAuto:
    case kRhossFanMin:
    case kRhossFanMed:
    case kRhossFanMax:
      Rhoss_->Fan = speed;
      break;
    default:
      Rhoss_->Fan = kRhossFanAuto;
  }
}

uint8_t rhossAcGetFan(RhossProtocol *Rhoss_) { return Rhoss_->Fan; }

void rhossAcSetSwing(RhossProtocol *Rhoss_, const bool state) {
  Rhoss_->Swing = state ? kRhossSwingOn : kRhossSwingOff;
}

uint8_t rhossAcGetSwing(RhossProtocol *Rhoss_) { return Rhoss_->Swing; }

uint8_t rhossAcGetMode(RhossProtocol *Rhoss_) { return Rhoss_->Mode; }

void rhossAcSetMode(RhossProtocol *Rhoss_, const uint8_t mode) {
  switch (mode) {
    case kRhossModeFan:
    case kRhossModeCool:
    case kRhossModeDry:
    case kRhossModeHeat:
    case kRhossModeAuto:
      Rhoss_->Mode = mode;
      return;
    default:
      Rhoss_->Mode = kRhossDefaultMode;
      break;
  }
}

uint8_t rhossAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kRhossModeCool;
    case kHeatOpMode: return kRhossModeHeat;
    case kDryOpMode:  return kRhossModeDry;
    case kFanOpMode:  return kRhossModeFan;
    case kAutoOpMode: return kRhossModeAuto;
    default:          return kRhossDefaultMode;
  }
}

uint8_t rhossAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kRhossFanMin;
    case kMediumFanSpeed: return kRhossFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kRhossFanMax;
    default:              return kRhossDefaultFan;
  }
}

opmode_t rhossAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kRhossModeCool: return kCoolOpMode;
    case kRhossModeHeat: return kHeatOpMode;
    case kRhossModeDry:  return kDryOpMode;
    case kRhossModeFan:  return kFanOpMode;
    case kRhossModeAuto:
    default:             return kAutoOpMode;
  }
}

fanspeed_t rhossAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kRhossFanMax: return kMaxFanSpeed;
    case kRhossFanMed: return kMediumFanSpeed;
    case kRhossFanMin: return kMinFanSpeed;
    case kRhossFanAuto:
    default:           return kAutoFanSpeed;
  }
}

state_t rhossAcToCommon(RhossProtocol *Rhoss_) {
  state_t result = state_t_init;
  result.protocol = RHOSS;
  result.power = rhossAcGetPower(Rhoss_);
  result.mode = rhossAcToCommonMode(Rhoss_->Mode);
  result.celsius = true;
  result.degrees = Rhoss_->Temp;
  result.fanspeed = rhossAcToCommonFanSpeed(Rhoss_->Fan);
  result.swingv = Rhoss_->Swing ? kAutoSwingV : kOffSwingV;
  result.model = -1;
  result.turbo = false;
  result.swingh = kOffSwingH;
  result.light = false;
  result.filter = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void rhossAcToString(RhossProtocol *Rhoss_, char *buf, size_t cap) {
  addBoolToString(buf, cap, rhossAcGetPower(Rhoss_), kPowerStr, false);
  addModeToString(buf, cap, rhossAcGetMode(Rhoss_), kRhossModeAuto, kRhossModeCool,
                  kRhossModeHeat, kRhossModeDry, kRhossModeFan);
  addTempToString(buf, cap, rhossAcGetTemp(Rhoss_), true, true);
  addFanToString(buf, cap, rhossAcGetFan(Rhoss_), kRhossFanMax, kRhossFanMin,
                 kRhossFanAuto, kRhossFanAuto, kRhossFanMed, kRhossFanMax);
  addBoolToString(buf, cap, rhossAcGetSwing(Rhoss_), kSwingVStr, true);
}
