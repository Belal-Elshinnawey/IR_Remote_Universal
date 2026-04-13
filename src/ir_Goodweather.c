// Copyright 2019 ribeirodanielf
// Copyright 2019 David Conran
#include "ir_Goodweather.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kGoodweatherBitMark        580
#define kGoodweatherOneSpace       580
#define kGoodweatherZeroSpace      1860
#define kGoodweatherHdrMark        6820
#define kGoodweatherHdrSpace       6820
#define kGoodweatherExtraTolerance 12

void sendGoodweather(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {
  if (nbits != kGoodweatherBits) {
      return;
  }

  enableIROut(sctx, 38, 50);
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kGoodweatherHdrMark, kGoodweatherHdrSpace);

  for (int16_t i = 0; i < nbits; i += 8) {
    uint16_t chunk = (data >> i) & 0xFF;
    chunk = ((~chunk) << 8) | chunk;
    sendData(sctx, kGoodweatherBitMark, kGoodweatherOneSpace,
             kGoodweatherBitMark, kGoodweatherZeroSpace,
             chunk, 16, false);
  }

  add_ir_single_mark(sctx, kGoodweatherBitMark, kGoodweatherHdrSpace);
  add_ir_single_mark(sctx, kGoodweatherBitMark, kDefaultMessageGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeGoodweather(decode_results* results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (2 * nbits) + kHeader + 2 * kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kGoodweatherBits) {
      return false;
  }

  uint64_t dataSoFar = 0;
  uint16_t dataBitsSoFar = 0;
  match_result_t data_result;

  if (!matchMark(results->rawbuf[offset++], kGoodweatherHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kGoodweatherHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  for (; offset <= results->rawlen - 32 && dataBitsSoFar < nbits;
       dataBitsSoFar += 8) {

    data_result = matchData(&(results->rawbuf[offset]), 8,
                            kGoodweatherBitMark, kGoodweatherOneSpace,
                            kGoodweatherBitMark, kGoodweatherZeroSpace,
                            kTolerance + kGoodweatherExtraTolerance,
                            kMarkExcess, false, true);
    if (data_result.success == false) {
        return false;
    }
    offset += data_result.used;
    uint8_t data = (uint8_t)data_result.data;

    data_result = matchData(&(results->rawbuf[offset]), 8,
                            kGoodweatherBitMark, kGoodweatherOneSpace,
                            kGoodweatherBitMark, kGoodweatherZeroSpace,
                            kTolerance + kGoodweatherExtraTolerance,
                            kMarkExcess, false, true);
    if (data_result.success == false) {
        return false;
    }
    offset += data_result.used;
    uint8_t inverted = (uint8_t)data_result.data;
    if (data != (inverted ^ 0xFF)) {
        return false;
    }
    dataSoFar |= (uint64_t)data << dataBitsSoFar;
  }

  if (!matchMark(results->rawbuf[offset++], kGoodweatherBitMark,
                 kTolerance + kGoodweatherExtraTolerance, kMarkExcess)) {
    return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kGoodweatherHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchMark(results->rawbuf[offset++], kGoodweatherBitMark,
                 kTolerance + kGoodweatherExtraTolerance, kMarkExcess)) {
    return false;
  }
  if (offset <= results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kGoodweatherHdrSpace,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  if (strict && (dataBitsSoFar != kGoodweatherBits)) {
      return false;
  }

  results->decode_type = GOODWEATHER;
  results->bits = dataBitsSoFar;
  results->value = dataSoFar;
  results->address = 0;
  results->command = 0;
  return true;
}

void goodweatherAcStateReset(GoodweatherProtocol *Goodweather_) { Goodweather_->raw = kGoodweatherStateInit; }

void goodweatherAcBegin(void) {  }

void goodweatherAcSend(ir_send_ctx_t *sctx, GoodweatherProtocol *Goodweather_, const uint16_t repeat) {
  sendGoodweather(sctx, goodweatherAcGetRaw(Goodweather_), kGoodweatherBits, repeat);
}

uint64_t goodweatherAcGetRaw(GoodweatherProtocol *Goodweather_) { return Goodweather_->raw; }

void goodweatherAcSetRaw(GoodweatherProtocol *Goodweather_, const uint64_t state) { Goodweather_->raw = state; }

void goodweatherAcOn(GoodweatherProtocol *Goodweather_)  { goodweatherAcSetPower(Goodweather_, true); }
void goodweatherAcOff(GoodweatherProtocol *Goodweather_) { goodweatherAcSetPower(Goodweather_, false); }

void goodweatherAcSetPower(GoodweatherProtocol *Goodweather_, const bool on) {
  Goodweather_->Command = kGoodweatherCmdPower;
  Goodweather_->Power = on;
}

bool goodweatherAcGetPower(GoodweatherProtocol *Goodweather_) { return Goodweather_->Power; }

void goodweatherAcSetTemp(GoodweatherProtocol *Goodweather_, const uint8_t temp) {
  uint8_t new_temp = MAX((uint8_t)kGoodweatherTempMin, temp);
  new_temp = MIN((uint8_t)kGoodweatherTempMax, new_temp);
  if (new_temp > goodweatherAcGetTemp(Goodweather_)) {
    Goodweather_->Command = kGoodweatherCmdUpTemp;
  }
  if (new_temp < goodweatherAcGetTemp(Goodweather_)) {
    Goodweather_->Command = kGoodweatherCmdDownTemp;
  }
  Goodweather_->Temp = new_temp - kGoodweatherTempMin;
}

uint8_t goodweatherAcGetTemp(GoodweatherProtocol *Goodweather_) {
  return Goodweather_->Temp + kGoodweatherTempMin;
}

void goodweatherAcSetFan(GoodweatherProtocol *Goodweather_, const uint8_t speed) {
  Goodweather_->Command = kGoodweatherCmdFan;
  switch (speed) {
    case kGoodweatherFanAuto:
    case kGoodweatherFanLow:
    case kGoodweatherFanMed:
    case kGoodweatherFanHigh:
      Goodweather_->Fan = speed;
      break;
    default:
      Goodweather_->Fan = kGoodweatherFanAuto;
  }
}

uint8_t goodweatherAcGetFan(GoodweatherProtocol *Goodweather_) { return Goodweather_->Fan; }

void goodweatherAcSetMode(GoodweatherProtocol *Goodweather_, const uint8_t mode) {
  Goodweather_->Command = kGoodweatherCmdMode;
  switch (mode) {
    case kGoodweatherAuto:
    case kGoodweatherDry:
    case kGoodweatherCool:
    case kGoodweatherFan:
    case kGoodweatherHeat:
      Goodweather_->Mode = mode;
      break;
    default:
      Goodweather_->Mode = kGoodweatherAuto;
  }
}

uint8_t goodweatherAcGetMode(GoodweatherProtocol *Goodweather_) { return Goodweather_->Mode; }

void goodweatherAcSetLight(GoodweatherProtocol *Goodweather_, const bool toggle) {
  Goodweather_->Command = kGoodweatherCmdLight;
  Goodweather_->Light = toggle;
}

bool goodweatherAcGetLight(GoodweatherProtocol *Goodweather_) { return Goodweather_->Light; }

void goodweatherAcSetSleep(GoodweatherProtocol *Goodweather_, const bool toggle) {
  Goodweather_->Command = kGoodweatherCmdSleep;
  Goodweather_->Sleep = toggle;
}

bool goodweatherAcGetSleep(GoodweatherProtocol *Goodweather_) { return Goodweather_->Sleep; }

void goodweatherAcSetTurbo(GoodweatherProtocol *Goodweather_, const bool toggle) {
  Goodweather_->Command = kGoodweatherCmdTurbo;
  Goodweather_->Turbo = toggle;
}

bool goodweatherAcGetTurbo(GoodweatherProtocol *Goodweather_) { return Goodweather_->Turbo; }

void goodweatherAcSetSwing(GoodweatherProtocol *Goodweather_, const uint8_t speed) {
  Goodweather_->Command = kGoodweatherCmdSwing;
  switch (speed) {
    case kGoodweatherSwingOff:
    case kGoodweatherSwingSlow:
    case kGoodweatherSwingFast:
      Goodweather_->Swing = speed;
      break;
    default:
      Goodweather_->Swing = kGoodweatherSwingOff;
  }
}

uint8_t goodweatherAcGetSwing(GoodweatherProtocol *Goodweather_) { return Goodweather_->Swing; }

void goodweatherAcSetCommand(GoodweatherProtocol *Goodweather_, const uint8_t cmd) {
  if (cmd <= kGoodweatherCmdLight) {
      Goodweather_->Command = cmd;
  }
}

uint8_t goodweatherAcGetCommand(GoodweatherProtocol *Goodweather_) { return Goodweather_->Command; }

uint8_t goodweatherAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kGoodweatherCool;
    case kHeatOpMode: return kGoodweatherHeat;
    case kDryOpMode:  return kGoodweatherDry;
    case kFanOpMode:  return kGoodweatherFan;
    default:          return kGoodweatherAuto;
  }
}

uint8_t goodweatherAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kGoodweatherFanLow;
    case kMediumFanSpeed: return kGoodweatherFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kGoodweatherFanHigh;
    default:              return kGoodweatherFanAuto;
  }
}

