// Copyright 2009 Ken Shirriff
// Copyright 2016 marcosamarinho
// Copyright 2017-2021 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Sanyo.h"
#include "irtext.h"
#include <string.h>

#define kSanyoAcHdrMark      8500
#define kSanyoAcHdrSpace     4200
#define kSanyoAcBitMark       500
#define kSanyoAcOneSpace     1600
#define kSanyoAcZeroSpace     550
#define kSanyoAcGap          kDefaultMessageGap
#define kSanyoAcFreq           38

#define kSanyoAc88HdrMark    5400
#define kSanyoAc88HdrSpace   2000
#define kSanyoAc88BitMark     500
#define kSanyoAc88OneSpace   1500
#define kSanyoAc88ZeroSpace   750
#define kSanyoAc88Gap        3675
#define kSanyoAc88Freq         38

#define kSanyoAc152HdrMark   3300
#define kSanyoAc152BitMark    440
#define kSanyoAc152HdrSpace  1725
#define kSanyoAc152OneSpace  1290
#define kSanyoAc152ZeroSpace  405
#define kSanyoAc152Freq        38

void sendSanyoLC7461(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {

  sendNEC(sctx, data, nbits, repeat);
}

bool decodeSanyoLC7461(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (strict && nbits != kSanyoLC7461Bits) {
      return false;
  }
  if (!decodeNEC(results, offset, nbits, false)) {
      return false;
  }

  const uint16_t kSanyoLc7461AddrMask = (1 << kSanyoLC7461AddressBits) - 1;
  const uint16_t kSanyoLc7461CmdMask  = (1 << kSanyoLC7461CommandBits) - 1;
  uint16_t address =
      results->value >> (kSanyoLC7461Bits - kSanyoLC7461AddressBits);
  uint8_t command =
      (results->value >> kSanyoLC7461CommandBits) & kSanyoLc7461CmdMask;

  if (strict) {
    if (results->bits != nbits) {
        return false;
    }
    uint16_t inverted_address =
        (results->value >> (kSanyoLC7461CommandBits * 2)) & kSanyoLc7461AddrMask;
    uint8_t inverted_command = results->value & kSanyoLc7461CmdMask;
    if ((address ^ kSanyoLc7461AddrMask) != inverted_address) {
        return false;
    }
    if ((command ^ kSanyoLc7461CmdMask) != inverted_command) {
        return false;
    }
  }

  results->decode_type = SANYO_LC7461;
  results->address = address;
  results->command = command;
  return true;
}

void sendSanyoAc(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kSanyoAcHdrMark, kSanyoAcHdrSpace,
               kSanyoAcBitMark, kSanyoAcOneSpace,
               kSanyoAcBitMark, kSanyoAcZeroSpace,
               kSanyoAcBitMark, kSanyoAcGap,
               data, nbytes, kSanyoAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeSanyoAc(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (strict && nbits != kSanyoAcBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kSanyoAcHdrMark, kSanyoAcHdrSpace,
                     kSanyoAcBitMark, kSanyoAcOneSpace,
                     kSanyoAcBitMark, kSanyoAcZeroSpace,
                     kSanyoAcBitMark, kSanyoAcGap, true,
                     kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  if (strict) {
    const uint16_t length = nbits / 8;
    if (!length) {
        return false;
    }
    if (results->state[length - 1] !=
        sumNibbles8(results->state, length - 1, 0)) {
        return false;
    }
  }

  results->decode_type = SANYO_AC;
  results->bits = nbits;
  return true;
}

void sendSanyoAc88(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  for (uint16_t r = 0; r <= repeat; r++) {
    sendGeneric8(sctx, kSanyoAc88HdrMark, kSanyoAc88HdrSpace,
                 kSanyoAc88BitMark, kSanyoAc88OneSpace,
                 kSanyoAc88BitMark, kSanyoAc88ZeroSpace,
                 kSanyoAc88BitMark, kSanyoAc88Gap,
                 data, nbytes, kSanyoAc88Freq, false, 0, 50);
  }
  add_ir_single_mark(sctx, 0, kDefaultMessageGap);
  send_ir_burst(sctx);
}

bool decodeSanyoAc88(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (strict && nbits != kSanyoAc88Bits) {
      return false;
  }

  uint16_t used = 0;
  const uint16_t expected_repeats = strict ? kSanyoAc88MinRepeat : 0;

  for (uint16_t r = 0; r <= expected_repeats; r++) {
    used = matchGeneric8(results->rawbuf + offset, results->state,
                         results->rawlen - offset, nbits,
                         kSanyoAc88HdrMark, kSanyoAc88HdrSpace,
                         kSanyoAc88BitMark, kSanyoAc88OneSpace,
                         kSanyoAc88BitMark, kSanyoAc88ZeroSpace,
                         kSanyoAc88BitMark,
                         (r < expected_repeats) ? kSanyoAc88Gap
                                                : kDefaultMessageGap,
                         r == expected_repeats,
                         kTolerance + kSanyoAc88ExtraTolerance,
                         kMarkExcess, false);
    if (!used) {
        return false;
    }
    offset += used;
  }

  results->decode_type = SANYO_AC88;
  results->bits = nbits;
  return true;
}

void sendSanyoAc152(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kSanyoAc152HdrMark, kSanyoAc152HdrSpace,
               kSanyoAc152BitMark, kSanyoAc152OneSpace,
               kSanyoAc152BitMark, kSanyoAc152ZeroSpace,
               kSanyoAc152BitMark, kDefaultMessageGap,
               data, nbytes, kSanyoAc152Freq, false, 0, 50);
  add_ir_single_mark(sctx, 0, kDefaultMessageGap);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeSanyoAc152(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (strict && nbits != kSanyoAc152Bits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kSanyoAc152HdrMark, kSanyoAc152HdrSpace,
                     kSanyoAc152BitMark, kSanyoAc152OneSpace,
                     kSanyoAc152BitMark, kSanyoAc152ZeroSpace,
                     kSanyoAc152BitMark, kDefaultMessageGap, false,
                     kTolerance + kSanyoAc152ExtraTolerance,
                     kMarkExcess, false)) {
      return false;
  }

  results->decode_type = SANYO_AC152;
  results->bits = nbits;
  return true;
}

uint8_t sanyoAcCalcChecksum(const uint8_t state[], const uint16_t length) {
  return length ? sumNibbles8(state, length - 1, 0) : 0;
}

bool sanyoAcValidChecksum(const uint8_t state[], const uint16_t length) {
  return length && state[length - 1] == sanyoAcCalcChecksum(state, length);
}

void sanyoAcChecksum(SanyoProtocol *Sanyo_) {
  Sanyo_->Sum = sanyoAcCalcChecksum(Sanyo_->raw, kSanyoAcStateLength);
}

void sanyoAcStateReset(SanyoProtocol *Sanyo_) {
  static const uint8_t kReset[kSanyoAcStateLength] = {
    0x6A, 0x6D, 0x51, 0x00, 0x10, 0x45, 0x00, 0x00, 0x33};
  memcpy(Sanyo_->raw, kReset, kSanyoAcStateLength);
}

void sanyoAcBegin(void) {  }

void sanyoAcSend(ir_send_ctx_t *sctx, SanyoProtocol *Sanyo_, const uint16_t repeat) {
  uint8_t tmp[kSanyoAcStateLength];

  sanyoAcGetRaw(Sanyo_, tmp);

  sendSanyoAc(sctx, tmp, kSanyoAcStateLength, repeat);
}

void sanyoAcGetRaw(SanyoProtocol *Sanyo_, uint8_t *output) {
  sanyoAcChecksum(Sanyo_);

  memcpy(output, Sanyo_->raw, kSanyoAcStateLength);
}

void sanyoAcSetRaw(SanyoProtocol *Sanyo_, const uint8_t newState[]) {
  memcpy(Sanyo_->raw, newState, kSanyoAcStateLength);
}

void sanyoAcOn(SanyoProtocol *Sanyo_)  { sanyoAcSetPower(Sanyo_, true); }
void sanyoAcOff(SanyoProtocol *Sanyo_) { sanyoAcSetPower(Sanyo_, false); }

void sanyoAcSetPower(SanyoProtocol *Sanyo_, const bool on) {
  Sanyo_->Power = on ? kSanyoAcPowerOn : kSanyoAcPowerOff;
}

bool sanyoAcGetPower(SanyoProtocol *Sanyo_) {
  return Sanyo_->Power == kSanyoAcPowerOn;
}

uint8_t sanyoAcGetMode(SanyoProtocol *Sanyo_) { return Sanyo_->Mode; }

void sanyoAcSetMode(SanyoProtocol *Sanyo_, const uint8_t mode) {
  switch (mode) {
    case kSanyoAcAuto:
    case kSanyoAcCool:
    case kSanyoAcDry:
    case kSanyoAcHeat:
      Sanyo_->Mode = mode;
      break;
    default:
      Sanyo_->Mode = kSanyoAcAuto;
  }
}

uint8_t sanyoAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kSanyoAcCool;
    case kHeatOpMode: return kSanyoAcHeat;
    case kDryOpMode:  return kSanyoAcDry;
    default:          return kSanyoAcAuto;
  }
}

