// Copyright 2017 stufisher
// Copyright 2019 crankyoldgit
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Trotec.h"
#include "ir_utils.h"
#include "irtext.h"

#define kTrotecHdrMark    5952
#define kTrotecHdrSpace   7364
#define kTrotecBitMark    592
#define kTrotecOneSpace   1560
#define kTrotecZeroSpace  592
#define kTrotecGap        6184
#define kTrotecGapEnd     1500

#define kTrotec3550HdrMark    12000
#define kTrotec3550HdrSpace   5130
#define kTrotec3550BitMark    550
#define kTrotec3550OneSpace   1950
#define kTrotec3550ZeroSpace  500

void sendTrotec(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat) {
  if (nbytes < kTrotecStateLength) {
      return;
  }

  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kTrotecHdrMark, kTrotecHdrSpace,
               kTrotecBitMark, kTrotecOneSpace,
               kTrotecBitMark, kTrotecZeroSpace,
               kTrotecBitMark, kTrotecGap,
               data, nbytes, 36, false, 0, 50);

  add_ir_single_mark(sctx, kTrotecBitMark, kTrotecGapEnd);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTrotec(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (results->rawlen <= 2 * nbits + kHeader + 2 * kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kTrotecBits) {
      return false;
  }

  uint16_t used;
  used = matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kTrotecHdrMark, kTrotecHdrSpace,
                     kTrotecBitMark, kTrotecOneSpace,
                     kTrotecBitMark, kTrotecZeroSpace,
                     kTrotecBitMark, kTrotecGap, true,
                     kUseDefTol, 0, false);
  if (used == 0) {
      return false;
  }
  offset += used;

  if (!matchMark(results->rawbuf[offset++], kTrotecBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (offset <= results->rawlen &&
      !matchAtLeast(results->rawbuf[offset++], kTrotecGapEnd,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  results->decode_type = TROTEC;
  results->bits = nbits;
  return true;
}

void sendTrotec3550(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kTrotec3550HdrMark, kTrotec3550HdrSpace,
               kTrotec3550BitMark, kTrotec3550OneSpace,
               kTrotec3550BitMark, kTrotec3550ZeroSpace,
               kTrotec3550BitMark, kDefaultMessageGap,
               data, nbytes, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTrotec3550(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (strict && nbits != kTrotecBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                   results->rawlen - offset, nbits,
                   kTrotec3550HdrMark, kTrotec3550HdrSpace,
                   kTrotec3550BitMark, kTrotec3550OneSpace,
                   kTrotec3550BitMark, kTrotec3550ZeroSpace,
                   kTrotec3550BitMark, kDefaultMessageGap, true,
                   kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->decode_type = TROTEC_3550;
  results->bits = nbits;
  return true;
}

void IRTrotecESP(ir_send_ctx_t *sctx, TrotecProtocol *Trotec_, const uint16_t pin,
                 const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  trotecStateReset(Trotec_);
}

void trotecBegin(void) { return; }

void trotecSend(ir_send_ctx_t *sctx, TrotecProtocol *Trotec_, const uint16_t repeat) {
  uint8_t tmp[kTrotecStateLength];

  trotecGetRaw(Trotec_, tmp);

  sendTrotec(sctx, tmp, kTrotecStateLength, repeat);
}

uint8_t trotecCalcChecksum(const uint8_t *state, const uint16_t length) {
  return sumBytes8(state + 2, length - 3, 0);
}

bool trotecValidChecksum(const uint8_t *state, const uint16_t length) {
  return state[length - 1] == trotecCalcChecksum(state, length);
}

void trotecChecksum(TrotecProtocol *Trotec_) {
  Trotec_->Sum = sumBytes8(Trotec_->raw + 2, kTrotecStateLength - 3, 0);
}

void trotecStateReset(TrotecProtocol *Trotec_) {
  for (uint8_t i = 2; i < kTrotecStateLength; i++) {
      Trotec_->raw[i] = 0x0;
  }

  Trotec_->Intro1 = kTrotecIntro1;
  Trotec_->Intro2 = kTrotecIntro2;

  Trotec_->Power = false;
  trotecSetTemp(Trotec_, kTrotecDefTemp);
  Trotec_->Fan = kTrotecFanMed;
  Trotec_->Mode = kTrotecAuto;
}

void trotecGetRaw(TrotecProtocol *Trotec_, uint8_t *output) {
  trotecChecksum(Trotec_);

  memcpy(output, Trotec_->raw, kTrotecStateLength);
}

void trotecSetRaw(TrotecProtocol *Trotec_, const uint8_t *state) {
  memcpy(Trotec_->raw, state, kTrotecStateLength);
}

void trotecOn(TrotecProtocol *Trotec_) { trotecSetPower(Trotec_, true); }
void trotecOff(TrotecProtocol *Trotec_) { trotecSetPower(Trotec_, false); }

void trotecSetPower(TrotecProtocol *Trotec_, const bool on) {
  Trotec_->Power = on;
}
bool trotecGetPower(TrotecProtocol *Trotec_) { return Trotec_->Power; }

void trotecSetSpeed(TrotecProtocol *Trotec_, const uint8_t fan) {
  uint8_t speed = MIN(fan, (uint8_t)kTrotecFanHigh);
  Trotec_->Fan = speed;
}

uint8_t trotecGetSpeed(TrotecProtocol *Trotec_) { return Trotec_->Fan; }

void trotecSetFan(TrotecProtocol *Trotec_, const uint8_t fan) {
  trotecSetSpeed(Trotec_, fan);
}
uint8_t trotecGetFan(TrotecProtocol *Trotec_) {
  return trotecGetSpeed(Trotec_);
}

void trotecSetMode(TrotecProtocol *Trotec_, const uint8_t mode) {
  Trotec_->Mode = (mode > kTrotecFan) ? kTrotecAuto : mode;
}

uint8_t trotecGetMode(TrotecProtocol *Trotec_) { return Trotec_->Mode; }

void trotecSetTemp(TrotecProtocol *Trotec_, const uint8_t celsius) {
  uint8_t temp = MAX(celsius, (uint8_t)kTrotecMinTemp);
  temp = MIN(temp, (uint8_t)kTrotecMaxTemp);
  Trotec_->Temp = temp - kTrotecMinTemp;
}

uint8_t trotecGetTemp(TrotecProtocol *Trotec_) {
  return Trotec_->Temp + kTrotecMinTemp;
}

void trotecSetSleep(TrotecProtocol *Trotec_, const bool on) {
  Trotec_->Sleep = on;
}
bool trotecGetSleep(TrotecProtocol *Trotec_) { return Trotec_->Sleep; }

void trotecSetTimer(TrotecProtocol *Trotec_, const uint8_t timer) {
  Trotec_->Timer = timer;
  Trotec_->Hours = (timer > kTrotecMaxTimer) ? kTrotecMaxTimer : timer;
}

uint8_t trotecGetTimer(TrotecProtocol *Trotec_) { return Trotec_->Hours; }

uint8_t trotecConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kTrotecCool;
    case kDryOpMode:  return kTrotecDry;
    case kFanOpMode:  return kTrotecFan;
    default:          return kTrotecAuto;
  }
}

uint8_t trotecConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kTrotecFanLow;
    case kMediumFanSpeed: return kTrotecFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kTrotecFanHigh;
    default:              return kTrotecFanMed;
  }
}

opmode_t trotecToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTrotecCool: return kCoolOpMode;
    case kTrotecDry:  return kDryOpMode;
    case kTrotecFan:  return kFanOpMode;
    default:          return kAutoOpMode;
  }
}

