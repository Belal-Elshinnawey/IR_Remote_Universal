// Copyright 2018-2022 David Conran
#include "ir_Carrier.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kCarrierAcHdrMark    8532
#define kCarrierAcHdrSpace   4228
#define kCarrierAcBitMark    628
#define kCarrierAcOneSpace   1320
#define kCarrierAcZeroSpace  532
#define kCarrierAcGap        20000
#define kCarrierAcFreq       38

#define kCarrierAc40HdrMark    8402
#define kCarrierAc40HdrSpace   4166
#define kCarrierAc40BitMark    547
#define kCarrierAc40OneSpace   1540
#define kCarrierAc40ZeroSpace  497
#define kCarrierAc40Gap        150000u

#define kCarrierAc64HdrMark    8940
#define kCarrierAc64HdrSpace   4556
#define kCarrierAc64BitMark    503
#define kCarrierAc64OneSpace   1736
#define kCarrierAc64ZeroSpace  615
#define kCarrierAc64Gap        kDefaultMessageGap

#define kCarrierAc128HdrMark     4600
#define kCarrierAc128HdrSpace    2600
#define kCarrierAc128Hdr2Mark    9300
#define kCarrierAc128Hdr2Space   5000
#define kCarrierAc128BitMark     340
#define kCarrierAc128OneSpace    1000
#define kCarrierAc128ZeroSpace   400
#define kCarrierAc128SectionGap  20600
#define kCarrierAc128InterSpace  6700

uint64_t _invertBits(uint64_t data, uint16_t nbits) {
  uint64_t mask = (nbits >= 64) ? ~(uint64_t)0 : (((uint64_t)1 << nbits) - 1);
  return (~data) & mask;
}

void sendCarrierAC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  for (uint16_t r = 0; r <= repeat; r++) {
    uint64_t temp_data = data;
    reset_ir_data_burst(sctx);
    for (uint16_t i = 0; i < 3; i++) {
      sendGenericMT(sctx, kCarrierAcHdrMark, kCarrierAcHdrSpace,
                    kCarrierAcBitMark, kCarrierAcOneSpace,
                    kCarrierAcBitMark, kCarrierAcZeroSpace,
                    kCarrierAcBitMark, kCarrierAcGap, 0,
                    temp_data, nbits, kCarrierAcFreq, true, 0, 50);
      temp_data = _invertBits(temp_data, nbits);
    }
    send_ir_burst(sctx);
  }
}

bool decodeCarrierAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < ((2 * nbits + kHeader + kFooter) * 3) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kCarrierAcBits) {
      return false;
  }

  uint64_t data = 0;
  uint64_t prev_data = 0;

  for (uint8_t i = 0; i < 3; i++) {
    prev_data = data;
    if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      kCarrierAcHdrMark, kCarrierAcHdrSpace,
                      kCarrierAcBitMark, kCarrierAcOneSpace,
                      kCarrierAcBitMark, kCarrierAcZeroSpace,
                      kCarrierAcBitMark, kCarrierAcGap, true,
                      kUseDefTol, kMarkExcess, true)) {
        return false;
    }

    offset += 2 * nbits + kHeader + kFooter;
    if (strict && i > 0 && prev_data != _invertBits(data, nbits)) {
        return false;
    }
  }

  results->bits = nbits;
  results->value = data;
  results->decode_type = CARRIER_AC;
  results->address = data >> 16;
  results->command = data & 0xFFFF;
  return true;
}

