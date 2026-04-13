// Copyright 2018-2021 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_Hitachi.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kHitachiAcHdrMark          3300
#define kHitachiAcHdrSpace         1700
#define kHitachiAc1HdrMark         3400
#define kHitachiAc1HdrSpace        3400
#define kHitachiAcBitMark           400
#define kHitachiAcOneSpace         1250
#define kHitachiAcZeroSpace         500
#define kHitachiAcMinGap           kDefaultMessageGap
#define kHitachiAcFreq               38

#define kHitachiAc424LdrMark      29784
#define kHitachiAc424LdrSpace     49290
#define kHitachiAc424HdrMark       3416
#define kHitachiAc424HdrSpace      1604
#define kHitachiAc424BitMark        463
#define kHitachiAc424OneSpace      1208
#define kHitachiAc424ZeroSpace      372

#define kHitachiAc3HdrMark         3400
#define kHitachiAc3HdrSpace        1660
#define kHitachiAc3BitMark          460
#define kHitachiAc3OneSpace        1250
#define kHitachiAc3ZeroSpace        410

#define kHitachiAc1ChecksumStartByte 5

void sendHitachiAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kHitachiAcStateLength) {
      return;
  }
  bool MSBfirst = true;
  switch (nbytes) {
    case kHitachiAc264StateLength:
    case kHitachiAc296StateLength:
    case kHitachiAc344StateLength:
      MSBfirst = false;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kHitachiAcHdrMark, kHitachiAcHdrSpace,
               kHitachiAcBitMark, kHitachiAcOneSpace,
               kHitachiAcBitMark, kHitachiAcZeroSpace,
               kHitachiAcBitMark, kHitachiAcMinGap,
               data, nbytes, kHitachiAcFreq, MSBfirst, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendHitachiAC1(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  if (nbytes < kHitachiAc1StateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kHitachiAc1HdrMark, kHitachiAc1HdrSpace,
               kHitachiAcBitMark, kHitachiAcOneSpace,
               kHitachiAcBitMark, kHitachiAcZeroSpace,
               kHitachiAcBitMark, kHitachiAcMinGap,
               data, nbytes, kHitachiAcFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendHitachiAC2(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  if (nbytes < kHitachiAc2StateLength) {
      return;
  }
  sendHitachiAC(sctx, data, nbytes, repeat);
}

void sendHitachiAc344(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  if (nbytes < kHitachiAc344StateLength) {
      return;
  }
  sendHitachiAC(sctx, data, nbytes, repeat);
}

void sendHitachiAc264(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  if (nbytes < kHitachiAc264StateLength) {
      return;
  }
  sendHitachiAC(sctx, data, nbytes, repeat);
}

void sendHitachiAc296(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  if (nbytes < kHitachiAc296StateLength) {
      return;
  }
  sendHitachiAC(sctx, data, nbytes, repeat);
}

bool decodeHitachiAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict,
                     const bool MSBfirst) {
  const uint8_t k_tolerance = kTolerance + 5;
  if (strict) {
    switch (nbits) {
      case kHitachiAcBits:
      case kHitachiAc1Bits:
      case kHitachiAc2Bits:
      case kHitachiAc264Bits:
      case kHitachiAc344Bits: break;
      default: return false;
    }
  }

  uint16_t hmark;
  uint32_t hspace;
  if (nbits == kHitachiAc1Bits) {
    hmark = kHitachiAc1HdrMark;
    hspace = kHitachiAc1HdrSpace;
  } else {
    hmark = kHitachiAcHdrMark;
    hspace = kHitachiAcHdrSpace;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     hmark, hspace,
                     kHitachiAcBitMark, kHitachiAcOneSpace,
                     kHitachiAcBitMark, kHitachiAcZeroSpace,
                     kHitachiAcBitMark, kHitachiAcMinGap, true,
                     k_tolerance, kMarkExcess, MSBfirst)) {
      return false;
  }

  if (strict) {
    const uint16_t nbytes = nbits / 8;
    switch (nbytes) {
      case kHitachiAcStateLength:
        if (!hitachiAcValidChecksum(results->state, nbytes)) {
            return false;
        }
        break;
      case kHitachiAc1StateLength:
        if (!hitachiAc1ValidChecksum(results->state, nbytes)) {
            return false;
        }
        break;
      case kHitachiAc264StateLength:
      case kHitachiAc344StateLength:
        if (!hitachiAc3HasInvertedStates(results->state, nbytes)) {
            return false;
        }
        break;
    }
  }

  switch (nbits) {
    case kHitachiAc1Bits:   results->decode_type = HITACHI_AC1; break;
    case kHitachiAc2Bits:   results->decode_type = HITACHI_AC2; break;
    case kHitachiAc264Bits: results->decode_type = HITACHI_AC264; break;
    case kHitachiAc344Bits: results->decode_type = HITACHI_AC344; break;
    case kHitachiAcBits:
    default:                results->decode_type = HITACHI_AC;
  }
  results->bits = nbits;
  return true;
}

void sendHitachiAc424(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  add_ir_single_mark(sctx, kHitachiAc424LdrMark, kHitachiAc424LdrSpace);
  sendGeneric8(sctx, kHitachiAc424HdrMark, kHitachiAc424HdrSpace,
               kHitachiAc424BitMark, kHitachiAc424OneSpace,
               kHitachiAc424BitMark, kHitachiAc424ZeroSpace,
               kHitachiAc424BitMark, kHitachiAcMinGap,
               data, nbytes, kHitachiAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeHitachiAc424(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kHitachiAc424Bits) {
      return false;
  }

  if (!matchMark(results->rawbuf[offset++], kHitachiAc424LdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kHitachiAc424LdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, nbits,
                                kHitachiAc424HdrMark, kHitachiAc424HdrSpace,
                                kHitachiAc424BitMark, kHitachiAc424OneSpace,
                                kHitachiAc424BitMark, kHitachiAc424ZeroSpace,
                                kHitachiAc424BitMark, kHitachiAcMinGap, true,
                                kUseDefTol, 0, false);
  if (!used) {
      return false;
  }

  results->decode_type = HITACHI_AC424;
  results->bits = nbits;
  return true;
}

void sendHitachiAc3(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kHitachiAc3HdrMark, kHitachiAc3HdrSpace,
               kHitachiAc3BitMark, kHitachiAc3OneSpace,
               kHitachiAc3BitMark, kHitachiAc3ZeroSpace,
               kHitachiAc3BitMark, kHitachiAcMinGap,
               data, nbytes, kHitachiAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeHitachiAc3(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - 1 + offset) {
      return false;
  }
  if (strict) {
    switch (nbits) {
      case kHitachiAc3MinBits:
      case kHitachiAc3MinBits + 2 * 8:
      case kHitachiAc3Bits - 6 * 8:
      case kHitachiAc3Bits - 4 * 8:
      case kHitachiAc3Bits: break;
      default: return false;
    }
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kHitachiAc3HdrMark, kHitachiAc3HdrSpace,
                     kHitachiAc3BitMark, kHitachiAc3OneSpace,
                     kHitachiAc3BitMark, kHitachiAc3ZeroSpace,
                     kHitachiAc3BitMark, kHitachiAcMinGap, true,
                     kUseDefTol, 0, false)) {
      return false;
  }

  if (strict) {
    const uint16_t length = nbits / 8;
    if (length > 3 && !checkInvertedBytePairs(results->state + 3, length - 3)) {
      return false;
    }
  }

  results->decode_type = HITACHI_AC3;
  results->bits = nbits;
  return true;
}

bool decodeHitachiAc296(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict) {
  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kHitachiAcHdrMark, kHitachiAcHdrSpace,
                     kHitachiAcBitMark, kHitachiAcOneSpace,
                     kHitachiAcBitMark, kHitachiAcZeroSpace,
                     kHitachiAcBitMark, kHitachiAcMinGap, true,
                     kUseDefTol, 0, false)) {
      return false;
  }

  if (strict) {
    const uint16_t length = nbits / 8;
    if (length > 3 && !checkInvertedBytePairs(results->state + 3, length - 3)) {
      return false;
    }
  }

  results->decode_type = HITACHI_AC296;
  results->bits = nbits;
  return true;
}