fanspeed_t trotecToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kTrotecFanHigh: return kMaxFanSpeed;
    case kTrotecFanMed:  return kMediumFanSpeed;
    case kTrotecFanLow:  return kMinFanSpeed;
    default:             return kAutoFanSpeed;
  }
}

state_t trotecToCommon(TrotecProtocol *Trotec_) {
  state_t result = state_t_init;
  result.protocol = TROTEC;
  result.power = Trotec_->Power;
  result.mode = trotecToCommonMode(Trotec_->Mode);
  result.celsius = true;
  result.degrees = trotecGetTemp(Trotec_);
  result.fanspeed = trotecToCommonFanSpeed(Trotec_->Fan);
  result.sleep = Trotec_->Sleep ? 0 : -1;
  result.model = -1;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.turbo = false;
  result.light = false;
  result.filter = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void trotecToString(TrotecProtocol *Trotec_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Trotec_->Power, kPowerStr, false);
  addModeToString(buf, cap, Trotec_->Mode, kTrotecAuto, kTrotecCool, kTrotecAuto,
                  kTrotecDry, kTrotecFan);
  addTempToString(buf, cap, trotecGetTemp(Trotec_), true, true);
  addFanToString(buf, cap, Trotec_->Fan, kTrotecFanHigh, kTrotecFanLow,
                 kTrotecFanHigh, kTrotecFanHigh, kTrotecFanMed,
                 kTrotecFanHigh);
  addBoolToString(buf, cap, Trotec_->Sleep, kSleepStr, true);
}