uint8_t goodweatherAcConvertSwingV(const swingv_t swingv) {
  switch (swingv) {
    case kHighestSwingV:
    case kHighSwingV:
    case kMiddleSwingV: return kGoodweatherSwingFast;
    case kLowSwingV:
    case kLowestSwingV:
    case kAutoSwingV:   return kGoodweatherSwingSlow;
    default:            return kGoodweatherSwingOff;
  }
}

opmode_t goodweatherAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kGoodweatherCool: return kCoolOpMode;
    case kGoodweatherHeat: return kHeatOpMode;
    case kGoodweatherDry:  return kDryOpMode;
    case kGoodweatherFan:  return kFanOpMode;
    default:               return kAutoOpMode;
  }
}

fanspeed_t goodweatherAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kGoodweatherFanHigh: return kMaxFanSpeed;
    case kGoodweatherFanMed:  return kMediumFanSpeed;
    case kGoodweatherFanLow:  return kMinFanSpeed;
    default:                  return kAutoFanSpeed;
  }
}

state_t goodweatherAcToCommon(GoodweatherProtocol *Goodweather_) {
  state_t result;
  result.protocol = GOODWEATHER;
  result.model = -1;
  result.power = Goodweather_->Power;
  result.mode = goodweatherAcToCommonMode(Goodweather_->Mode);
  result.celsius = true;
  result.degrees = goodweatherAcGetTemp(Goodweather_);
  result.fanspeed = goodweatherAcToCommonFanSpeed(Goodweather_->Fan);
  result.swingv = (Goodweather_->Swing == kGoodweatherSwingOff)
                      ? kOffSwingV : kAutoSwingV;
  result.turbo = Goodweather_->Turbo;
  result.light = Goodweather_->Light;
  result.sleep = Goodweather_->Sleep ? 0 : -1;
  result.swingh = kOffSwingH;
  result.quiet = false;
  result.econo = false;
  result.filter = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void goodweatherAcToString(GoodweatherProtocol *Goodweather_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Goodweather_->Power, kPowerStr, false);
  addModeToString(buf, cap, Goodweather_->Mode, kGoodweatherAuto, kGoodweatherCool,
                  kGoodweatherHeat, kGoodweatherDry, kGoodweatherFan);
  addTempToString(buf, cap, goodweatherAcGetTemp(Goodweather_), true, true);
  addFanToString(buf, cap, Goodweather_->Fan, kGoodweatherFanHigh,
                 kGoodweatherFanLow, kGoodweatherFanAuto, kGoodweatherFanAuto,
                 kGoodweatherFanMed, kGoodweatherFanHigh);
  addToggleToString(buf, cap, Goodweather_->Turbo, kTurboStr, true);
  addToggleToString(buf, cap, Goodweather_->Light, kLightStr, true);
  addToggleToString(buf, cap, Goodweather_->Sleep, kSleepStr, true);
  addIntToString(buf, cap, Goodweather_->Swing, kSwingStr, true);
  const char *swing_str;
  switch (Goodweather_->Swing) {
    case kGoodweatherSwingFast: swing_str = kFastStr; break;
    case kGoodweatherSwingSlow: swing_str = kSlowStr; break;
    case kGoodweatherSwingOff:  swing_str = kOffStr;  break;
    default:                    swing_str = kUnknownStr;
  }
  addLabeledString(buf, cap, swing_str, "", false);
  addIntToString(buf, cap, Goodweather_->Command, kCommandStr, true);
  const char *cmd_str;
  switch (Goodweather_->Command) {
    case kGoodweatherCmdPower:    cmd_str = kPowerStr;    break;
    case kGoodweatherCmdMode:     cmd_str = kModeStr;     break;
    case kGoodweatherCmdUpTemp:   cmd_str = kTempUpStr;   break;
    case kGoodweatherCmdDownTemp: cmd_str = kTempDownStr; break;
    case kGoodweatherCmdSwing:    cmd_str = kSwingStr;    break;
    case kGoodweatherCmdFan:      cmd_str = kFanStr;      break;
    case kGoodweatherCmdTimer:    cmd_str = kTimerStr;    break;
    case kGoodweatherCmdAirFlow:  cmd_str = kAirFlowStr;  break;
    case kGoodweatherCmdHold:     cmd_str = kHoldStr;     break;
    case kGoodweatherCmdSleep:    cmd_str = kSleepStr;    break;
    case kGoodweatherCmdTurbo:    cmd_str = kTurboStr;    break;
    case kGoodweatherCmdLight:    cmd_str = kLightStr;    break;
    default:                      cmd_str = kUnknownStr;
  }
  addLabeledString(buf, cap, cmd_str, "", false);
}