void IRHitachiAc(ir_send_ctx_t *sctx, HitachiProtocol *Hitachi_, const uint16_t pin,
                 const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  hitachiAcStateReset(Hitachi_);
}

void hitachiAcStateReset(HitachiProtocol *Hitachi_) {
  Hitachi_->raw[0] = 0x80;
  Hitachi_->raw[1] = 0x08;
  Hitachi_->raw[2] = 0x0C;
  Hitachi_->raw[3] = 0x02;
  Hitachi_->raw[4] = 0xFD;
  Hitachi_->raw[5] = 0x80;
  Hitachi_->raw[6] = 0x7F;
  Hitachi_->raw[7] = 0x88;
  Hitachi_->raw[8] = 0x48;
  Hitachi_->raw[9] = 0x10;
  for (uint8_t i = 10; i < kHitachiAcStateLength; i++) {
      Hitachi_->raw[i] = 0x00;
  }
  Hitachi_->raw[14] = 0x60;
  Hitachi_->raw[15] = 0x60;
  Hitachi_->raw[24] = 0x80;
  Hitachi_->previoustemp = 0;
  hitachiAcSetTemp(Hitachi_, 23);
}

void hitachiAcBegin(void) { return; }

uint8_t hitachiAcCalcChecksum(const uint8_t state[], const uint16_t length) {
  uint8_t sum = 62;
  for (uint16_t i = 0; i < length - 1; i++) {
    sum -= (uint8_t)reverseBits(state[i], 8);
  }
  return (uint8_t)reverseBits(sum, 8);
}

void hitachiAcChecksumInternal(HitachiProtocol *Hitachi_,
                                      const uint16_t length) {
  Hitachi_->Sum = hitachiAcCalcChecksum(Hitachi_->raw, length);
}

bool hitachiAcValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return true;
  }
  return state[length - 1] == hitachiAcCalcChecksum(state, length);
}

void hitachiAcGetRaw(HitachiProtocol *Hitachi_, uint8_t *output) {
  hitachiAcChecksumInternal(Hitachi_, kHitachiAcStateLength);

  memcpy(output, Hitachi_->raw, kHitachiAcStateLength);
}

void hitachiAcSetRaw(HitachiProtocol *Hitachi_, const uint8_t new_code[],
                     const uint16_t length) {
  memcpy(Hitachi_->raw, new_code, MIN(length, kHitachiAcStateLength));
}

void hitachiAcSend(ir_send_ctx_t *sctx, HitachiProtocol *Hitachi_, const uint16_t repeat) {
  uint8_t tmp[kHitachiAcStateLength];

  hitachiAcGetRaw(Hitachi_, tmp);

  sendHitachiAC(sctx, tmp, kHitachiAcStateLength, repeat);
}

bool hitachiAcGetPower(HitachiProtocol *Hitachi_) { return Hitachi_->Power; }
void hitachiAcSetPower(HitachiProtocol *Hitachi_, const bool on) {
  Hitachi_->Power = on;
}
void hitachiAcOn(HitachiProtocol *Hitachi_) {
  hitachiAcSetPower(Hitachi_, true);
}
void hitachiAcOff(HitachiProtocol *Hitachi_) {
  hitachiAcSetPower(Hitachi_, false);
}

uint8_t hitachiAcGetMode(HitachiProtocol *Hitachi_) {
  return (uint8_t)reverseBits(Hitachi_->Mode, 8);
}

void hitachiAcSetMode(HitachiProtocol *Hitachi_, const uint8_t mode) {
  uint8_t newmode = mode;
  switch (mode) {
    case kHitachiAcFan: hitachiAcSetTemp(Hitachi_, 64); break;
    case kHitachiAcAuto:
    case kHitachiAcHeat:
    case kHitachiAcCool:
    case kHitachiAcDry: break;
    default: newmode = kHitachiAcAuto;
  }
  Hitachi_->Mode = (uint8_t)reverseBits(newmode, 8);
  if (mode != kHitachiAcFan) {
      hitachiAcSetTemp(Hitachi_, Hitachi_->previoustemp);
  }
  hitachiAcSetFan(Hitachi_, hitachiAcGetFan(Hitachi_));
}

uint8_t hitachiAcGetTemp(HitachiProtocol *Hitachi_) {
  return (uint8_t)(reverseBits(Hitachi_->Temp, 8) >> 1);
}

void hitachiAcSetTemp(HitachiProtocol *Hitachi_, const uint8_t celsius) {
  uint8_t temp;
  if (celsius != 64) {
      Hitachi_->previoustemp = celsius;
  }
  switch (celsius) {
    case 64:
      temp = celsius;
      break;
    default:
      temp = MIN(celsius, kHitachiAcMaxTemp);
      temp = MAX(temp, kHitachiAcMinTemp);
  }
  Hitachi_->Temp = (uint8_t)reverseBits((uint64_t)(temp << 1), 8);
  if (temp == kHitachiAcMinTemp) {
    Hitachi_->raw[9] = 0x90;
  }
  else {
    Hitachi_->raw[9] = 0x10;
  }
}

uint8_t hitachiAcGetFan(HitachiProtocol *Hitachi_) {
  return (uint8_t)reverseBits(Hitachi_->Fan, 8);
}

void hitachiAcSetFan(HitachiProtocol *Hitachi_, const uint8_t speed) {
  uint8_t fanmin = kHitachiAcFanAuto;
  uint8_t fanmax = kHitachiAcFanHigh;
  switch (hitachiAcGetMode(Hitachi_)) {
    case kHitachiAcDry:
      fanmin = kHitachiAcFanLow;
      fanmax = kHitachiAcFanLow + 1;
      break;
    case kHitachiAcFan:
      fanmin = kHitachiAcFanLow;
      break;
  }
  uint8_t newspeed = MAX(speed, fanmin);
  newspeed = MIN(newspeed, fanmax);
  Hitachi_->Fan = (uint8_t)reverseBits(newspeed, 8);
}

bool hitachiAcGetSwingVertical(HitachiProtocol *Hitachi_) {
  return Hitachi_->SwingV;
}
void hitachiAcSetSwingVertical(HitachiProtocol *Hitachi_, const bool on) {
  Hitachi_->SwingV = on;
}
bool hitachiAcGetSwingHorizontal(HitachiProtocol *Hitachi_) {
  return Hitachi_->SwingH;
}
void hitachiAcSetSwingHorizontal(HitachiProtocol *Hitachi_, const bool on) {
  Hitachi_->SwingH = on;
}

uint8_t hitachiAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHitachiAcCool;
    case kHeatOpMode: return kHitachiAcHeat;
    case kDryOpMode:  return kHitachiAcDry;
    case kFanOpMode:  return kHitachiAcFan;
    default:          return kHitachiAcAuto;
  }
}

uint8_t hitachiAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kHitachiAcFanLow;
    case kMediumFanSpeed: return kHitachiAcFanLow + 1;
    case kHighFanSpeed:   return kHitachiAcFanHigh - 1;
    case kMaxFanSpeed:    return kHitachiAcFanHigh;
    default:              return kHitachiAcFanAuto;
  }
}