void IRTrotec3550(ir_send_ctx_t *sctx, Trotec3550Protocol *Trotec3550_, const uint16_t pin,
                  const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  trotec3550StateReset(Trotec3550_);
}

void trotec3550Begin(void) { return; }

void trotec3550Send(ir_send_ctx_t *sctx, Trotec3550Protocol *Trotec3550_, const uint16_t repeat) {
  uint8_t tmp[kTrotecStateLength];

  trotec3550GetRaw(Trotec3550_, tmp);

  sendTrotec3550(sctx, tmp, kTrotecStateLength, repeat);
}

uint8_t trotec3550CalcChecksum(const uint8_t *state, const uint16_t length) {
  return length ? sumBytes8(state, length - 1, 0) : 0;
}

bool trotec3550ValidChecksum(const uint8_t *state, const uint16_t length) {
  return state[length - 1] == trotec3550CalcChecksum(state, length);
}

void trotec3550Checksum(Trotec3550Protocol *Trotec3550_) {
  Trotec3550_->Sum = trotec3550CalcChecksum(Trotec3550_->raw,
                                            kTrotecStateLength);
}

void trotec3550StateReset(Trotec3550Protocol *Trotec3550_) {
  static const uint8_t kReset[kTrotecStateLength] = {
      0x55, 0x60, 0x00, 0x0D, 0x00, 0x00, 0x10, 0x88, 0x5A};
  memcpy(Trotec3550_->raw, kReset, kTrotecStateLength);
}

void trotec3550GetRaw(Trotec3550Protocol *Trotec3550_, uint8_t *output) {
  trotec3550Checksum(Trotec3550_);
  memcpy(output, Trotec3550_->raw, kTrotecStateLength);
}

void trotec3550SetRaw(Trotec3550Protocol *Trotec3550_, const uint8_t *state) {
  memcpy(Trotec3550_->raw, state, kTrotecStateLength);
}

void trotec3550On(Trotec3550Protocol *Trotec3550_) {
  trotec3550SetPower(Trotec3550_, true);
}
void trotec3550Off(Trotec3550Protocol *Trotec3550_) {
  trotec3550SetPower(Trotec3550_, false);
}

void trotec3550SetPower(Trotec3550Protocol *Trotec3550_, const bool on) {
  Trotec3550_->Power = on;
}
bool trotec3550GetPower(Trotec3550Protocol *Trotec3550_) {
  return Trotec3550_->Power;
}

void trotec3550SetFan(Trotec3550Protocol *Trotec3550_, const uint8_t fan) {
  uint8_t speed = MIN(fan, (uint8_t)kTrotecFanHigh);
  Trotec3550_->Fan = speed;
}

uint8_t trotec3550GetFan(Trotec3550Protocol *Trotec3550_) {
  return Trotec3550_->Fan;
}

void trotec3550SetMode(Trotec3550Protocol *Trotec3550_, const uint8_t mode) {
  Trotec3550_->Mode = (mode > kTrotecFan) ? kTrotecAuto : mode;
}

uint8_t trotec3550GetMode(Trotec3550Protocol *Trotec3550_) {
  return Trotec3550_->Mode;
}

void trotec3550SetTemp(Trotec3550Protocol *Trotec3550_, const uint8_t degrees,
                       const bool celsius) {
  trotec3550SetTempUnit(Trotec3550_, celsius);
  uint8_t minTemp = kTrotec3550MinTempC;
  uint8_t maxTemp = kTrotec3550MaxTempC;
  if (!celsius) {
    minTemp = kTrotec3550MinTempF;
    maxTemp = kTrotec3550MaxTempF;
  }
  uint8_t temp = MAX(degrees, minTemp);
  temp = MIN(temp, maxTemp);
  if (celsius) {
    Trotec3550_->TempC = temp - minTemp;
    Trotec3550_->TempF = (uint8_t)celsiusToFahrenheit((float)temp) -
                        kTrotec3550MinTempF;
  } else {
    Trotec3550_->TempF = temp - minTemp;
    Trotec3550_->TempC = (uint8_t)fahrenheitToCelsius((float)temp) -
                        kTrotec3550MinTempC;
  }
}