opmode_t sanyoAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kSanyoAcCool: return kCoolOpMode;
    case kSanyoAcHeat: return kHeatOpMode;
    case kSanyoAcDry:  return kDryOpMode;
    default:           return kAutoOpMode;
  }
}

void sanyoAcSetTemp(SanyoProtocol *Sanyo_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kSanyoAcTempMin, degrees);
  temp = MIN((uint8_t)kSanyoAcTempMax, temp);
  Sanyo_->Temp = temp - kSanyoAcTempDelta;
}

uint8_t sanyoAcGetTemp(SanyoProtocol *Sanyo_) {
  return Sanyo_->Temp + kSanyoAcTempDelta;
}

void sanyoAcSetSensorTemp(SanyoProtocol *Sanyo_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kSanyoAcTempMin, degrees);
  temp = MIN((uint8_t)kSanyoAcTempMax, temp);
  Sanyo_->SensorTemp = temp - kSanyoAcTempDelta;
}

uint8_t sanyoAcGetSensorTemp(SanyoProtocol *Sanyo_) {
  return Sanyo_->SensorTemp + kSanyoAcTempDelta;
}

void sanyoAcSetFan(SanyoProtocol *Sanyo_, const uint8_t speed) {
  Sanyo_->Fan = speed;
}
uint8_t sanyoAcGetFan(SanyoProtocol *Sanyo_) { return Sanyo_->Fan; }

