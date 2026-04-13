// Copyright 2017 Schmolders
// Copyright 2019 crankyoldgit
#include "ir_Argo.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kArgoHdrMark    6400
#define kArgoHdrSpace   3300
#define kArgoBitMark    400
#define kArgoOneSpace   2200
#define kArgoZeroSpace  900
#define kArgoGap        kDefaultMessageGap

void sendArgo(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
              const uint16_t repeat) {
  if (nbytes < kArgoStateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kArgoHdrMark, kArgoHdrSpace,
               kArgoBitMark, kArgoOneSpace,
               kArgoBitMark, kArgoZeroSpace,
               0, 0,
               data, nbytes, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeArgo(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kArgoBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                   results->rawlen - offset, nbits,
                   kArgoHdrMark, kArgoHdrSpace,
                   kArgoBitMark, kArgoOneSpace,
                   kArgoBitMark, kArgoZeroSpace,
                   0, 0, true,
                   kUseDefTol, 0, false)) {
      return false;
  }

  if (strict && !argoValidChecksum(results->state, kArgoStateLength)) {
    return false;
  }

  results->decode_type = ARGO;
  results->bits = nbits;
  return true;
}

void IRArgoAC(ir_send_ctx_t *sctx, ArgoProtocol *Argo_, const uint16_t pin, const bool inverted,
              const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  argoStateReset(Argo_);
}

void argoBegin(void) { return; }

void argoSend(ir_send_ctx_t *sctx, ArgoProtocol *Argo_, const uint16_t repeat) {
  uint8_t tmp[kArgoStateLength];

  argoGetRaw(Argo_, tmp);

  sendArgo(sctx, tmp, kArgoStateLength, repeat);
}

void argoSendSensorTemp(ir_send_ctx_t *sctx, const uint8_t temp, const uint16_t repeat) {
  uint8_t tempc = temp - kArgoTempDelta;
  uint8_t check = 52 + tempc;
  uint8_t end = 0b011;

  ArgoProtocol data;
  data.raw[0] = 0b10101100;
  data.raw[1] = 0b11110101;
  data.raw[2] = (tempc << 3) | (check >> 5);
  data.raw[3] = (check << 3) | end;
  for (uint8_t i = 4; i < kArgoStateLength; i++) {
      data.raw[i] = 0x0;
  }
  uint8_t sum = argoCalcChecksum(data.raw, kArgoStateLength);
  data.raw[10] = 0b00000010;
  data.Sum = sum;

  sendArgo(sctx, data.raw, kArgoStateLength, repeat);
}

uint8_t argoCalcChecksum(const uint8_t state[], const uint16_t length) {

  return sumBytes8(state, length - 2, 2);
}

bool argoValidChecksum(const uint8_t state[], const uint16_t length) {
  return ((state[length - 2] >> 2) + (state[length - 1] << 6)) ==
      argoCalcChecksum(state, length);
}

void argoChecksum(ArgoProtocol *Argo_) {
  uint8_t sum = argoCalcChecksum(Argo_->raw, kArgoStateLength);

  Argo_->raw[10] = 0b00000010;
  Argo_->Sum = sum;
}

void argoStateReset(ArgoProtocol *Argo_) {
  for (uint8_t i = 0; i < kArgoStateLength; i++) {
      Argo_->raw[i] = 0x0;
  }

  Argo_->raw[0] = 0b10101100;
  Argo_->raw[1] = 0b11110101;
  Argo_->raw[10] = 0b00000010;
  Argo_->Sum = 0;

  argoOff(Argo_);
  argoSetTemp(Argo_, 20);
  argoSetRoomTemp(Argo_, 25);
  argoSetMode(Argo_, kArgoAuto);
  argoSetFan(Argo_, kArgoFanAuto);
}

void argoGetRaw(ArgoProtocol *Argo_, uint8_t *output) {
  argoChecksum(Argo_);

  memcpy(output, Argo_->raw, kArgoStateLength);
}

void argoSetRaw(ArgoProtocol *Argo_, const uint8_t state[]) {
  memcpy(Argo_->raw, state, kArgoStateLength);
}

void argoOn(ArgoProtocol *Argo_) { argoSetPower(Argo_, true); }

void argoOff(ArgoProtocol *Argo_) { argoSetPower(Argo_, false); }

void argoSetPower(ArgoProtocol *Argo_, const bool on) {
  Argo_->Power = on;
}

bool argoGetPower(ArgoProtocol *Argo_) { return Argo_->Power; }

void argoSetMax(ArgoProtocol *Argo_, const bool on) {
  Argo_->Max = on;
}

bool argoGetMax(ArgoProtocol *Argo_) { return Argo_->Max; }