uint8_t trotec3550GetTemp(Trotec3550Protocol *Trotec3550_) {
  return trotec3550GetTempUnit(Trotec3550_)
             ? Trotec3550_->TempC + kTrotec3550MinTempC
             : Trotec3550_->TempF + kTrotec3550MinTempF;
}

void trotec3550SetTempUnit(Trotec3550Protocol *Trotec3550_,
                           const bool celsius) {
  Trotec3550_->Celsius = celsius;
}
bool trotec3550GetTempUnit(Trotec3550Protocol *Trotec3550_) {
  return Trotec3550_->Celsius;
}

void trotec3550SetSwingV(Trotec3550Protocol *Trotec3550_, const bool on) {
  Trotec3550_->SwingV = on;
}
bool trotec3550GetSwingV(Trotec3550Protocol *Trotec3550_) {
  return Trotec3550_->SwingV;
}

uint16_t trotec3550GetTimer(Trotec3550Protocol *Trotec3550_) {
  return Trotec3550_->TimerHrs * 60;
}

void trotec3550SetTimer(Trotec3550Protocol *Trotec3550_, const uint16_t mins) {
  Trotec3550_->TimerSet = mins > 0;
  Trotec3550_->TimerHrs = (MIN(mins, (uint16_t)kTrotec3550TimerMax) / 60);
}

uint8_t trotec3550ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kTrotecCool;
    case kDryOpMode:  return kTrotecDry;
    case kFanOpMode:  return kTrotecFan;
    default:          return kTrotecAuto;
  }
}

uint8_t trotec3550ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kTrotecFanLow;
    case kMediumFanSpeed: return kTrotecFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kTrotecFanHigh;
    default:              return kTrotecFanMed;
  }
}

opmode_t trotec3550ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kTrotecCool: return kCoolOpMode;
    case kTrotecDry:  return kDryOpMode;
    case kTrotecFan:  return kFanOpMode;
    default:          return kAutoOpMode;
  }
}

fanspeed_t trotec3550ToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kTrotecFanHigh: return kMaxFanSpeed;
    case kTrotecFanMed:  return kMediumFanSpeed;
    case kTrotecFanLow:  return kMinFanSpeed;
    default:             return kAutoFanSpeed;
  }
}

state_t trotec3550ToCommon(Trotec3550Protocol *Trotec3550_) {
  state_t result = state_t_init;
  result.protocol = TROTEC_3550;
  result.power = Trotec3550_->Power;
  result.mode = trotec3550ToCommonMode(Trotec3550_->Mode);
  result.celsius = trotec3550GetTempUnit(Trotec3550_);
  result.degrees = trotec3550GetTemp(Trotec3550_);
  result.fanspeed = trotec3550ToCommonFanSpeed(Trotec3550_->Fan);
  result.swingv = Trotec3550_->SwingV ? kAutoSwingV : kOffSwingV;
  result.model = -1;
  result.swingh = kOffSwingH;
  result.turbo = false;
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

void trotec3550ToString(Trotec3550Protocol *Trotec3550_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Trotec3550_->Power, kPowerStr, false);
  addModeToString(buf, cap, Trotec3550_->Mode, kTrotecAuto, kTrotecCool,
                  kTrotecAuto, kTrotecDry, kTrotecFan);
  addTempToString(buf, cap, trotec3550GetTemp(Trotec3550_), Trotec3550_->Celsius,
                  true);
  addFanToString(buf, cap, Trotec3550_->Fan, kTrotecFanHigh, kTrotecFanLow,
                 kTrotecFanHigh, kTrotecFanHigh, kTrotecFanMed,
                 kTrotecFanHigh);
  addBoolToString(buf, cap, Trotec3550_->SwingV, kSwingVStr, true);
  if (Trotec3550_->TimerSet) {
    minsToString(buf, cap, trotec3550GetTimer(Trotec3550_));
  }
  else {
    addLabeledString(buf, cap, kOffStr, kTimerStr, true);
  }
}