opmode_t hitachiAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHitachiAcCool: return kCoolOpMode;
    case kHitachiAcHeat: return kHeatOpMode;
    case kHitachiAcDry:  return kDryOpMode;
    case kHitachiAcFan:  return kFanOpMode;
    default:             return kAutoOpMode;
  }
}

fanspeed_t hitachiAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHitachiAcFanHigh:     return kMaxFanSpeed;
    case kHitachiAcFanHigh - 1: return kHighFanSpeed;
    case kHitachiAcFanLow + 1:  return kMediumFanSpeed;
    case kHitachiAcFanLow:      return kLowFanSpeed;
    default:                    return kAutoFanSpeed;
  }
}

state_t hitachiAcToCommon(HitachiProtocol *Hitachi_) {
  state_t result = {};
  result.protocol = HITACHI_AC;
  result.model = -1;
  result.power = Hitachi_->Power;
  result.mode = hitachiAcToCommonMode(hitachiAcGetMode(Hitachi_));
  result.celsius = true;
  result.degrees = hitachiAcGetTemp(Hitachi_);
  result.fanspeed = hitachiAcToCommonFanSpeed(hitachiAcGetFan(Hitachi_));
  result.swingv = Hitachi_->SwingV ? kAutoSwingV : kOffSwingV;
  result.swingh = Hitachi_->SwingH ? kAutoSwingH : kOffSwingH;
  result.quiet = false;
  result.turbo = false;
  result.clean = false;
  result.econo = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void hitachiAcToString(HitachiProtocol *Hitachi_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Hitachi_->Power, kPowerStr, false);
  addModeToString(buf, cap, hitachiAcGetMode(Hitachi_), kHitachiAcAuto,
                  kHitachiAcCool, kHitachiAcHeat, kHitachiAcDry, kHitachiAcFan);
  addTempToString(buf, cap, hitachiAcGetTemp(Hitachi_), true, true);
  addFanToString(buf, cap, hitachiAcGetFan(Hitachi_), kHitachiAcFanHigh,
                 kHitachiAcFanLow, kHitachiAcFanAuto, kHitachiAcFanAuto,
                 kHitachiAcFanMed, kHitachiAcFanHigh);
  addBoolToString(buf, cap, Hitachi_->SwingV, kSwingVStr, true);
  addBoolToString(buf, cap, Hitachi_->SwingH, kSwingHStr, true);
}

void IRHitachiAc1(ir_send_ctx_t *sctx, Hitachi1Protocol *Hitachi1_, const uint16_t pin,
                  const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  hitachiAc1StateReset(Hitachi1_);
}

void hitachiAc1StateReset(Hitachi1Protocol *Hitachi1_) {
  for (uint8_t i = 0; i < kHitachiAc1StateLength; i++) {
      Hitachi1_->raw[i] = 0x00;
  }
  Hitachi1_->raw[0] = 0xB2;
  Hitachi1_->raw[1] = 0xAE;
  Hitachi1_->raw[2] = 0x4D;
  Hitachi1_->raw[3] = 0x91;
  Hitachi1_->raw[4] = 0xF0;
  Hitachi1_->raw[5] = 0xE1;
  Hitachi1_->raw[6] = 0xA4;
  Hitachi1_->raw[11] = 0x61;
  Hitachi1_->raw[12] = 0x24;
}

void hitachiAc1Begin(void) { return; }

uint8_t hitachiAc1CalcChecksum(const uint8_t state[], const uint16_t length) {
  uint8_t sum = 0;
  for (uint16_t i = kHitachiAc1ChecksumStartByte; i < length - 1; i++) {
    sum += (uint8_t)reverseBits(GETBITS8(state[i], kLowNibble, kNibbleSize),
                                kNibbleSize);
    sum += (uint8_t)reverseBits(GETBITS8(state[i], kHighNibble, kNibbleSize),
                                kNibbleSize);
  }
  return (uint8_t)reverseBits(sum, 8);
}

void hitachiAc1ChecksumInternal(Hitachi1Protocol *Hitachi1_,
                                       const uint16_t length) {
  Hitachi1_->Sum = hitachiAc1CalcChecksum(Hitachi1_->raw, length);
}

bool hitachiAc1ValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return true;
  }
  return state[length - 1] == hitachiAc1CalcChecksum(state, length);
}

void hitachiAc1GetRaw(Hitachi1Protocol *Hitachi1_, uint8_t *output) {
  hitachiAc1ChecksumInternal(Hitachi1_, kHitachiAc1StateLength);

  memcpy(output, Hitachi1_->raw, kHitachiAc1StateLength);
}

void hitachiAc1SetRaw(Hitachi1Protocol *Hitachi1_, const uint8_t new_code[],
                      const uint16_t length) {
  memcpy(Hitachi1_->raw, new_code, MIN(length, kHitachiAc1StateLength));
}

void hitachiAc1Send(ir_send_ctx_t *sctx, Hitachi1Protocol *Hitachi1_, const uint16_t repeat) {
  uint8_t tmp[kHitachiAc1StateLength];

  hitachiAc1GetRaw(Hitachi1_, tmp);

  sendHitachiAC1(sctx, tmp, kHitachiAc1StateLength, repeat);
  hitachiAc1SetPowerToggle(Hitachi1_, false);
  hitachiAc1SetSwingToggle(Hitachi1_, false);
}

hitachi_ac1_remote_model_t hitachiAc1GetModel(Hitachi1Protocol *Hitachi1_) {
  switch (Hitachi1_->Model) {
    case kHitachiAc1Model_B: return R_LT0541_HTA_B;
    default:                 return R_LT0541_HTA_A;
  }
}

void hitachiAc1SetModel(Hitachi1Protocol *Hitachi1_,
                        const hitachi_ac1_remote_model_t model) {
  uint8_t value = 0;
  switch (model) {
    case R_LT0541_HTA_B: value = kHitachiAc1Model_B; break;
    default:             value = kHitachiAc1Model_A;
  }
  Hitachi1_->Model = value;
}

bool hitachiAc1GetPower(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->Power;
}

void hitachiAc1SetPower(Hitachi1Protocol *Hitachi1_, const bool on) {
  if (on != Hitachi1_->Power) {
      hitachiAc1SetPowerToggle(Hitachi1_, true);
  }
  Hitachi1_->Power = on;
}

bool hitachiAc1GetPowerToggle(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->PowerToggle;
}
void hitachiAc1SetPowerToggle(Hitachi1Protocol *Hitachi1_, const bool on) {
  Hitachi1_->PowerToggle = on;
}

void hitachiAc1On(Hitachi1Protocol *Hitachi1_) {
  hitachiAc1SetPower(Hitachi1_, true);
}
void hitachiAc1Off(Hitachi1Protocol *Hitachi1_) {
  hitachiAc1SetPower(Hitachi1_, false);
}

uint8_t hitachiAc1GetMode(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->Mode;
}

void hitachiAc1SetMode(Hitachi1Protocol *Hitachi1_, const uint8_t mode) {
  switch (mode) {
    case kHitachiAc1Auto:
      hitachiAc1SetTemp(Hitachi1_, kHitachiAc1TempAuto);
      __attribute__((fallthrough));
    case kHitachiAc1Fan:
    case kHitachiAc1Heat:
    case kHitachiAc1Cool:
    case kHitachiAc1Dry:
      Hitachi1_->Mode = mode;
      break;
    default:
      hitachiAc1SetTemp(Hitachi1_, kHitachiAc1TempAuto);
      Hitachi1_->Mode = kHitachiAc1Auto;
      break;
  }
  hitachiAc1SetSleep(Hitachi1_, Hitachi1_->Sleep);
  hitachiAc1SetFan(Hitachi1_, Hitachi1_->Fan, false);
}