void sendCarrierAC40(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kCarrierAc40HdrMark, kCarrierAc40HdrSpace,
                kCarrierAc40BitMark, kCarrierAc40OneSpace,
                kCarrierAc40BitMark, kCarrierAc40ZeroSpace,
                kCarrierAc40BitMark, kCarrierAc40Gap, 0,
                data, nbits, kCarrierAcFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeCarrierAC40(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - 1 + offset) {
      return false;
  }
  if (strict && nbits != kCarrierAc40Bits) {
      return false;
  }

  if (!matchGeneric64(results->rawbuf + offset, &(results->value),
                    results->rawlen - offset, nbits,
                    kCarrierAc40HdrMark, kCarrierAc40HdrSpace,
                    kCarrierAc40BitMark, kCarrierAc40OneSpace,
                    kCarrierAc40BitMark, kCarrierAc40ZeroSpace,
                    kCarrierAc40BitMark, kCarrierAc40Gap, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->bits = nbits;
  results->decode_type = CARRIER_AC40;
  results->address = 0;
  results->command = 0;
  return true;
}

void sendCarrierAC64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kCarrierAc64HdrMark, kCarrierAc64HdrSpace,
                kCarrierAc64BitMark, kCarrierAc64OneSpace,
                kCarrierAc64BitMark, kCarrierAc64ZeroSpace,
                kCarrierAc64BitMark, kCarrierAc64Gap, 0,
                data, nbits, kCarrierAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeCarrierAC64(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - 1 + offset) {
      return false;
  }
  if (strict && nbits != kCarrierAc64Bits) {
      return false;
  }

  if (!matchGeneric64(results->rawbuf + offset, &(results->value),
                    results->rawlen - offset, nbits,
                    kCarrierAc64HdrMark, kCarrierAc64HdrSpace,
                    kCarrierAc64BitMark, kCarrierAc64OneSpace,
                    kCarrierAc64BitMark, kCarrierAc64ZeroSpace,
                    kCarrierAc64BitMark, kCarrierAc64Gap, true,
                    kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  results->bits = nbits;
  results->decode_type = CARRIER_AC64;
  results->address = 0;
  results->command = 0;
  return true;
}

void sendCarrierAC128(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  if (nbytes <= kCarrierAc128StateLength / 2) {
      return;
  }
  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kCarrierAc128HdrMark, kCarrierAc128HdrSpace,
               kCarrierAc128BitMark, kCarrierAc128OneSpace,
               kCarrierAc128BitMark, kCarrierAc128ZeroSpace,
               kCarrierAc128BitMark, kCarrierAc128SectionGap,
               data, nbytes / 2, kCarrierAcFreq, false, 0, 50);

  add_ir_single_mark(sctx, kCarrierAc128HdrMark, kCarrierAc128InterSpace);

  sendGeneric8(sctx, kCarrierAc128Hdr2Mark, kCarrierAc128Hdr2Space,
               kCarrierAc128BitMark, kCarrierAc128OneSpace,
               kCarrierAc128BitMark, kCarrierAc128ZeroSpace,
               kCarrierAc128BitMark, kCarrierAc128SectionGap,
               data + (nbytes / 2), nbytes / 2, kCarrierAcFreq, false, 0, 50);

  add_ir_single_mark(sctx, kCarrierAc128HdrMark, kDefaultMessageGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeCarrierAC128(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + 2 * kHeader + kFooter) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kCarrierAc128Bits) {
      return false;
  }

  uint16_t used;
  uint16_t pos = 0;
  const uint16_t sectionbits = nbits / 2;

  used = matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, sectionbits,
                     kCarrierAc128HdrMark, kCarrierAc128HdrSpace,
                     kCarrierAc128BitMark, kCarrierAc128OneSpace,
                     kCarrierAc128BitMark, kCarrierAc128ZeroSpace,
                     kCarrierAc128BitMark, kCarrierAc128SectionGap, true,
                     kUseDefTol, kMarkExcess, false);
  if (used == 0) {
      return false;
  }
  offset += used;
  pos += sectionbits / 8;

  if (!matchMark(results->rawbuf[offset++], kCarrierAc128HdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kCarrierAc128InterSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  used = matchGeneric8(results->rawbuf + offset, results->state + pos,
                     results->rawlen - offset, sectionbits,
                     kCarrierAc128Hdr2Mark, kCarrierAc128Hdr2Space,
                     kCarrierAc128BitMark, kCarrierAc128OneSpace,
                     kCarrierAc128BitMark, kCarrierAc128ZeroSpace,
                     kCarrierAc128BitMark, kCarrierAc128SectionGap, true,
                     kUseDefTol, kMarkExcess, false);
  if (used == 0) {
      return false;
  }
  offset += used;

  if (!matchMark(results->rawbuf[offset++], kCarrierAc128HdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kDefaultMessageGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  results->bits = nbits;
  results->decode_type = CARRIER_AC128;
  return true;
}

void IRCarrierAc64(ir_send_ctx_t *sctx, CarrierProtocol *CarrierAc64_, const uint16_t pin,
                   const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  carrierAc64StateReset(CarrierAc64_);
}

void carrierAc64StateReset(CarrierProtocol *CarrierAc64_) {
  CarrierAc64_->raw = 0x109000002C2A5584;
}

uint8_t carrierAc64CalcChecksum(const uint64_t state) {
  uint64_t data = GETBITS64(state,
      kCarrierAc64ChecksumOffset + kCarrierAc64ChecksumSize, kCarrierAc64Bits -
      (kCarrierAc64ChecksumOffset + kCarrierAc64ChecksumSize));
  uint8_t result = 0;
  for (; data; data >>= 4) {
    result += GETBITS64(data, 0, 4);
  }
  return result & 0xF;
}

bool carrierAc64ValidChecksum(const uint64_t state) {
  return (GETBITS64(state, kCarrierAc64ChecksumOffset,
                    kCarrierAc64ChecksumSize) == carrierAc64CalcChecksum(state));
}

void carrierAc64Checksum(CarrierProtocol *CarrierAc64_) {
  CarrierAc64_->Sum = carrierAc64CalcChecksum(CarrierAc64_->raw);
}

void carrierAc64Begin(void) { return; }

void carrierAc64Send(ir_send_ctx_t *sctx, CarrierProtocol *CarrierAc64_, const uint16_t repeat) {
  sendCarrierAC64(sctx, carrierAc64GetRaw(CarrierAc64_), kCarrierAc64Bits, repeat);
}

uint64_t carrierAc64GetRaw(CarrierProtocol *CarrierAc64_) {
  carrierAc64Checksum(CarrierAc64_);
  return CarrierAc64_->raw;
}

void carrierAc64SetRaw(CarrierProtocol *CarrierAc64_, const uint64_t state) {
  CarrierAc64_->raw = state;
}

void carrierAc64SetTemp(CarrierProtocol *CarrierAc64_, const uint8_t temp) {
  uint8_t degrees = MAX(temp, kCarrierAc64MinTemp);
  degrees = MIN(degrees, kCarrierAc64MaxTemp);
  CarrierAc64_->Temp = degrees - kCarrierAc64MinTemp;
}

uint8_t carrierAc64GetTemp(CarrierProtocol *CarrierAc64_) {
  return CarrierAc64_->Temp + kCarrierAc64MinTemp;
}

void carrierAc64SetPower(CarrierProtocol *CarrierAc64_, const bool on) {
  CarrierAc64_->Power = on;
}

bool carrierAc64GetPower(CarrierProtocol *CarrierAc64_) {
  return CarrierAc64_->Power;
}

void carrierAc64On(CarrierProtocol *CarrierAc64_) {
  carrierAc64SetPower(CarrierAc64_, true);
}
void carrierAc64Off(CarrierProtocol *CarrierAc64_) {
  carrierAc64SetPower(CarrierAc64_, false);
}

uint8_t carrierAc64GetMode(CarrierProtocol *CarrierAc64_) {
  return CarrierAc64_->Mode;
}

void carrierAc64SetMode(CarrierProtocol *CarrierAc64_, const uint8_t mode) {
  switch (mode) {
    case kCarrierAc64Heat:
    case kCarrierAc64Cool:
    case kCarrierAc64Fan:
      CarrierAc64_->Mode = mode;
      return;
    default:
      CarrierAc64_->Mode = kCarrierAc64Cool;
  }
}

uint8_t carrierAc64ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kHeatOpMode: return kCarrierAc64Heat;
    case kFanOpMode:  return kCarrierAc64Fan;
    default:          return kCarrierAc64Cool;
  }
}

opmode_t carrierAc64ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kCarrierAc64Heat: return kHeatOpMode;
    case kCarrierAc64Fan:  return kFanOpMode;
    default:               return kCoolOpMode;
  }
}

uint8_t carrierAc64GetFan(CarrierProtocol *CarrierAc64_) {
  return CarrierAc64_->Fan;
}

void carrierAc64SetFan(CarrierProtocol *CarrierAc64_, const uint8_t speed) {
  if (speed > kCarrierAc64FanHigh) {
    CarrierAc64_->Fan = kCarrierAc64FanAuto;
  }
  else {
    CarrierAc64_->Fan = speed;
  }
}

uint8_t carrierAc64ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kCarrierAc64FanLow;
    case kMediumFanSpeed: return kCarrierAc64FanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kCarrierAc64FanHigh;
    default:              return kCarrierAc64FanAuto;
  }
}

