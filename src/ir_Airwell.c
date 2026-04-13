// Copyright 2020 David Conran
#include "ir_Airwell.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kAirwellOverhead         4
#define kAirwellHalfClockPeriod  950
#define kAirwellHdrMark          (3 * kAirwellHalfClockPeriod)
#define kAirwellHdrSpace         (3 * kAirwellHalfClockPeriod)
#define kAirwellFooterMark       (5 * kAirwellHalfClockPeriod)

void sendAirwell(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);

  sendManchester(sctx, kAirwellHdrMark, kAirwellHdrMark, kAirwellHalfClockPeriod,
                 0, 0, data, nbits, 38, true, 0, 50, false);

  add_ir_single_mark(sctx, kAirwellHdrMark + kAirwellHalfClockPeriod,
                     kDefaultMessageGap);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeAirwell(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (results->rawlen < nbits + kAirwellOverhead - offset) {
      return false;
  }
  if (strict && nbits != kAirwellBits) {
      return false;
  }

  uint16_t used = matchManchester(results->rawbuf + offset, &results->value,
                                  results->rawlen - offset, nbits,
                                  kAirwellHdrMark, kAirwellHdrMark,
                                  kAirwellHalfClockPeriod,
                                  kAirwellHdrMark, kAirwellHdrSpace,
                                  true, kUseDefTol, kMarkExcess, true, false);
  if (used == 0) {
      return false;
  }

  results->decode_type = AIRWELL;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}

void IRAirwellAc(ir_send_ctx_t *sctx, AirwellProtocol *Airwell_, const uint16_t pin,
                 const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  airwellStateReset(Airwell_);
}

void airwellBegin(void) { return; }

uint64_t airwellGetRaw(AirwellProtocol *Airwell_) {
  return Airwell_->raw;
}

void airwellSetRaw(AirwellProtocol *Airwell_, const uint64_t state) {
  Airwell_->raw = state;
}

void airwellSend(ir_send_ctx_t *sctx, AirwellProtocol *Airwell_, const uint16_t repeat) {
  sendAirwell(sctx, airwellGetRaw(Airwell_), kAirwellBits, repeat);
}

void airwellStateReset(AirwellProtocol *Airwell_) {
  Airwell_->raw = kAirwellKnownGoodState;
}

void airwellSetPowerToggle(AirwellProtocol *Airwell_, const bool on) {
  Airwell_->PowerToggle = on;
}

bool airwellGetPowerToggle(AirwellProtocol *Airwell_) {
  return Airwell_->PowerToggle;
}

uint8_t airwellGetMode(AirwellProtocol *Airwell_) {
  return Airwell_->Mode;
}

void airwellSetMode(AirwellProtocol *Airwell_, const uint8_t mode) {
  switch (mode) {
    case kAirwellFan:
    case kAirwellCool:
    case kAirwellHeat:
    case kAirwellDry:
    case kAirwellAuto:
      Airwell_->Mode = mode;
      break;
    default:
      Airwell_->Mode = kAirwellAuto;
  }
  airwellSetFan(Airwell_, airwellGetFan(Airwell_));
}

uint8_t airwellConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kAirwellCool;
    case kHeatOpMode: return kAirwellHeat;
    case kDryOpMode:  return kAirwellDry;
    case kFanOpMode:  return kAirwellFan;
    default:          return kAirwellAuto;
  }
}

opmode_t airwellToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kAirwellCool: return kCoolOpMode;
    case kAirwellHeat: return kHeatOpMode;
    case kAirwellDry:  return kDryOpMode;
    case kAirwellFan:  return kFanOpMode;
    default:           return kAutoOpMode;
  }
}

void airwellSetFan(AirwellProtocol *Airwell_, const uint8_t speed) {
  Airwell_->Fan = (Airwell_->Mode == kAirwellDry) ? kAirwellFanLow
                                                  : MIN(speed, kAirwellFanAuto);
}

uint8_t airwellGetFan(AirwellProtocol *Airwell_) {
  return Airwell_->Fan;
}

uint8_t airwellConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:
      return kAirwellFanLow;
    case kMediumFanSpeed:
      return kAirwellFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:
      return kAirwellFanHigh;
    default:
      return kAirwellFanAuto;
  }
}

fanspeed_t airwellToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kAirwellFanHigh:   return kMaxFanSpeed;
    case kAirwellFanMedium: return kMediumFanSpeed;
    case kAirwellFanLow:    return kMinFanSpeed;
    default:                return kAutoFanSpeed;
  }
}

void airwellSetTemp(AirwellProtocol *Airwell_, const uint8_t degrees) {
  uint8_t temp = MAX(kAirwellMinTemp, degrees);
  temp = MIN(kAirwellMaxTemp, temp);
  Airwell_->Temp = (temp - kAirwellMinTemp + 1);
}

uint8_t airwellGetTemp(AirwellProtocol *Airwell_) {
  return Airwell_->Temp + kAirwellMinTemp - 1;
}

state_t airwellToCommon(AirwellProtocol *Airwell_, const state_t *prev) {
  state_t result = {};
  if (prev != NULL) {
    result = *prev;
  } else {
    result.power = false;
  }
  result.protocol = AIRWELL;
  if (Airwell_->PowerToggle) {
      result.power = !result.power;
  }
  result.mode = airwellToCommonMode(Airwell_->Mode);
  result.celsius = true;
  result.degrees = airwellGetTemp(Airwell_);
  result.fanspeed = airwellToCommonFanSpeed(Airwell_->Fan);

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

void airwellToString(AirwellProtocol *Airwell_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Airwell_->PowerToggle, kPowerToggleStr, false);
  addModeToString(buf, cap, Airwell_->Mode, kAirwellAuto, kAirwellCool,
                  kAirwellHeat, kAirwellDry, kAirwellFan);
  addFanToString(buf, cap, Airwell_->Fan, kAirwellFanHigh, kAirwellFanLow,
                 kAirwellFanAuto, kAirwellFanAuto, kAirwellFanMedium,
                 kAirwellFanHigh);
  addTempToString(buf, cap, airwellGetTemp(Airwell_), true, true);
}