uint8_t hitachiAc1GetTemp(Hitachi1Protocol *Hitachi1_) {
  return (uint8_t)reverseBits(Hitachi1_->Temp, kHitachiAc1TempSize) +
         kHitachiAc1TempDelta;
}

void hitachiAc1SetTemp(Hitachi1Protocol *Hitachi1_, const uint8_t celsius) {
  if (Hitachi1_->Mode == kHitachiAc1Auto) {
      return;
  }
  uint8_t temp = MIN(celsius, kHitachiAcMaxTemp);
  temp = MAX(temp, kHitachiAcMinTemp);
  temp -= kHitachiAc1TempDelta;
  temp = (uint8_t)reverseBits(temp, kHitachiAc1TempSize);
  Hitachi1_->Temp = temp;
}

uint8_t hitachiAc1GetFan(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->Fan;
}

void hitachiAc1SetFan(Hitachi1Protocol *Hitachi1_, const uint8_t speed,
                      const bool force) {
  (void)force;
  switch (Hitachi1_->Mode) {
    case kHitachiAc1Dry:
      Hitachi1_->Fan = kHitachiAc1FanLow;
      return;
    case kHitachiAc1Auto:
      Hitachi1_->Fan = kHitachiAc1FanAuto;
      return;
    case kHitachiAc1Heat:
    case kHitachiAc1Fan:
      if (speed == kHitachiAc1FanAuto || Hitachi1_->Fan == kHitachiAc1FanAuto) {
        Hitachi1_->Fan = kHitachiAc1FanLow;
      }
      return;
  }

  switch (speed) {
    case kHitachiAc1FanAuto:
    case kHitachiAc1FanHigh:
    case kHitachiAc1FanMed:
    case kHitachiAc1FanLow:
      Hitachi1_->Fan = speed;
      break;
    default: Hitachi1_->Fan = kHitachiAc1FanAuto;
  }
}

bool hitachiAc1GetSwingToggle(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->SwingToggle;
}
void hitachiAc1SetSwingToggle(Hitachi1Protocol *Hitachi1_, const bool toggle) {
  Hitachi1_->SwingToggle = toggle;
}

bool hitachiAc1GetSwingV(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->SwingV;
}
void hitachiAc1SetSwingV(Hitachi1Protocol *Hitachi1_, const bool on) {
  Hitachi1_->SwingV = on;
}
bool hitachiAc1GetSwingH(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->SwingH;
}
void hitachiAc1SetSwingH(Hitachi1Protocol *Hitachi1_, const bool on) {
  Hitachi1_->SwingH = on;
}

uint8_t hitachiAc1GetSleep(Hitachi1Protocol *Hitachi1_) {
  return Hitachi1_->Sleep;
}

void hitachiAc1SetSleep(Hitachi1Protocol *Hitachi1_, const uint8_t mode) {
  switch (Hitachi1_->Mode) {
    case kHitachiAc1Auto:
    case kHitachiAc1Cool:
      Hitachi1_->Sleep = MIN(mode, kHitachiAc1Sleep4);
      break;
    default:
      Hitachi1_->Sleep = kHitachiAc1SleepOff;
  }
}

void hitachiAc1SetOnTimer(Hitachi1Protocol *Hitachi1_, const uint16_t mins) {
  const uint16_t mins_lsb = (uint16_t)reverseBits(mins, kHitachiAc1TimerSize);
  Hitachi1_->OnTimerLow = GETBITS16(mins_lsb, 8, 8);
  Hitachi1_->OnTimerHigh = GETBITS16(mins_lsb, 0, 8);
}

uint16_t hitachiAc1GetOnTimer(Hitachi1Protocol *Hitachi1_) {
  return (uint16_t)reverseBits(
      (Hitachi1_->OnTimerLow << 8) | Hitachi1_->OnTimerHigh,
      kHitachiAc1TimerSize);
}

void hitachiAc1SetOffTimer(Hitachi1Protocol *Hitachi1_, const uint16_t mins) {
  const uint16_t mins_lsb = (uint16_t)reverseBits(mins, kHitachiAc1TimerSize);
  Hitachi1_->OffTimerLow = GETBITS16(mins_lsb, 8, 8);
  Hitachi1_->OffTimerHigh = GETBITS16(mins_lsb, 0, 8);
}

uint16_t hitachiAc1GetOffTimer(Hitachi1Protocol *Hitachi1_) {
  return (uint16_t)reverseBits(
      (Hitachi1_->OffTimerLow << 8) | Hitachi1_->OffTimerHigh,
      kHitachiAc1TimerSize);
}

uint8_t hitachiAc1ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHitachiAc1Cool;
    case kHeatOpMode: return kHitachiAc1Heat;
    case kDryOpMode:  return kHitachiAc1Dry;
    case kFanOpMode:  return kHitachiAc1Fan;
    default:          return kHitachiAc1Auto;
  }
}

uint8_t hitachiAc1ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kHitachiAc1FanLow;
    case kMediumFanSpeed: return kHitachiAc1FanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kHitachiAc1FanHigh;
    default:              return kHitachiAc1FanAuto;
  }
}

opmode_t hitachiAc1ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHitachiAc1Cool: return kCoolOpMode;
    case kHitachiAc1Heat: return kHeatOpMode;
    case kHitachiAc1Dry:  return kDryOpMode;
    case kHitachiAc1Fan:  return kFanOpMode;
    default:              return kAutoOpMode;
  }
}

fanspeed_t hitachiAc1ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHitachiAc1FanHigh: return kMaxFanSpeed;
    case kHitachiAc1FanMed:  return kMediumFanSpeed;
    case kHitachiAc1FanLow:  return kLowFanSpeed;
    default:                 return kAutoFanSpeed;
  }
}