uint8_t sanyoAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kSanyoAcFanLow;
    case kMediumFanSpeed: return kSanyoAcFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kSanyoAcFanHigh;
    default:              return kSanyoAcFanAuto;
  }
}

fanspeed_t sanyoAcToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kSanyoAcFanHigh:   return kHighFanSpeed;
    case kSanyoAcFanMedium: return kMediumFanSpeed;
    case kSanyoAcFanLow:    return kLowFanSpeed;
    default:                return kAutoFanSpeed;
  }
}

uint8_t sanyoAcGetSwingV(SanyoProtocol *Sanyo_) { return Sanyo_->SwingV; }

void sanyoAcSetSwingV(SanyoProtocol *Sanyo_, const uint8_t setting) {
  if (setting == kSanyoAcSwingVAuto ||
      (setting >= kSanyoAcSwingVLowest && setting <= kSanyoAcSwingVHighest)) {
    Sanyo_->SwingV = setting;
  }
  else {
    Sanyo_->SwingV = kSanyoAcSwingVAuto;
  }
}

uint8_t sanyoAcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kSanyoAcSwingVHighest;
    case kHighSwingV:    return kSanyoAcSwingVHigh;
    case kMiddleSwingV:  return kSanyoAcSwingVUpperMiddle;
    case kLowSwingV:     return kSanyoAcSwingVLow;
    case kLowestSwingV:  return kSanyoAcSwingVLowest;
    default:             return kSanyoAcSwingVAuto;
  }
}

