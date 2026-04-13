// Copyright 2021 David Conran (crankyoldgit)
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Truma.h"
#include "irtext.h"
#include <string.h>

#define kTrumaLdrMark    20200
#define kTrumaLdrSpace   1000
#define kTrumaHdrMark    1800
#define kTrumaSpace      630
#define kTrumaOneMark    600
#define kTrumaZeroMark   1200
#define kTrumaFooterMark kTrumaOneMark
#define kTrumaGap        kDefaultMessageGap

void sendTruma(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
               const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  add_ir_single_mark(sctx, kTrumaLdrMark, kTrumaLdrSpace);
  sendGenericMT(sctx, kTrumaHdrMark, kTrumaSpace,
                kTrumaOneMark, kTrumaSpace,
                kTrumaZeroMark, kTrumaSpace,
                kTrumaFooterMark, kTrumaGap, 0,
                data, nbits, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTruma(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader - 1 + offset) {
      return false;
  }
  if (strict && nbits != kTrumaBits) {
      return false;
  }

  if (!matchMark(results->rawbuf[offset++], kTrumaLdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kTrumaLdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kTrumaHdrMark, kTrumaSpace,
                    kTrumaOneMark, kTrumaSpace,
                    kTrumaZeroMark, kTrumaSpace,
                    kTrumaFooterMark, kTrumaGap,
                    true, kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  results->value = data;
  results->decode_type = TRUMA;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}

uint8_t trumaAcCalcChecksum(const uint64_t state) {
  uint8_t sum = kTrumaChecksumInit;
  uint64_t to_checksum = state;
  for (uint16_t i = 8; i < kTrumaBits; i += 8) {
    sum += (to_checksum & 0xFF);
    to_checksum >>= 8;
  }
  return sum;
}

bool trumaAcValidChecksum(const uint64_t state) {
  TrumaProtocol state_copy;
  state_copy.raw = state;
  return state_copy.Sum == trumaAcCalcChecksum(state);
}

void trumaAcChecksum(TrumaProtocol *Truma_) {
  Truma_->Sum = trumaAcCalcChecksum(Truma_->raw);
}

void trumaAcStateReset(TrumaProtocol *Truma_) {
  trumaAcSetRaw(Truma_, kTrumaDefaultState);
}

void trumaAcBegin(void) {  }

void trumaAcSend(ir_send_ctx_t *sctx, TrumaProtocol *Truma_, const uint16_t repeat) {
  sendTruma(sctx, trumaAcGetRaw(Truma_), kTrumaBits, repeat);
}

uint64_t trumaAcGetRaw(TrumaProtocol *Truma_) {
  trumaAcChecksum(Truma_);
  return Truma_->raw;
}

void trumaAcSetRaw(TrumaProtocol *Truma_, const uint64_t state) {
  Truma_->raw = state;
  Truma_->lastfan = Truma_->Fan;
  Truma_->lastmode = Truma_->Mode;
}

void trumaAcOn(TrumaProtocol *Truma_) { trumaAcSetPower(Truma_, true); }

void trumaAcOff(TrumaProtocol *Truma_) { trumaAcSetPower(Truma_, false); }

void trumaAcSetPower(TrumaProtocol *Truma_, const bool on) {
  Truma_->PowerOff = !on;

  Truma_->Mode = on ? Truma_->lastmode : kTrumaFan;
}

bool trumaAcGetPower(TrumaProtocol *Truma_) { return !Truma_->PowerOff; }

void trumaAcSetFan(TrumaProtocol *Truma_, const uint8_t speed) {
  switch (speed) {
    case kTrumaFanHigh:
    case kTrumaFanMed:
    case kTrumaFanLow:
      Truma_->lastfan = speed;
      Truma_->Fan = speed;
      break;
    case kTrumaFanQuiet:
      if (Truma_->Mode == kTrumaCool) {
        Truma_->Fan = kTrumaFanQuiet;
      }
      break;
    default:
      trumaAcSetFan(Truma_, kTrumaFanHigh);
  }
}

uint8_t trumaAcGetFan(TrumaProtocol *Truma_) { return Truma_->Fan; }

void trumaAcSetMode(TrumaProtocol *Truma_, const uint8_t mode) {
  switch (mode) {
    case kTrumaAuto:
    case kTrumaFan:
      if (trumaAcGetQuiet(Truma_)) {
        trumaAcSetFan(Truma_, kTrumaFanHigh);
      }
      __attribute__((fallthrough));
    case kTrumaCool:

      Truma_->Mode = Truma_->PowerOff ? kTrumaFan : mode;
      Truma_->lastmode = mode;
      break;
    default:
      trumaAcSetMode(Truma_, kTrumaAuto);
  }
}

uint8_t trumaAcGetMode(TrumaProtocol *Truma_) { return Truma_->Mode; }

void trumaAcSetTemp(TrumaProtocol *Truma_, const uint8_t celsius) {
  uint8_t temp = MAX(celsius, kTrumaMinTemp);
  temp = MIN(temp, kTrumaMaxTemp);
  Truma_->Temp = temp - kTrumaTempOffset;
}

uint8_t trumaAcGetTemp(TrumaProtocol *Truma_) {
  return Truma_->Temp + kTrumaTempOffset;
}

void trumaAcSetQuiet(TrumaProtocol *Truma_, const bool on) {
  if (on && Truma_->Mode == kTrumaCool) {
    trumaAcSetFan(Truma_, kTrumaFanQuiet);
  }
  else {
    trumaAcSetFan(Truma_, Truma_->lastfan);
  }
}

bool trumaAcGetQuiet(TrumaProtocol *Truma_) {
  return Truma_->Fan == kTrumaFanQuiet;
}

uint8_t trumaAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kTrumaCool;
    case kFanOpMode:  return kTrumaFan;
    default:          return kTrumaAuto;
  }
}

uint8_t trumaAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kTrumaFanQuiet;
    case kLowFanSpeed:    return kTrumaFanLow;
    case kMediumFanSpeed: return kTrumaFanMed;
    default:              return kTrumaFanHigh;
  }
}