state_t hitachiAc1ToCommon(Hitachi1Protocol *Hitachi1_) {
  state_t result = {};
  result.protocol = HITACHI_AC1;
  result.model = hitachiAc1GetModel(Hitachi1_);
  result.power = Hitachi1_->Power;
  result.mode = hitachiAc1ToCommonMode(Hitachi1_->Mode);
  result.celsius = true;
  result.degrees = hitachiAc1GetTemp(Hitachi1_);
  result.fanspeed = hitachiAc1ToCommonFanSpeed(Hitachi1_->Fan);
  result.swingv = Hitachi1_->SwingV ? kAutoSwingV : kOffSwingV;
  result.swingh = Hitachi1_->SwingH ? kAutoSwingH : kOffSwingH;
  result.sleep = Hitachi1_->Sleep ? 0 : -1;
  result.quiet = false;
  result.turbo = false;
  result.clean = false;
  result.econo = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void hitachiAc1ToString(Hitachi1Protocol *Hitachi1_, char *buf, size_t cap) {
  addModelToString(buf, cap, HITACHI_AC1, hitachiAc1GetModel(Hitachi1_), false);
  addBoolToString(buf, cap, Hitachi1_->Power, kPowerStr, true);
  addBoolToString(buf, cap, Hitachi1_->PowerToggle, kPowerToggleStr, true);
  addModeToString(buf, cap, Hitachi1_->Mode, kHitachiAc1Auto, kHitachiAc1Cool,
                  kHitachiAc1Heat, kHitachiAc1Dry, kHitachiAc1Fan);
  addTempToString(buf, cap, hitachiAc1GetTemp(Hitachi1_), true, true);
  addFanToString(buf, cap, Hitachi1_->Fan, kHitachiAc1FanHigh, kHitachiAc1FanLow,
                 kHitachiAc1FanAuto, kHitachiAc1FanAuto, kHitachiAc1FanMed,
                 kHitachiAc1FanHigh);
  addBoolToString(buf, cap, Hitachi1_->SwingToggle, kSwingVToggleStr, true);
  addBoolToString(buf, cap, Hitachi1_->SwingV, kSwingVStr, true);
  addBoolToString(buf, cap, Hitachi1_->SwingH, kSwingHStr, true);
  if (Hitachi1_->Sleep) {
    addIntToString(buf, cap, Hitachi1_->Sleep, kSleepStr, true);
  }
  else {
    addLabeledString(buf, cap, kOffStr, kSleepStr, true);
  }
  {
    uint16_t mins = hitachiAc1GetOnTimer(Hitachi1_);
    if (mins) {
      minsToString(buf, cap, mins);
    }
    else {
      addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
    }
  }
  {
    uint16_t mins = hitachiAc1GetOffTimer(Hitachi1_);
    if (mins) {
      minsToString(buf, cap, mins);
    }
    else {
      addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
    }
  }
}

void IRHitachiAc424(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t pin,
                    const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  hitachiAc424StateReset(Hitachi424_);
}

void hitachiAc424StateReset(Hitachi424Protocol *Hitachi424_) {
  for (uint8_t i = 0; i < kHitachiAc424StateLength; i++) {
    Hitachi424_->raw[i] = 0x00;
  }
  Hitachi424_->raw[0]  = 0x01;
  Hitachi424_->raw[1]  = 0x10;
  Hitachi424_->raw[3]  = 0x40;
  Hitachi424_->raw[5]  = 0xFF;
  Hitachi424_->raw[7]  = 0xCC;
  Hitachi424_->raw[27] = 0xE1;
  Hitachi424_->raw[33] = 0x80;
  Hitachi424_->raw[35] = 0x03;
  Hitachi424_->raw[37] = 0x01;
  Hitachi424_->raw[39] = 0x88;
  Hitachi424_->raw[45] = 0xFF;
  Hitachi424_->raw[47] = 0xFF;
  Hitachi424_->raw[49] = 0xFF;
  Hitachi424_->raw[51] = 0xFF;
  Hitachi424_->previoustemp = 0;

  hitachiAc424SetTemp(Hitachi424_, 23, true);
  hitachiAc424SetPower(Hitachi424_, true);
  hitachiAc424SetMode(Hitachi424_, kHitachiAc424Cool);
  hitachiAc424SetFan(Hitachi424_, kHitachiAc424FanAuto);
}

void hitachiAc424SetInvertedStates(Hitachi424Protocol *Hitachi424_) {
  invertBytePairs(Hitachi424_->raw + 3, kHitachiAc424StateLength - 3);
}

void hitachiAc424Begin(void) { return; }

void hitachiAc424GetRaw(Hitachi424Protocol *Hitachi424_, uint8_t *output) {
  hitachiAc424SetInvertedStates(Hitachi424_);

  memcpy(output, Hitachi424_->raw, kHitachiAc424StateLength);
}

void hitachiAc424SetRaw(Hitachi424Protocol *Hitachi424_,
                        const uint8_t new_code[], const uint16_t length) {
  memcpy(Hitachi424_->raw, new_code, MIN(length, kHitachiAc424StateLength));
}

void hitachiAc424Send(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t repeat) {
  uint8_t tmp[kHitachiAc424StateLength];

  hitachiAc424GetRaw(Hitachi424_, tmp);

  sendHitachiAc424(sctx, tmp, kHitachiAc424StateLength,
                   repeat);
}

bool hitachiAc424GetPower(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->Power;
}

void hitachiAc424SetPower(Hitachi424Protocol *Hitachi424_, const bool on) {
  Hitachi424_->Power = on;
  hitachiAc424SetButton(Hitachi424_, kHitachiAc424ButtonPowerMode);
}

void hitachiAc424On(Hitachi424Protocol *Hitachi424_) {
  hitachiAc424SetPower(Hitachi424_, true);
}
void hitachiAc424Off(Hitachi424Protocol *Hitachi424_) {
  hitachiAc424SetPower(Hitachi424_, false);
}

uint8_t hitachiAc424GetMode(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->Mode;
}

void hitachiAc424SetMode(Hitachi424Protocol *Hitachi424_, const uint8_t mode) {
  uint8_t newMode = mode;
  switch (mode) {
    case kHitachiAc424Fan:
      hitachiAc424SetTemp(Hitachi424_, kHitachiAc424FanTemp, false);
      break;
    case kHitachiAc424Heat:
    case kHitachiAc424Cool:
    case kHitachiAc424Dry: break;
    default: newMode = kHitachiAc424Cool;
  }
  Hitachi424_->Mode = newMode;
  if (newMode != kHitachiAc424Fan) {
    hitachiAc424SetTemp(Hitachi424_, Hitachi424_->previoustemp, true);
  }
  hitachiAc424SetFan(Hitachi424_, Hitachi424_->Fan);
  hitachiAc424SetButton(Hitachi424_, kHitachiAc424ButtonPowerMode);
}

uint8_t hitachiAc424GetTemp(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->Temp;
}

void hitachiAc424SetTemp(Hitachi424Protocol *Hitachi424_, const uint8_t celsius,
                         bool setPrevious) {
  uint8_t temp;
  temp = MIN(celsius, kHitachiAc424MaxTemp);
  temp = MAX(temp, kHitachiAc424MinTemp);
  Hitachi424_->Temp = temp;
  if (Hitachi424_->previoustemp > temp) {
    hitachiAc424SetButton(Hitachi424_, kHitachiAc424ButtonTempDown);
  }
  else if (Hitachi424_->previoustemp < temp) {
    hitachiAc424SetButton(Hitachi424_, kHitachiAc424ButtonTempUp);
  }
  if (setPrevious) {
      Hitachi424_->previoustemp = temp;
  }
}

uint8_t hitachiAc424GetFan(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->Fan;
}

void hitachiAc424SetFan(Hitachi424Protocol *Hitachi424_, const uint8_t speed) {
  uint8_t newSpeed = MAX(speed, kHitachiAc424FanMin);
  uint8_t fanMax = kHitachiAc424FanMax;

  if (Hitachi424_->Mode == kHitachiAc424Dry &&
      speed == kHitachiAc424FanAuto) {
    fanMax = kHitachiAc424FanAuto;
  } else if (Hitachi424_->Mode == kHitachiAc424Dry) {
    fanMax = kHitachiAc424FanMaxDry;
  } else if (Hitachi424_->Mode == kHitachiAc424Fan &&
             speed == kHitachiAc424FanAuto) {
    newSpeed = kHitachiAc424FanMin;
  }

  newSpeed = MIN(newSpeed, fanMax);
  if (newSpeed != Hitachi424_->Fan) {
    hitachiAc424SetButton(Hitachi424_, kHitachiAc424ButtonFan);
  }
  Hitachi424_->Fan = newSpeed;
  Hitachi424_->raw[9] = 0x92;
  Hitachi424_->raw[29] = 0x00;

  if (newSpeed == kHitachiAc424FanMin) {
      Hitachi424_->raw[9] = 0x98;
  }
  if (newSpeed == kHitachiAc424FanMax) {
    Hitachi424_->raw[9] = 0xA9;
    Hitachi424_->raw[29] = 0x30;
  }
}

uint8_t hitachiAc424GetButton(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->Button;
}
void hitachiAc424SetButton(Hitachi424Protocol *Hitachi424_,
                           const uint8_t button) {
  Hitachi424_->Button = button;
}

void hitachiAc424SetSwingVToggle(Hitachi424Protocol *Hitachi424_,
                                 const bool on) {
  uint8_t button = Hitachi424_->Button;
  if (on) {
    button = kHitachiAc424ButtonSwingV;
  }
  else if (button == kHitachiAc424ButtonSwingV) {
    button = kHitachiAc424ButtonPowerMode;
  }
  hitachiAc424SetButton(Hitachi424_, button);
}

bool hitachiAc424GetSwingVToggle(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->Button == kHitachiAc424ButtonSwingV;
}

uint8_t hitachiAc424ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHitachiAc424Cool;
    case kHeatOpMode: return kHitachiAc424Heat;
    case kDryOpMode:  return kHitachiAc424Dry;
    case kFanOpMode:  return kHitachiAc424Fan;
    default:          return kHitachiAc424Cool;
  }
}