swingv_t sanyoAcToCommonSwingV(const uint8_t setting) {
  switch (setting) {
    case kSanyoAcSwingVHighest:     return kHighestSwingV;
    case kSanyoAcSwingVHigh:        return kHighSwingV;
    case kSanyoAcSwingVUpperMiddle:
    case kSanyoAcSwingVLowerMiddle: return kMiddleSwingV;
    case kSanyoAcSwingVLow:         return kLowSwingV;
    case kSanyoAcSwingVLowest:      return kLowestSwingV;
    default:                        return kAutoSwingV;
  }
}

void sanyoAcSetSleep(SanyoProtocol *Sanyo_, const bool on) {
  Sanyo_->Sleep = on;
}
bool sanyoAcGetSleep(SanyoProtocol *Sanyo_) { return Sanyo_->Sleep; }

void sanyoAcSetSensor(SanyoProtocol *Sanyo_, const bool location) {
  Sanyo_->Sensor = location;
}
bool sanyoAcGetSensor(SanyoProtocol *Sanyo_) { return Sanyo_->Sensor; }

void sanyoAcSetBeep(SanyoProtocol *Sanyo_, const bool on) {
  Sanyo_->Beep = on;
}
bool sanyoAcGetBeep(SanyoProtocol *Sanyo_) { return Sanyo_->Beep; }

uint16_t sanyoAcGetOffTimer(SanyoProtocol *Sanyo_) {
  if (Sanyo_->OffTimer) {
      return Sanyo_->OffHour * 60;
  }
  return 0;
}

void sanyoAcSetOffTimer(SanyoProtocol *Sanyo_, const uint16_t mins) {
  const uint8_t hours = MIN((uint8_t)(mins / 60), (uint8_t)kSanyoAcHourMax);
  Sanyo_->OffTimer = (hours > 0);
  Sanyo_->OffHour = hours;
}

state_t sanyoAcToCommon(SanyoProtocol *Sanyo_) {
  state_t result = state_t_init;
  result.protocol = SANYO_AC;
  result.model = -1;
  result.power = sanyoAcGetPower(Sanyo_);
  result.mode = sanyoAcToCommonMode(Sanyo_->Mode);
  result.celsius = true;
  result.degrees = sanyoAcGetTemp(Sanyo_);
  result.fanspeed = sanyoAcToCommonFanSpeed(Sanyo_->Fan);
  result.sleep = Sanyo_->Sleep ? 0 : -1;
  result.swingv = sanyoAcToCommonSwingV(Sanyo_->SwingV);
  result.beep = Sanyo_->Beep;
  result.swingh = kOffSwingH;
  result.turbo = false;
  result.econo = false;
  result.light = false;
  result.filter = false;
  result.quiet = false;
  result.clean = false;
  result.clock = -1;
  return result;
}

void sanyoAcToString(SanyoProtocol *Sanyo_, char *buf, size_t cap) {
  addBoolToString(buf, cap, sanyoAcGetPower(Sanyo_), kPowerStr, false);
  addModeToString(buf, cap, Sanyo_->Mode, kSanyoAcAuto, kSanyoAcCool,
                  kSanyoAcHeat, kSanyoAcDry, kSanyoAcAuto);
  addTempToString(buf, cap, sanyoAcGetTemp(Sanyo_), true, true);
  addFanToString(buf, cap, Sanyo_->Fan, kSanyoAcFanHigh, kSanyoAcFanLow,
                 kSanyoAcFanAuto, kSanyoAcFanAuto, kSanyoAcFanMedium,
                 kSanyoAcFanHigh);
  addSwingVToString(buf, cap, Sanyo_->SwingV, kSanyoAcSwingVAuto,
                    kSanyoAcSwingVHighest, kSanyoAcSwingVHigh,
                    kSanyoAcSwingVUpperMiddle,
                    kSanyoAcSwingVAuto,
                    kSanyoAcSwingVLowerMiddle,
                    kSanyoAcSwingVLow, kSanyoAcSwingVLowest,
                    kSanyoAcSwingVAuto, kSanyoAcSwingVAuto,
                    kSanyoAcSwingVAuto, kSanyoAcSwingVAuto);
  addBoolToString(buf, cap, Sanyo_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, Sanyo_->Beep, kBeepStr, true);
  addLabeledString(buf, cap, Sanyo_->Sensor ? kRoomStr : kWallStr, kSensorStr,
                   true);
  addTempToString(buf, cap, sanyoAcGetSensorTemp(Sanyo_), true, true);
  const uint16_t offtime = sanyoAcGetOffTimer(Sanyo_);
  if (offtime) {
    char tbuf[16];
    minsToString(tbuf, sizeof(tbuf), offtime);
    addLabeledString(buf, cap, tbuf, kOffTimerStr, true);
  } else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
}