void argoSetTemp(ArgoProtocol *Argo_, const uint8_t degrees) {
  uint8_t temp = MAX(kArgoMinTemp, degrees);

  temp = MIN(kArgoMaxTemp, temp) - kArgoTempDelta;
  Argo_->Temp = temp;
}

uint8_t argoGetTemp(ArgoProtocol *Argo_) {
  return Argo_->Temp + kArgoTempDelta;
}

void argoSetFan(ArgoProtocol *Argo_, const uint8_t fan) {
  Argo_->Fan = MIN(fan, kArgoFan3);
}

uint8_t argoGetFan(ArgoProtocol *Argo_) {
  return Argo_->Fan;
}

void argoSetFlap(ArgoProtocol *Argo_, const uint8_t flap) {
  Argo_->flap_mode = flap;

}

uint8_t argoGetFlap(ArgoProtocol *Argo_) { return Argo_->flap_mode; }

uint8_t argoGetMode(ArgoProtocol *Argo_) {
  return Argo_->Mode;
}

void argoSetMode(ArgoProtocol *Argo_, const uint8_t mode) {
  switch (mode) {
    case kArgoCool:
    case kArgoDry:
    case kArgoAuto:
    case kArgoOff:
    case kArgoHeat:
    case kArgoHeatAuto:
      Argo_->Mode = mode;
      return;
    default:
      Argo_->Mode = kArgoAuto;
  }
}

void argoSetNight(ArgoProtocol *Argo_, const bool on) {
  Argo_->Night = on;
}

bool argoGetNight(ArgoProtocol *Argo_) { return Argo_->Night; }

void argoSetiFeel(ArgoProtocol *Argo_, const bool on) {
  Argo_->iFeel = on;
}

bool argoGetiFeel(ArgoProtocol *Argo_) { return Argo_->iFeel; }

void argoSetTime(void) {

}

void argoSetRoomTemp(ArgoProtocol *Argo_, const uint8_t degrees) {
  uint8_t temp = MIN(degrees, kArgoMaxRoomTemp);
  temp = MAX(temp, kArgoTempDelta) - kArgoTempDelta;
  Argo_->RoomTemp = temp;
}

uint8_t argoGetRoomTemp(ArgoProtocol *Argo_) {
  return Argo_->RoomTemp + kArgoTempDelta;
}

uint8_t argoConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kArgoCool;
    case kHeatOpMode: return kArgoHeat;
    case kDryOpMode:  return kArgoDry;
    case kOffOpMode:  return kArgoOff;

    default:          return kArgoAuto;
  }
}

uint8_t argoConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:
      return kArgoFan1;
    case kMediumFanSpeed:
      return kArgoFan2;
    case kHighFanSpeed:
    case kMaxFanSpeed:
      return kArgoFan3;
    default:
      return kArgoFanAuto;
  }
}

uint8_t argoConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kArgoFlapFull;
    case kHighSwingV:    return kArgoFlap5;
    case kMiddleSwingV:  return kArgoFlap4;
    case kLowSwingV:     return kArgoFlap3;
    case kLowestSwingV:  return kArgoFlap1;
    default:             return kArgoFlapAuto;
  }
}

opmode_t argoToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kArgoCool: return kCoolOpMode;
    case kArgoHeat: return kHeatOpMode;
    case kArgoDry:  return kDryOpMode;

    default: return kAutoOpMode;
  }
}

fanspeed_t argoToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kArgoFan3: return kMaxFanSpeed;
    case kArgoFan2: return kMediumFanSpeed;
    case kArgoFan1: return kMinFanSpeed;
    default:        return kAutoFanSpeed;
  }
}

state_t argoToCommon(ArgoProtocol *Argo_) {
  state_t result = {};
  result.protocol = ARGO;
  result.power = Argo_->Power;
  result.mode = argoToCommonMode(Argo_->Mode);
  result.celsius = true;
  result.degrees = argoGetTemp(Argo_);
  result.fanspeed = argoToCommonFanSpeed(Argo_->Fan);
  result.turbo = Argo_->Max;
  result.sleep = Argo_->Night ? 0 : -1;

  result.model = -1;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.light = false;
  result.filter = false;
  result.econo = false;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void argoToString(ArgoProtocol *Argo_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Argo_->Power, kPowerStr, false);
  addIntToString(buf, cap, Argo_->Mode, kModeStr, true);
  addIntToString(buf, cap, Argo_->Fan, kFanStr, true);
  addTempToString(buf, cap, argoGetTemp(Argo_), true, true);
  addTempToString(buf, cap, argoGetRoomTemp(Argo_), true, true);
  addBoolToString(buf, cap, Argo_->Max, kMaxStr, true);
  addBoolToString(buf, cap, Argo_->iFeel, kIFeelStr, true);
  addBoolToString(buf, cap, Argo_->Night, kNightStr, true);
}