fanspeed_t carrierAc64ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kCarrierAc64FanHigh:   return kHighFanSpeed;
    case kCarrierAc64FanMedium: return kMediumFanSpeed;
    case kCarrierAc64FanLow:    return kLowFanSpeed;
    default:                    return kAutoFanSpeed;
  }
}

void carrierAc64SetSwingV(CarrierProtocol *CarrierAc64_, const bool on) {
  CarrierAc64_->SwingV = on;
}

bool carrierAc64GetSwingV(CarrierProtocol *CarrierAc64_) {
  return CarrierAc64_->SwingV;
}

void carrierAc64CancelOnTimer(CarrierProtocol *CarrierAc64_) {
  CarrierAc64_->OnTimerEnable = false;
}

void carrierAc64CancelOffTimer(CarrierProtocol *CarrierAc64_) {
  CarrierAc64_->OffTimerEnable = false;
}

void carrierAc64SetSleep(CarrierProtocol *CarrierAc64_, const bool on) {
  if (on) {
    carrierAc64SetOffTimer(CarrierAc64_, 2 * 60);
    carrierAc64CancelOnTimer(CarrierAc64_);
    carrierAc64CancelOffTimer(CarrierAc64_);
  }
  CarrierAc64_->Sleep = on;
}

bool carrierAc64GetSleep(CarrierProtocol *CarrierAc64_) {
  return CarrierAc64_->Sleep;
}