void sanyoAc88StateReset(SanyoAc88Protocol *SanyoAc88_) {
  static const uint8_t kReset[kSanyoAc88StateLength] = {
    0xAA, 0x55, 0xA0, 0x16, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x10};
  memcpy(SanyoAc88_->raw, kReset, kSanyoAc88StateLength);
}

void sanyoAc88Begin(void) {  }

void sanyoAc88Send(ir_send_ctx_t *sctx, SanyoAc88Protocol *SanyoAc88_, const uint16_t repeat) {
  uint8_t tmp[kSanyoAc88StateLength];

  sanyoAc88GetRaw(SanyoAc88_, tmp);

  sendSanyoAc88(sctx, tmp, kSanyoAc88StateLength, repeat);
}

void sanyoAc88GetRaw(SanyoAc88Protocol *SanyoAc88_, uint8_t *output) {
  memcpy(output, SanyoAc88_->raw, kSanyoAc88StateLength);
}

void sanyoAc88SetRaw(SanyoAc88Protocol *SanyoAc88_, const uint8_t newState[]) {
  memcpy(SanyoAc88_->raw, newState, kSanyoAc88StateLength);
}

void sanyoAc88On(SanyoAc88Protocol *SanyoAc88_)  {
  sanyoAc88SetPower(SanyoAc88_, true);
}
void sanyoAc88Off(SanyoAc88Protocol *SanyoAc88_) {
  sanyoAc88SetPower(SanyoAc88_, false);
}

void sanyoAc88SetPower(SanyoAc88Protocol *SanyoAc88_, const bool on) {
  SanyoAc88_->Power = on;
}
bool sanyoAc88GetPower(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Power;
}

uint8_t sanyoAc88GetMode(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Mode;
}

void sanyoAc88SetMode(SanyoAc88Protocol *SanyoAc88_, const uint8_t mode) {
  switch (mode) {
    case kSanyoAc88Auto:
    case kSanyoAc88FeelCool:
    case kSanyoAc88Cool:
    case kSanyoAc88FeelHeat:
    case kSanyoAc88Heat:
    case kSanyoAc88Fan:
      SanyoAc88_->Mode = mode;
      break;
    default:
      SanyoAc88_->Mode = kSanyoAc88Auto;
  }
}

uint8_t sanyoAc88ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kSanyoAc88Cool;
    case kHeatOpMode: return kSanyoAc88Heat;
    case kFanOpMode:  return kSanyoAc88Fan;
    default:          return kSanyoAc88Auto;
  }
}

opmode_t sanyoAc88ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kSanyoAc88FeelCool:
    case kSanyoAc88Cool:     return kCoolOpMode;
    case kSanyoAc88FeelHeat:
    case kSanyoAc88Heat:     return kHeatOpMode;
    case kSanyoAc88Fan:      return kFanOpMode;
    default:                 return kAutoOpMode;
  }
}

void sanyoAc88SetTemp(SanyoAc88Protocol *SanyoAc88_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kSanyoAc88TempMin, degrees);
  SanyoAc88_->Temp = MIN((uint8_t)kSanyoAc88TempMax, temp);
}

uint8_t sanyoAc88GetTemp(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Temp;
}

void sanyoAc88SetFan(SanyoAc88Protocol *SanyoAc88_, const uint8_t speed) {
  SanyoAc88_->Fan = speed;
}
uint8_t sanyoAc88GetFan(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Fan;
}

uint8_t sanyoAc88ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kSanyoAc88FanLow;
    case kMediumFanSpeed: return kSanyoAc88FanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kSanyoAc88FanHigh;
    default:              return kSanyoAc88FanAuto;
  }
}

