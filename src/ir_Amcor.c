// Copyright 2019 David Conran
#include "ir_Amcor.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kAmcorHdrMark    8200
#define kAmcorHdrSpace   4200
#define kAmcorOneMark    1500
#define kAmcorZeroMark   600
#define kAmcorOneSpace   kAmcorZeroMark
#define kAmcorZeroSpace  kAmcorOneMark
#define kAmcorFooterMark 1900
#define kAmcorGap        34300
#define kAmcorTolerance  40

void sendAmcor(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
               const uint16_t repeat) {
  if (nbytes < kAmcorStateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kAmcorHdrMark, kAmcorHdrSpace,
               kAmcorOneMark, kAmcorOneSpace,
               kAmcorZeroMark, kAmcorZeroSpace,
               kAmcorFooterMark, kAmcorGap,
               data, nbytes, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeAmcor(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (results->rawlen <= 2 * nbits + kHeader - 1 + offset) {
      return false;
  }
  if (strict && nbits != kAmcorBits) {
      return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, 64,
                                kAmcorHdrMark, kAmcorHdrSpace,
                                kAmcorOneMark, kAmcorOneSpace,
                                kAmcorZeroMark, kAmcorZeroSpace,
                                kAmcorFooterMark, kAmcorGap, true,
                                kAmcorTolerance, 0, false);
  if (!used) {
      return false;
  }

  if (strict && !amcorValidChecksum(results->state, kAmcorStateLength)) {
    return false;
  }

  results->bits = nbits;
  results->decode_type = AMCOR;
  return true;
}

void IRAmcorAc(ir_send_ctx_t *sctx, AmcorProtocol *Amcor_, const uint16_t pin, const bool inverted,
               const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  amcorStateReset(Amcor_);
}

void amcorBegin(void) { return; }

void amcorSend(ir_send_ctx_t *sctx, AmcorProtocol *Amcor_, const uint16_t repeat) {
  uint8_t tmp[kAmcorStateLength];

  amcorGetRaw(Amcor_, tmp);

  sendAmcor(sctx, tmp, kAmcorStateLength, repeat);
}

uint8_t amcorCalcChecksum(const uint8_t state[], const uint16_t length) {
  return sumNibbles8(state, length - 1, 0);
}

bool amcorValidChecksum(const uint8_t state[], const uint16_t length) {
  return (state[length - 1] == amcorCalcChecksum(state, length));
}

void amcorChecksum(AmcorProtocol *Amcor_) {
  Amcor_->Sum = amcorCalcChecksum(Amcor_->raw, kAmcorStateLength);
}

void amcorStateReset(AmcorProtocol *Amcor_) {
  for (uint8_t i = 1; i < kAmcorStateLength; i++) {
      Amcor_->raw[i] = 0x0;
  }
  Amcor_->raw[0] = 0x01;
  Amcor_->Fan = kAmcorFanAuto;
  Amcor_->Mode = kAmcorAuto;
  Amcor_->Temp = 25;
}

void amcorGetRaw(AmcorProtocol *Amcor_, uint8_t *output) {
  amcorChecksum(Amcor_);

  memcpy(output, Amcor_->raw, kAmcorStateLength);
}

void amcorSetRaw(AmcorProtocol *Amcor_, const uint8_t state[]) {
  memcpy(Amcor_->raw, state, kAmcorStateLength);
}

void amcorOn(AmcorProtocol *Amcor_) { amcorSetPower(Amcor_, true); }

void amcorOff(AmcorProtocol *Amcor_) { amcorSetPower(Amcor_, false); }

void amcorSetPower(AmcorProtocol *Amcor_, const bool on) {
  Amcor_->Power = (on ? kAmcorPowerOn : kAmcorPowerOff);
}

bool amcorGetPower(AmcorProtocol *Amcor_) {
  return Amcor_->Power == kAmcorPowerOn;
}

void amcorSetTemp(AmcorProtocol *Amcor_, const uint8_t degrees) {
  uint8_t temp = MAX(kAmcorMinTemp, degrees);
  temp = MIN(kAmcorMaxTemp, temp);
  Amcor_->Temp = temp;
}

uint8_t amcorGetTemp(AmcorProtocol *Amcor_) {
  return Amcor_->Temp;
}

void amcorSetMax(AmcorProtocol *Amcor_, const bool on) {
  if (on) {
    switch (Amcor_->Mode) {
      case kAmcorCool: Amcor_->Temp = kAmcorMinTemp; break;
      case kAmcorHeat: Amcor_->Temp = kAmcorMaxTemp; break;

      default: return;
    }
  }
  Amcor_->Max = (on ? kAmcorMax : 0);
}

bool amcorGetMax(AmcorProtocol *Amcor_) {
  return Amcor_->Max == kAmcorMax;
}

void amcorSetFan(AmcorProtocol *Amcor_, const uint8_t speed) {
  switch (speed) {
    case kAmcorFanAuto:
    case kAmcorFanMin:
    case kAmcorFanMed:
    case kAmcorFanMax:
      Amcor_->Fan = speed;
      break;
    default:
      Amcor_->Fan = kAmcorFanAuto;
  }
}

uint8_t amcorGetFan(AmcorProtocol *Amcor_) {
  return Amcor_->Fan;
}

uint8_t amcorGetMode(AmcorProtocol *Amcor_) {
  return Amcor_->Mode;
}

void amcorSetMode(AmcorProtocol *Amcor_, const uint8_t mode) {
  switch (mode) {
    case kAmcorFan:
    case kAmcorCool:
    case kAmcorHeat:
    case kAmcorDry:
    case kAmcorAuto:
      Amcor_->Vent = (mode == kAmcorFan) ? kAmcorVentOn : 0;
      Amcor_->Mode = mode;
      return;
    default:
      Amcor_->Vent = 0;
      Amcor_->Mode = kAmcorAuto;
      break;
  }
}

uint8_t amcorConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kAmcorCool;
    case kHeatOpMode: return kAmcorHeat;
    case kDryOpMode:  return kAmcorDry;
    case kFanOpMode:  return kAmcorFan;
    default:          return kAmcorAuto;
  }
}