uint8_t hitachiAc424ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kHitachiAc424FanMin;
    case kLowFanSpeed:    return kHitachiAc424FanLow;
    case kMediumFanSpeed: return kHitachiAc424FanMedium;
    case kHighFanSpeed:   return kHitachiAc424FanHigh;
    case kMaxFanSpeed:    return kHitachiAc424FanMax;
    default:              return kHitachiAc424FanAuto;
  }
}

opmode_t hitachiAc424ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHitachiAc424Cool: return kCoolOpMode;
    case kHitachiAc424Heat: return kHeatOpMode;
    case kHitachiAc424Dry:  return kDryOpMode;
    case kHitachiAc424Fan:  return kFanOpMode;
    default:                return kCoolOpMode;
  }
}

fanspeed_t hitachiAc424ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHitachiAc424FanMax:    return kMaxFanSpeed;
    case kHitachiAc424FanHigh:   return kHighFanSpeed;
    case kHitachiAc424FanMedium: return kMediumFanSpeed;
    case kHitachiAc424FanLow:    return kLowFanSpeed;
    case kHitachiAc424FanMin:    return kMinFanSpeed;
    default:                     return kAutoFanSpeed;
  }
}

state_t hitachiAc424ToCommon(Hitachi424Protocol *Hitachi424_) {
  state_t result = {};
  result.protocol = HITACHI_AC424;
  result.model = -1;
  result.power = hitachiAc424GetPower(Hitachi424_);
  result.mode = hitachiAc424ToCommonMode(Hitachi424_->Mode);
  result.celsius = true;
  result.degrees = Hitachi424_->Temp;
  result.fanspeed = hitachiAc424ToCommonFanSpeed(Hitachi424_->Fan);
  result.swingv = hitachiAc424GetSwingVToggle(Hitachi424_) ? kAutoSwingV
                                                           : kOffSwingV;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.turbo = false;
  result.clean = false;
  result.econo = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void hitachiAc424ToStringInner(Hitachi424Protocol *Hitachi424_,
                               char *buf, size_t cap) {
  addBoolToString(buf, cap, hitachiAc424GetPower(Hitachi424_), kPowerStr, false);
  addModeToString(buf, cap, Hitachi424_->Mode, 0, kHitachiAc424Cool,
                  kHitachiAc424Heat, kHitachiAc424Dry, kHitachiAc424Fan);
  addTempToString(buf, cap, Hitachi424_->Temp, true, true);
  addIntToString(buf, cap, Hitachi424_->Fan, kFanStr, true);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  switch (Hitachi424_->Fan) {
    case kHitachiAc424FanAuto:
      addLabeledString(buf, cap, kAutoStr, "", false); break;
    case kHitachiAc424FanMax:
      addLabeledString(buf, cap, kMaxStr, "", false); break;
    case kHitachiAc424FanHigh:
      addLabeledString(buf, cap, kHighStr, "", false); break;
    case kHitachiAc424FanMedium:
      addLabeledString(buf, cap, kMedStr, "", false); break;
    case kHitachiAc424FanLow:
      addLabeledString(buf, cap, kLowStr, "", false); break;
    case kHitachiAc424FanMin:
      addLabeledString(buf, cap, kMinStr, "", false); break;
    default:
      addLabeledString(buf, cap, kUnknownStr, "", false);
  }
  addLabeledString(buf, cap, ")", "", false);
  addIntToString(buf, cap, Hitachi424_->Button, kButtonStr, true);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  switch (Hitachi424_->Button) {
    case kHitachiAc424ButtonPowerMode:
      addLabeledString(buf, cap, kPowerStr, "", false);
      addLabeledString(buf, cap, "/", "", false);
      addLabeledString(buf, cap, kModeStr, "", false);
      break;
    case kHitachiAc424ButtonFan:
      addLabeledString(buf, cap, kFanStr, "", false); break;
    case kHitachiAc424ButtonSwingV:
      addLabeledString(buf, cap, kSwingVStr, "", false); break;
    case kHitachiAc344ButtonSwingH:
      addLabeledString(buf, cap, kSwingHStr, "", false); break;
    case kHitachiAc424ButtonTempDown:
      addLabeledString(buf, cap, kTempDownStr, "", false); break;
    case kHitachiAc424ButtonTempUp:
      addLabeledString(buf, cap, kTempUpStr, "", false); break;
    default:
      addLabeledString(buf, cap, kUnknownStr, "", false);
  }
  addLabeledString(buf, cap, ")", "", false);
}

void hitachiAc424ToString(Hitachi424Protocol *Hitachi424_, char *buf, size_t cap) {
  hitachiAc424ToStringInner(Hitachi424_, buf, cap);
  addBoolToString(buf, cap, hitachiAc424GetSwingVToggle(Hitachi424_),
                  kSwingVToggleStr, true);
}

void IRHitachiAc3(ir_send_ctx_t *sctx, Hitachi3Protocol *Hitachi3_, const uint16_t pin,
                  const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  hitachiAc3StateReset(Hitachi3_);
}

void hitachiAc3StateReset(Hitachi3Protocol *Hitachi3_) {
  for (uint8_t i = 0; i < kHitachiAc3StateLength; i++) {
    Hitachi3_->raw[i] = 0x00;
  }
  Hitachi3_->raw[0]  = 0x01;
  Hitachi3_->raw[1]  = 0x10;
  Hitachi3_->raw[3]  = 0x40;
  Hitachi3_->raw[5]  = 0xFF;
  Hitachi3_->raw[7]  = 0xE8;
  Hitachi3_->raw[9]  = 0x89;
  Hitachi3_->raw[11] = 0x0B;
  Hitachi3_->raw[13] = 0x3F;
  Hitachi3_->raw[15] = 0x15;
  Hitachi3_->raw[21] = 0x4B;
  Hitachi3_->raw[23] = 0x18;
  if (kHitachiAc3StateLength > 3) {
    invertBytePairs(Hitachi3_->raw + 3, kHitachiAc3StateLength - 3);
  }
}

bool hitachiAc3HasInvertedStates(const uint8_t state[], const uint16_t length) {
  return (length <= 3 || checkInvertedBytePairs(state + 3, length - 3));
}

void hitachiAc3Begin(void) { return; }

void hitachiAc3GetRaw(Hitachi3Protocol *Hitachi3_, uint8_t *output) {
  if (kHitachiAc3StateLength > 3) {
    invertBytePairs(Hitachi3_->raw + 3, kHitachiAc3StateLength - 3);
  }

  memcpy(output, Hitachi3_->raw, kHitachiAc3StateLength);
}

void hitachiAc3SetRaw(Hitachi3Protocol *Hitachi3_, const uint8_t new_code[],
                      const uint16_t length) {
  memcpy(Hitachi3_->raw, new_code, MIN(length, kHitachiAc3StateLength));
}

void hitachiAc3Send(ir_send_ctx_t *sctx, Hitachi3Protocol *Hitachi3_, const uint16_t repeat) {
  uint8_t tmp[kHitachiAc3StateLength];

  hitachiAc3GetRaw(Hitachi3_, tmp);

  sendHitachiAc3(sctx, tmp, kHitachiAc3StateLength, repeat);
}

void IRHitachiAc344(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t pin,
                    const bool inverted, const bool use_modulation) {
  IRHitachiAc424(sctx, Hitachi424_, pin, inverted, use_modulation);
  hitachiAc344StateReset(Hitachi424_);
}

void hitachiAc344StateReset(Hitachi424Protocol *Hitachi424_) {
  hitachiAc424StateReset(Hitachi424_);
  Hitachi424_->raw[37] = 0x00;
  Hitachi424_->raw[39] = 0x00;
}

void hitachiAc344Send(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t repeat) {
  uint8_t tmp[kHitachiAc424StateLength];
  hitachiAc424GetRaw(Hitachi424_, tmp);
  sendHitachiAc344(sctx, tmp, kHitachiAc344StateLength,
                   repeat);
}

void hitachiAc344SetRaw(Hitachi424Protocol *Hitachi424_,
                        const uint8_t new_code[], const uint16_t length) {
  memcpy(Hitachi424_->raw, new_code, MIN(length, kHitachiAc344StateLength));
}

void hitachiAc344SetSwingV(Hitachi424Protocol *Hitachi424_, const bool on) {
  hitachiAc424SetSwingVToggle(Hitachi424_, on);
  Hitachi424_->SwingV = on;
}

bool hitachiAc344GetSwingV(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->SwingV;
}

void hitachiAc344SetSwingH(Hitachi424Protocol *Hitachi424_,
                           const uint8_t position) {
  if (position > kHitachiAc344SwingHLeftMax) {
    Hitachi424_->SwingH = kHitachiAc344SwingHMiddle;
  }
  else {
    Hitachi424_->SwingH = position;
  }
  hitachiAc424SetButton(Hitachi424_, kHitachiAc344ButtonSwingH);
}

uint8_t hitachiAc344GetSwingH(Hitachi424Protocol *Hitachi424_) {
  return Hitachi424_->SwingH;
}

uint8_t hitachiAc344ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kAutoSwingH:     return kHitachiAc344SwingHAuto;
    case kLeftMaxSwingH:  return kHitachiAc344SwingHLeftMax;
    case kLeftSwingH:     return kHitachiAc344SwingHLeft;
    case kRightSwingH:    return kHitachiAc344SwingHRight;
    case kRightMaxSwingH: return kHitachiAc344SwingHRightMax;
    default:              return kHitachiAc344SwingHMiddle;
  }
}

