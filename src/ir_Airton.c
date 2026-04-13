// Copyright 2021 David Conran (crankyoldgit)
#include "ir_Airton.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kAirtonHdrMark    6630
#define kAirtonBitMark    400
#define kAirtonHdrSpace   3350
#define kAirtonOneSpace   1260
#define kAirtonZeroSpace  430
#define kAirtonFreq       38

void sendAirton(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kAirtonHdrMark, kAirtonHdrSpace,
                kAirtonBitMark, kAirtonOneSpace,
                kAirtonBitMark, kAirtonZeroSpace,
                kAirtonBitMark, kDefaultMessageGap, 0,
                data, nbits, kAirtonFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeAirton(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - offset) {
      return false;
  }
  if (strict && nbits != kAirtonBits) {
      return false;
  }

  if (!matchGeneric64(&(results->rawbuf[offset]), &(results->value),
                    results->rawlen - offset, nbits,
                    kAirtonHdrMark, kAirtonHdrSpace,
                    kAirtonBitMark, kAirtonOneSpace,
                    kAirtonBitMark, kAirtonZeroSpace,
                    kAirtonBitMark, kDefaultMessageGap,
                    true, kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  if (strict && !airtonValidChecksum(results->value)) {
      return false;
  }

  results->decode_type = AIRTON;
  results->bits = nbits;
  results->command = 0;
  results->address = 0;
  return true;
}

void IRAirtonAc(ir_send_ctx_t *sctx, AirtonProtocol *Airton_, const uint16_t pin, const bool inverted,
                const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  airtonStateReset(Airton_);
}

void airtonBegin(void) { return; }

void airtonSend(ir_send_ctx_t *sctx, AirtonProtocol *Airton_, const uint16_t repeat) {
  sendAirton(sctx, airtonGetRaw(Airton_), kAirtonBits, repeat);
}

uint8_t airtonCalcChecksum(const uint64_t state) {
  return (uint8_t)(0x7F - sumBytes64(state, 6, 0, true)) ^ 0x2C;
}

bool airtonValidChecksum(const uint64_t state) {
  AirtonProtocol p;
  p.raw = state;
  return p.Sum == airtonCalcChecksum(state);
}

void airtonChecksum(AirtonProtocol *Airton_) { Airton_->Sum = airtonCalcChecksum(Airton_->raw); }

void airtonStateReset(AirtonProtocol *Airton_) { airtonSetRaw(Airton_, 0x11D3); }

uint64_t airtonGetRaw(AirtonProtocol *Airton_) {
  airtonChecksum(Airton_);
  return Airton_->raw;
}

void airtonSetRaw(AirtonProtocol *Airton_, const uint64_t state) { Airton_->raw = state; }

void airtonOn(AirtonProtocol *Airton_) { airtonSetPower(Airton_, true); }

void airtonOff(AirtonProtocol *Airton_) { airtonSetPower(Airton_, false); }

void airtonSetPower(AirtonProtocol *Airton_, const bool on) {
  Airton_->Power = on;
  airtonSetMode(Airton_, airtonGetMode(Airton_));
}

bool airtonGetPower(AirtonProtocol *Airton_) { return Airton_->Power; }

uint8_t airtonGetMode(AirtonProtocol *Airton_) { return Airton_->Mode; }

void airtonSetMode(AirtonProtocol *Airton_, const uint8_t mode) {

  if (mode != Airton_->Mode) {
      airtonSetSleep(Airton_, false);
  }

  Airton_->Mode = (mode > kAirtonHeat) ? kAirtonAuto : mode;

  switch (Airton_->Mode) {
    case kAirtonAuto:
      airtonSetTemp(Airton_, 25);
      Airton_->NotAutoOn = !airtonGetPower(Airton_);
      break;
    case kAirtonHeat:

      Airton_->HeatOn = airtonGetPower(Airton_);
      __attribute__((fallthrough));
    default:
      Airton_->NotAutoOn = true;
  }

  airtonSetEcono(Airton_, airtonGetEcono(Airton_));
}

uint8_t airtonConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kAirtonCool;
    case kHeatOpMode: return kAirtonHeat;
    case kDryOpMode:  return kAirtonDry;
    case kFanOpMode:  return kAirtonFan;
    default:          return kAirtonAuto;
  }
}

opmode_t airtonToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kAirtonCool: return kCoolOpMode;
    case kAirtonHeat: return kHeatOpMode;
    case kAirtonDry:  return kDryOpMode;
    case kAirtonFan:  return kFanOpMode;
    default:          return kAutoOpMode;
  }
}

void airtonSetTemp(AirtonProtocol *Airton_, const uint8_t degrees) {
  uint8_t temp = MAX(kAirtonMinTemp, degrees);
  temp = MIN(kAirtonMaxTemp, temp);
  if (Airton_->Mode == kAirtonAuto) {
      temp = kAirtonMaxTemp;
  }
  Airton_->Temp = temp - kAirtonMinTemp;
}