uint8_t amcorConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:
      return kAmcorFanMin;
    case kMediumFanSpeed:
      return kAmcorFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:
      return kAmcorFanMax;
    default:
      return kAmcorFanAuto;
  }
}

opmode_t amcorToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kAmcorCool: return kCoolOpMode;
    case kAmcorHeat: return kHeatOpMode;
    case kAmcorDry:  return kDryOpMode;
    case kAmcorFan:  return kFanOpMode;
    default:         return kAutoOpMode;
  }
}

fanspeed_t amcorToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kAmcorFanMax: return kMaxFanSpeed;
    case kAmcorFanMed: return kMediumFanSpeed;
    case kAmcorFanMin: return kMinFanSpeed;
    default:           return kAutoFanSpeed;
  }
}

state_t amcorToCommon(AmcorProtocol *Amcor_) {
  state_t result = {};
  result.protocol = AMCOR;
  result.power = amcorGetPower(Amcor_);
  result.mode = amcorToCommonMode(Amcor_->Mode);
  result.celsius = true;
  result.degrees = Amcor_->Temp;
  result.fanspeed = amcorToCommonFanSpeed(Amcor_->Fan);

  result.model = -1;
  result.turbo = false;
  result.swingv = kOffSwingV;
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

void amcorToString(AmcorProtocol *Amcor_, char *buf, size_t cap) {
  addBoolToString(buf, cap, amcorGetPower(Amcor_), kPowerStr, false);
  addModeToString(buf, cap, Amcor_->Mode, kAmcorAuto, kAmcorCool,
                  kAmcorHeat, kAmcorDry, kAmcorFan);
  addFanToString(buf, cap, Amcor_->Fan, kAmcorFanMax, kAmcorFanMin,
                 kAmcorFanAuto, kAmcorFanAuto, kAmcorFanMed, kAmcorFanMax);
  addTempToString(buf, cap, Amcor_->Temp, true, true);
  addBoolToString(buf, cap, amcorGetMax(Amcor_), kMaxStr, true);
}