fanspeed_t sanyoAc88ToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kSanyoAc88FanHigh:   return kHighFanSpeed;
    case kSanyoAc88FanMedium: return kMediumFanSpeed;
    case kSanyoAc88FanLow:    return kLowFanSpeed;
    default:                  return kAutoFanSpeed;
  }
}

uint16_t sanyoAc88GetClock(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->ClockHrs * 60 + SanyoAc88_->ClockMins;
}

void sanyoAc88SetClock(SanyoAc88Protocol *SanyoAc88_,
                       const uint16_t mins_since_midnight) {
  uint16_t mins = MIN(mins_since_midnight, (uint16_t)(23 * 60 + 59));
  SanyoAc88_->ClockMins = mins % 60;
  SanyoAc88_->ClockHrs = mins / 60;
  SanyoAc88_->ClockSecs = 0;
}

void sanyoAc88SetSwingV(SanyoAc88Protocol *SanyoAc88_, const bool on) {
  SanyoAc88_->SwingV = on;
}
bool sanyoAc88GetSwingV(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->SwingV;
}

void sanyoAc88SetTurbo(SanyoAc88Protocol *SanyoAc88_, const bool on) {
  SanyoAc88_->Turbo = on;
}
bool sanyoAc88GetTurbo(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Turbo;
}

void sanyoAc88SetFilter(SanyoAc88Protocol *SanyoAc88_, const bool on) {
  SanyoAc88_->Filter = on;
}
bool sanyoAc88GetFilter(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Filter;
}

void sanyoAc88SetSleep(SanyoAc88Protocol *SanyoAc88_, const bool on) {
  SanyoAc88_->Sleep = on;
}
bool sanyoAc88GetSleep(SanyoAc88Protocol *SanyoAc88_) {
  return SanyoAc88_->Sleep;
}

state_t sanyoAc88ToCommon(SanyoAc88Protocol *SanyoAc88_) {
  state_t result = state_t_init;
  result.protocol = SANYO_AC88;
  result.model = -1;
  result.power = sanyoAc88GetPower(SanyoAc88_);
  result.mode = sanyoAc88ToCommonMode(SanyoAc88_->Mode);
  result.celsius = true;
  result.degrees = sanyoAc88GetTemp(SanyoAc88_);
  result.fanspeed = sanyoAc88ToCommonFanSpeed(SanyoAc88_->Fan);
  result.swingv = SanyoAc88_->SwingV ? kAutoSwingV : kOffSwingV;
  result.filter = SanyoAc88_->Filter;
  result.turbo = SanyoAc88_->Turbo;
  result.sleep = SanyoAc88_->Sleep ? 0 : -1;
  result.clock = sanyoAc88GetClock(SanyoAc88_);
  result.swingh = kOffSwingH;
  result.econo = false;
  result.light = false;
  result.quiet = false;
  result.beep = false;
  result.clean = false;
  return result;
}

void sanyoAc88ToString(SanyoAc88Protocol *SanyoAc88_, char *buf, size_t cap) {
  addBoolToString(buf, cap, sanyoAc88GetPower(SanyoAc88_), kPowerStr, false);
  addModeToString(buf, cap, SanyoAc88_->Mode, kSanyoAc88Auto, kSanyoAc88Cool,
                  kSanyoAc88Heat, kSanyoAc88Auto, kSanyoAc88Fan);
  addTempToString(buf, cap, sanyoAc88GetTemp(SanyoAc88_), true, true);
  addFanToString(buf, cap, SanyoAc88_->Fan, kSanyoAc88FanHigh, kSanyoAc88FanLow,
                 kSanyoAc88FanAuto, kSanyoAc88FanAuto, kSanyoAc88FanMedium,
                 kSanyoAc88FanHigh);
  addBoolToString(buf, cap, SanyoAc88_->SwingV, kSwingVStr, true);
  addBoolToString(buf, cap, SanyoAc88_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, SanyoAc88_->Sleep, kSleepStr, true);
  char tbuf[16];
  minsToString(tbuf, sizeof(tbuf), sanyoAc88GetClock(SanyoAc88_));
  addLabeledString(buf, cap, tbuf, kClockStr, true);
}