swingh_t hitachiAc344ToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kHitachiAc344SwingHLeftMax:  return kLeftMaxSwingH;
    case kHitachiAc344SwingHLeft:     return kLeftSwingH;
    case kHitachiAc344SwingHRight:    return kRightSwingH;
    case kHitachiAc344SwingHRightMax: return kRightMaxSwingH;
    case kHitachiAc344SwingHAuto:     return kAutoSwingH;
    default:                          return kOffSwingH;
  }
}

state_t hitachiAc344ToCommon(Hitachi424Protocol *Hitachi424_) {
  state_t result = hitachiAc424ToCommon(Hitachi424_);
  result.protocol = HITACHI_AC344;
  result.swingv = Hitachi424_->SwingV ? kAutoSwingV : kOffSwingV;
  result.swingh = hitachiAc344ToCommonSwingH(Hitachi424_->SwingH);
  return result;
}

void hitachiAc344ToString(Hitachi424Protocol *Hitachi424_, char *buf, size_t cap) {
  hitachiAc424ToStringInner(Hitachi424_, buf, cap);
  addBoolToString(buf, cap, Hitachi424_->SwingV, kSwingVStr, true);
  addIntToString(buf, cap, Hitachi424_->SwingH, kSwingHStr, true);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  switch (Hitachi424_->SwingH) {
    case kHitachiAc344SwingHLeftMax:
      addLabeledString(buf, cap, kLeftMaxStr, "", false); break;
    case kHitachiAc344SwingHLeft:
      addLabeledString(buf, cap, kLeftStr, "", false); break;
    case kHitachiAc344SwingHMiddle:
      addLabeledString(buf, cap, kMiddleStr, "", false); break;
    case kHitachiAc344SwingHRight:
      addLabeledString(buf, cap, kRightStr, "", false); break;
    case kHitachiAc344SwingHRightMax:
      addLabeledString(buf, cap, kRightMaxStr, "", false); break;
    case kHitachiAc344SwingHAuto:
      addLabeledString(buf, cap, kAutoStr, "", false); break;
    default:
      addLabeledString(buf, cap, kUnknownStr, "", false);
  }
  addLabeledString(buf, cap, ")", "", false);
}

void IRHitachiAc264(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t pin,
                    const bool inverted, const bool use_modulation) {
  IRHitachiAc424(sctx, Hitachi424_, pin, inverted, use_modulation);
  hitachiAc264StateReset(Hitachi424_);
}

void hitachiAc264StateReset(Hitachi424Protocol *Hitachi424_) {
  hitachiAc424StateReset(Hitachi424_);
  Hitachi424_->raw[9] = 0x92;
  Hitachi424_->raw[27] = 0xC1;
}

void hitachiAc264Send(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t repeat) {
  uint8_t tmp[kHitachiAc424StateLength];
  hitachiAc424GetRaw(Hitachi424_, tmp);
  sendHitachiAc264(sctx, tmp, kHitachiAc264StateLength,
                   repeat);
}

void hitachiAc264SetRaw(Hitachi424Protocol *Hitachi424_,
                        const uint8_t new_code[], const uint16_t length) {
  memcpy(Hitachi424_->raw, new_code, MIN(length, kHitachiAc264StateLength));
}

void hitachiAc264SetFan(Hitachi424Protocol *Hitachi424_, const uint8_t speed) {
  switch (speed) {
    case kHitachiAc264FanMin:
    case kHitachiAc264FanMedium:
    case kHitachiAc264FanHigh:
    case kHitachiAc264FanAuto:
      Hitachi424_->Fan = speed;
      break;
    default:
      hitachiAc264SetFan(Hitachi424_, kHitachiAc264FanAuto);
  }
}

uint8_t hitachiAc264ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kHitachiAc264FanMin;
    case kMediumFanSpeed: return kHitachiAc264FanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kHitachiAc424FanHigh;
    default:              return kHitachiAc424FanAuto;
  }
}

fanspeed_t hitachiAc264ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHitachiAc264FanHigh:   return kHighFanSpeed;
    case kHitachiAc264FanMedium: return kMediumFanSpeed;
    case kHitachiAc264FanMin:    return kMinFanSpeed;
    default:                     return kAutoFanSpeed;
  }
}

state_t hitachiAc264ToCommon(Hitachi424Protocol *Hitachi424_) {
  state_t result = hitachiAc424ToCommon(Hitachi424_);
  result.protocol = HITACHI_AC264;
  result.swingv = kOffSwingV;
  return result;
}

void hitachiAc264ToString(Hitachi424Protocol *Hitachi424_, char *buf, size_t cap) {
  hitachiAc424ToStringInner(Hitachi424_, buf, cap);
}

void IRHitachiAc296(ir_send_ctx_t *sctx, HitachiAC296Protocol *Hitachi296_, const uint16_t pin,
                    const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  hitachiAc296StateReset(Hitachi296_);
}