opmode_t trumaAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTrumaCool: return kCoolOpMode;
    case kTrumaFan:  return kFanOpMode;
    default:         return kAutoOpMode;
  }
}

fanspeed_t trumaAcToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kTrumaFanMed:   return kMediumFanSpeed;
    case kTrumaFanLow:   return kLowFanSpeed;
    case kTrumaFanQuiet: return kMinFanSpeed;
    default:             return kHighFanSpeed;
  }
}

state_t trumaAcToCommon(TrumaProtocol *Truma_) {
  state_t result = state_t_init;
  result.protocol = TRUMA;
  result.model = -1;
  result.power = trumaAcGetPower(Truma_);
  result.mode = trumaAcToCommonMode(trumaAcGetMode(Truma_));
  result.celsius = true;
  result.degrees = trumaAcGetTemp(Truma_);
  result.fanspeed = trumaAcToCommonFanSpeed(trumaAcGetFan(Truma_));
  result.quiet = trumaAcGetQuiet(Truma_);

  result.turbo = false;
  result.econo = false;
  result.light = false;
  result.filter = false;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.clean = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void trumaAcToString(TrumaProtocol *Truma_, char *buf, size_t cap) {
  addBoolToString(buf, cap, trumaAcGetPower(Truma_), kPowerStr, false);
  if (trumaAcGetPower(Truma_)) {
    addModeToString(buf, cap, Truma_->Mode, kTrumaAuto, kTrumaCool,
                    kTrumaAuto, kTrumaAuto, kTrumaFan);
  }
  addTempToString(buf, cap, trumaAcGetTemp(Truma_), true, true);
  addFanToString(buf, cap, Truma_->Fan, kTrumaFanHigh, kTrumaFanLow,
                 kTrumaFanHigh, kTrumaFanQuiet, kTrumaFanMed, kTrumaFanHigh);
  addBoolToString(buf, cap, trumaAcGetQuiet(Truma_), kQuietStr, true);
}