uint8_t airtonGetTemp(AirtonProtocol *Airton_) { return Airton_->Temp + kAirtonMinTemp; }

void airtonSetFan(AirtonProtocol *Airton_, const uint8_t speed) {
  Airton_->Fan = (speed > kAirtonFanMax) ? kAirtonFanAuto : speed;
}

uint8_t airtonGetFan(AirtonProtocol *Airton_) { return Airton_->Fan; }

uint8_t airtonConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kAirtonFanMin;
    case kLowFanSpeed:    return kAirtonFanLow;
    case kMediumFanSpeed: return kAirtonFanMed;
    case kHighFanSpeed:   return kAirtonFanHigh;
    case kMaxFanSpeed:    return kAirtonFanMax;
    default:              return kAirtonFanAuto;
  }
}

fanspeed_t airtonToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kAirtonFanMax:  return kMaxFanSpeed;
    case kAirtonFanHigh: return kHighFanSpeed;
    case kAirtonFanMed:  return kMediumFanSpeed;
    case kAirtonFanLow:  return kLowFanSpeed;
    case kAirtonFanMin:  return kMinFanSpeed;
    default:             return kAutoFanSpeed;
  }
}

void airtonSetSwingV(AirtonProtocol *Airton_, const bool on) { Airton_->SwingV = on; }

bool airtonGetSwingV(AirtonProtocol *Airton_) { return Airton_->SwingV; }

void airtonSetLight(AirtonProtocol *Airton_, const bool on) { Airton_->Light = on; }

bool airtonGetLight(AirtonProtocol *Airton_) { return Airton_->Light; }

void airtonSetEcono(AirtonProtocol *Airton_, const bool on) {
  Airton_->Econo = on && (airtonGetMode(Airton_) == kAirtonCool);
}

bool airtonGetEcono(AirtonProtocol *Airton_) { return Airton_->Econo; }

void airtonSetTurbo(AirtonProtocol *Airton_, const bool on) {
  Airton_->Turbo = on;

  if (on) {
      airtonSetFan(Airton_, kAirtonFanMax);
  }
}

bool airtonGetTurbo(AirtonProtocol *Airton_) { return Airton_->Turbo; }

void airtonSetSleep(AirtonProtocol *Airton_, const bool on) {
  switch (airtonGetMode(Airton_)) {
    case kAirtonAuto:
    case kAirtonFan:  Airton_->Sleep = false; break;
    default:          Airton_->Sleep = on;
  }
}

bool airtonGetSleep(AirtonProtocol *Airton_) { return Airton_->Sleep; }

void airtonSetHealth(AirtonProtocol *Airton_, const bool on) { Airton_->Health = on; }

bool airtonGetHealth(AirtonProtocol *Airton_) { return Airton_->Health; }

state_t airtonToCommon(AirtonProtocol *Airton_) {
  state_t result = {};
  result.protocol = AIRTON;
  result.power = airtonGetPower(Airton_);
  result.mode = airtonToCommonMode(airtonGetMode(Airton_));
  result.celsius = true;
  result.degrees = airtonGetTemp(Airton_);
  result.fanspeed = airtonToCommonFanSpeed(airtonGetFan(Airton_));
  result.swingv = airtonGetSwingV(Airton_) ? kAutoSwingV : kOffSwingV;
  result.econo = airtonGetEcono(Airton_);
  result.turbo = airtonGetTurbo(Airton_);
  result.filter = airtonGetHealth(Airton_);
  result.light = airtonGetLight(Airton_);
  result.sleep = airtonGetSleep(Airton_) ? 0 : -1;

  result.model = -1;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void airtonToString(AirtonProtocol *Airton_, char *buf, size_t cap) {
  addBoolToString(buf, cap, airtonGetPower(Airton_), kPowerStr, false);
  addModeToString(buf, cap, Airton_->Mode, kAirtonAuto, kAirtonCool,
                  kAirtonHeat, kAirtonDry, kAirtonFan);
  addFanToString(buf, cap, Airton_->Fan, kAirtonFanHigh, kAirtonFanLow,
                 kAirtonFanAuto, kAirtonFanMin, kAirtonFanMed,
                 kAirtonFanMax);
  addTempToString(buf, cap, airtonGetTemp(Airton_), true, true);
  addBoolToString(buf, cap, airtonGetSwingV(Airton_), kSwingVStr, true);
  addBoolToString(buf, cap, airtonGetEcono(Airton_), kEconoStr, true);
  addBoolToString(buf, cap, airtonGetTurbo(Airton_), kTurboStr, true);
  addBoolToString(buf, cap, airtonGetLight(Airton_), kLightStr, true);
  addBoolToString(buf, cap, airtonGetHealth(Airton_), kHealthStr, true);
  addBoolToString(buf, cap, airtonGetSleep(Airton_), kSleepStr, true);
}