void hitachiAc296StateReset(HitachiAC296Protocol *Hitachi296_) {
  Hitachi296_->raw[0] = 0x01;
  Hitachi296_->raw[1] = 0x10;
  Hitachi296_->raw[2] = 0x00;

  Hitachi296_->raw[3] = 0x40;
  Hitachi296_->raw[5] = 0xFF;
  Hitachi296_->raw[7] = 0xCC;
  Hitachi296_->raw[9] = 0x92;
  Hitachi296_->raw[11] = 0x43;
  Hitachi296_->raw[15] = 0x00;
  Hitachi296_->raw[17] = 0x00;
  Hitachi296_->raw[19] = 0x00;
  Hitachi296_->raw[21] = 0x00;
  Hitachi296_->raw[23] = 0x00;
  Hitachi296_->raw[27] = 0xF1;
  Hitachi296_->raw[29] = 0x00;
  Hitachi296_->raw[31] = 0x00;
  Hitachi296_->raw[33] = 0x00;
  Hitachi296_->raw[35] = 0x03;

  hitachiAc296SetTemp(Hitachi296_, 24);
  hitachiAc296SetMode(Hitachi296_, kHitachiAc296Heat);
  hitachiAc296SetFan(Hitachi296_, kHitachiAc296FanAuto);

  invertBytePairs(Hitachi296_->raw + 3, kHitachiAc296StateLength - 3);
}

bool hitachiAc296HasInvertedStates(const uint8_t state[],
                                   const uint16_t length) {
  return hitachiAc3HasInvertedStates(state, length);
}

void hitachiAc296Begin(void) { return; }

void hitachiAc296Send(ir_send_ctx_t *sctx, HitachiAC296Protocol *Hitachi296_,
                      const uint16_t repeat) {
  uint8_t tmp[kHitachiAc296StateLength];

  hitachiAc296GetRaw(Hitachi296_, tmp);

  sendHitachiAc296(sctx, tmp, kHitachiAc296StateLength,
                   repeat);
}

bool hitachiAc296GetPower(HitachiAC296Protocol *Hitachi296_) {
  return Hitachi296_->Power;
}
void hitachiAc296SetPower(HitachiAC296Protocol *Hitachi296_, const bool on) {
  Hitachi296_->Power = on;
}
void hitachiAc296On(HitachiAC296Protocol *Hitachi296_) {
  hitachiAc296SetPower(Hitachi296_, true);
}
void hitachiAc296Off(HitachiAC296Protocol *Hitachi296_) {
  hitachiAc296SetPower(Hitachi296_, false);
}

uint8_t hitachiAc296GetMode(HitachiAC296Protocol *Hitachi296_) {
  return Hitachi296_->Mode;
}

void hitachiAc296SetMode(HitachiAC296Protocol *Hitachi296_,
                         const uint8_t mode) {
  switch (mode) {
    case kHitachiAc296Heat:
    case kHitachiAc296Cool:
    case kHitachiAc296Dehumidify:
    case kHitachiAc296AutoDehumidifying:
    case kHitachiAc296Auto:
      Hitachi296_->Mode = mode;
      hitachiAc296SetTemp(Hitachi296_, hitachiAc296GetTemp(Hitachi296_));
      break;
    default:
      hitachiAc296SetMode(Hitachi296_, kHitachiAc296Auto);
  }
}

uint8_t hitachiAc296ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kHitachiAc296Cool;
    case kHeatOpMode: return kHitachiAc296Heat;
    case kDryOpMode:  return kHitachiAc296Dehumidify;
    default:          return kHitachiAc296Auto;
  }
}

opmode_t hitachiAc296ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kHitachiAc296DryCool:
    case kHitachiAc296Cool:              return kCoolOpMode;
    case kHitachiAc296Heat:              return kHeatOpMode;
    case kHitachiAc296AutoDehumidifying:
    case kHitachiAc296Dehumidify:        return kDryOpMode;
    default:                             return kAutoOpMode;
  }
}

uint8_t hitachiAc296GetTemp(HitachiAC296Protocol *Hitachi296_) {
  return Hitachi296_->Temp;
}

void hitachiAc296SetTemp(HitachiAC296Protocol *Hitachi296_,
                         const uint8_t celsius) {
  uint8_t temp = celsius;
  if (hitachiAc296GetMode(Hitachi296_) == kHitachiAc296Auto) {
    temp = kHitachiAc296TempAuto;
  } else {
    temp = MIN(temp, kHitachiAc296MaxTemp);
    temp = MAX(temp, kHitachiAc296MinTemp);
  }
  Hitachi296_->Temp = temp;
}

uint8_t hitachiAc296GetFan(HitachiAC296Protocol *Hitachi296_) {
  return Hitachi296_->Fan;
}

void hitachiAc296SetFan(HitachiAC296Protocol *Hitachi296_,
                        const uint8_t speed) {
  uint8_t newSpeed = MAX(speed, kHitachiAc296FanSilent);
  Hitachi296_->Fan = MIN(newSpeed, kHitachiAc296FanAuto);
}

uint8_t hitachiAc296ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kHitachiAc296FanSilent;
    case kLowFanSpeed:    return kHitachiAc296FanLow;
    case kMediumFanSpeed: return kHitachiAc296FanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kHitachiAc296FanHigh;
    default:              return kHitachiAc296FanAuto;
  }
}

fanspeed_t hitachiAc296ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kHitachiAc296FanHigh:   return kHighFanSpeed;
    case kHitachiAc296FanMedium: return kMediumFanSpeed;
    case kHitachiAc296FanLow:    return kLowFanSpeed;
    case kHitachiAc296FanSilent: return kMinFanSpeed;
    default:                     return kAutoFanSpeed;
  }
}

void hitachiAc296GetRaw(HitachiAC296Protocol *Hitachi296_, uint8_t *output) {
  invertBytePairs(Hitachi296_->raw + 3, kHitachiAc296StateLength - 3);

  memcpy(output, Hitachi296_->raw, kHitachiAc296StateLength);
}

void hitachiAc296SetRaw(HitachiAC296Protocol *Hitachi296_,
                        const uint8_t new_code[], const uint16_t length) {
  memcpy(Hitachi296_->raw, new_code, MIN(length, kHitachiAc296StateLength));
}

state_t hitachiAc296ToCommon(HitachiAC296Protocol *Hitachi296_) {
  state_t result = {};
  result.protocol = HITACHI_AC296;
  result.model = -1;
  result.power = hitachiAc296GetPower(Hitachi296_);
  result.mode = hitachiAc296ToCommonMode(Hitachi296_->Mode);
  result.celsius = true;
  result.degrees = Hitachi296_->Temp;
  result.fanspeed = hitachiAc296ToCommonFanSpeed(Hitachi296_->Fan);
  result.quiet = Hitachi296_->Fan == kHitachiAc296FanSilent;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.turbo = false;
  result.clean = false;
  result.econo = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void hitachiAc296ToString(HitachiAC296Protocol *Hitachi296_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Hitachi296_->Power, kPowerStr, false);
  addModeToString(buf, cap, Hitachi296_->Mode, kHitachiAc296Auto,
                  kHitachiAc296Cool, kHitachiAc296Heat, kHitachiAc1Dry,
                  kHitachiAc296Auto);
  addTempToString(buf, cap, hitachiAc296GetTemp(Hitachi296_), true, true);
  addFanToString(buf, cap, Hitachi296_->Fan, kHitachiAc296FanHigh,
                 kHitachiAc296FanLow, kHitachiAc296FanAuto,
                 kHitachiAc296FanSilent, kHitachiAc296FanMedium,
                 kHitachiAc296FanHigh);
}