uint16_t carrierAc64GetOnTimer(CarrierProtocol *CarrierAc64_) {
  if (CarrierAc64_->OnTimerEnable) {
    return CarrierAc64_->OnTimer * 60;
  }
  else {
    return 0;
  }
}

void carrierAc64SetOnTimer(CarrierProtocol *CarrierAc64_,
                           const uint16_t nr_of_mins) {
  uint8_t hours = MIN((uint8_t)(nr_of_mins / 60), kCarrierAc64TimerMax);
  CarrierAc64_->OnTimerEnable = (bool)hours;
  CarrierAc64_->OnTimer = MAX(kCarrierAc64TimerMin, hours);
  if (hours) {
    carrierAc64CancelOffTimer(CarrierAc64_);
    carrierAc64SetSleep(CarrierAc64_, false);
  }
}

uint16_t carrierAc64GetOffTimer(CarrierProtocol *CarrierAc64_) {
  if (CarrierAc64_->OffTimerEnable) {
    return CarrierAc64_->OffTimer * 60;
  }
  else {
    return 0;
  }
}

void carrierAc64SetOffTimer(CarrierProtocol *CarrierAc64_,
                            const uint16_t nr_of_mins) {
  uint8_t hours = MIN((uint8_t)(nr_of_mins / 60), kCarrierAc64TimerMax);
  CarrierAc64_->OffTimerEnable = (hours && !CarrierAc64_->Sleep);
  CarrierAc64_->OffTimer = MAX(kCarrierAc64TimerMin, hours);
  if (hours) {
    carrierAc64CancelOnTimer(CarrierAc64_);
    carrierAc64SetSleep(CarrierAc64_, false);
  }
}

void carrierAc64ToString(CarrierProtocol *CarrierAc64_, char *buf, size_t cap) {
  addBoolToString(buf, cap, CarrierAc64_->Power, kPowerStr, false);
  addModeToString(buf, cap, CarrierAc64_->Mode, 0xFF, kCarrierAc64Cool,
                  kCarrierAc64Heat, 0xFF, kCarrierAc64Fan);
  addTempToString(buf, cap, carrierAc64GetTemp(CarrierAc64_), true, true);
  addFanToString(buf, cap, CarrierAc64_->Fan, kCarrierAc64FanHigh,
                 kCarrierAc64FanLow, kCarrierAc64FanAuto, kCarrierAc64FanAuto,
                 kCarrierAc64FanMedium, kCarrierAc64FanHigh);
  addBoolToString(buf, cap, CarrierAc64_->SwingV, kSwingVStr, true);
  addBoolToString(buf, cap, CarrierAc64_->Sleep, kSleepStr, true);

  addIntToString(buf, cap, carrierAc64GetOnTimer(CarrierAc64_), kOnTimerStr, true);
  addIntToString(buf, cap, carrierAc64GetOffTimer(CarrierAc64_), kOffTimerStr,
                 true);
}

state_t carrierAc64ToCommon(CarrierProtocol *CarrierAc64_) {
  state_t result = {};
  result.protocol = CARRIER_AC64;
  result.model = -1;
  result.power = CarrierAc64_->Power;
  result.mode = carrierAc64ToCommonMode(CarrierAc64_->Mode);
  result.celsius = true;
  result.degrees = carrierAc64GetTemp(CarrierAc64_);
  result.fanspeed = carrierAc64ToCommonFanSpeed(CarrierAc64_->Fan);
  result.swingv = CarrierAc64_->SwingV ? kAutoSwingV : kOffSwingV;
  result.sleep = CarrierAc64_->Sleep ? 0 : -1;

  result.swingh = kOffSwingH;
  result.turbo = false;
  result.quiet = false;
  result.clean = false;
  result.filter = false;
  result.beep = false;
  result.econo = false;
  result.light = false;
  result.clock = -1;
  return result;
}
