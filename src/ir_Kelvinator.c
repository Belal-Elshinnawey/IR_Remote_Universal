// Copyright 2016 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_Kelvinator.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kKelvinatorTick           85
#define kKelvinatorHdrMarkTicks   106
#define kKelvinatorHdrMark        (kKelvinatorHdrMarkTicks * kKelvinatorTick)
#define kKelvinatorHdrSpaceTicks  53
#define kKelvinatorHdrSpace       (kKelvinatorHdrSpaceTicks * kKelvinatorTick)
#define kKelvinatorBitMarkTicks   8
#define kKelvinatorBitMark        (kKelvinatorBitMarkTicks * kKelvinatorTick)
#define kKelvinatorOneSpaceTicks  18
#define kKelvinatorOneSpace       (kKelvinatorOneSpaceTicks * kKelvinatorTick)
#define kKelvinatorZeroSpaceTicks 6
#define kKelvinatorZeroSpace      (kKelvinatorZeroSpaceTicks * kKelvinatorTick)
#define kKelvinatorGapSpaceTicks  235
#define kKelvinatorGapSpace       (kKelvinatorGapSpaceTicks * kKelvinatorTick)

#define kKelvinatorCmdFooter      0x2
#define kKelvinatorCmdFooterBits  3

void sendKelvinator(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  if (nbytes < kKelvinatorStateLength) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kKelvinatorHdrMark, kKelvinatorHdrSpace,
               kKelvinatorBitMark, kKelvinatorOneSpace,
               kKelvinatorBitMark, kKelvinatorZeroSpace,
               0, 0, data, 4, 38, false, 0, 50);

  sendData(sctx, kKelvinatorBitMark, kKelvinatorOneSpace,
           kKelvinatorBitMark, kKelvinatorZeroSpace,
           kKelvinatorCmdFooter, kKelvinatorCmdFooterBits, false);
  add_ir_single_mark(sctx, kKelvinatorBitMark, kKelvinatorGapSpace);

  sendGeneric8(sctx, 0, 0,
               kKelvinatorBitMark, kKelvinatorOneSpace,
               kKelvinatorBitMark, kKelvinatorZeroSpace,
               kKelvinatorBitMark, kKelvinatorGapSpace * 2,
               data + 4, 4, 38, false, 0, 50);

  sendGeneric8(sctx, kKelvinatorHdrMark, kKelvinatorHdrSpace,
               kKelvinatorBitMark, kKelvinatorOneSpace,
               kKelvinatorBitMark, kKelvinatorZeroSpace,
               0, 0, data + 8, 4, 38, false, 0, 50);

  sendData(sctx, kKelvinatorBitMark, kKelvinatorOneSpace,
           kKelvinatorBitMark, kKelvinatorZeroSpace,
           kKelvinatorCmdFooter, kKelvinatorCmdFooterBits, false);
  add_ir_single_mark(sctx, kKelvinatorBitMark, kKelvinatorGapSpace);

  sendGeneric8(sctx, 0, 0,
               kKelvinatorBitMark, kKelvinatorOneSpace,
               kKelvinatorBitMark, kKelvinatorZeroSpace,
               kKelvinatorBitMark, kKelvinatorGapSpace * 2,
               data + 12, 4, 38, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeKelvinator(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (results->rawlen <=
      2 * (nbits + kKelvinatorCmdFooterBits) + (kHeader + kFooter + 1) * 2 - 1
      + offset) {
    return false;
  }
  if (strict && nbits != kKelvinatorBits) {
      return false;
  }

  int8_t pos = 0;
  for (uint8_t s = 0; s < 2; s++) {
    match_result_t data_result;
    uint16_t used;

    used = matchGeneric8(results->rawbuf + offset, results->state + pos,
                       results->rawlen - offset, 32,
                       kKelvinatorHdrMark, kKelvinatorHdrSpace,
                       kKelvinatorBitMark, kKelvinatorOneSpace,
                       kKelvinatorBitMark, kKelvinatorZeroSpace,
                       0, 0, false,
                       kUseDefTol, kMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += 4;

    data_result = matchData(&(results->rawbuf[offset]), kKelvinatorCmdFooterBits,
                            kKelvinatorBitMark, kKelvinatorOneSpace,
                            kKelvinatorBitMark, kKelvinatorZeroSpace,
                            kUseDefTol, kMarkExcess, false, true);
    if (data_result.success == false) {
        return false;
    }
    if (data_result.data != kKelvinatorCmdFooter) {
        return false;
    }
    offset += data_result.used;

    used = matchGeneric8(results->rawbuf + offset, results->state + pos,
                       results->rawlen - offset, 32,
                       kKelvinatorBitMark, kKelvinatorGapSpace,
                       kKelvinatorBitMark, kKelvinatorOneSpace,
                       kKelvinatorBitMark, kKelvinatorZeroSpace,
                       kKelvinatorBitMark, kKelvinatorGapSpace * 2,
                       s > 0,
                       kUseDefTol, kMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += 4;
  }

  results->decode_type = KELVINATOR;
  results->bits = nbits;
  return true;
}

#define kKelvinatorChecksumStart 10U

uint8_t kelvinatorCalcBlockChecksum(const uint8_t *block,
                                    const uint16_t length) {
  uint8_t sum = kKelvinatorChecksumStart;

  for (uint8_t i = 0; i < 4 && i < length - 1; i++, block++) {
    sum += (*block & 0x0F);
  }

  for (uint8_t i = 4; i < length - 1; i++, block++) {
      sum += (*block >> 4);
  }

  return sum & 0x0F;
}

void kelvinatorAcChecksum(KelvinatorProtocol *Kelvinator_) {
  Kelvinator_->Sum1 = kelvinatorCalcBlockChecksum(
      Kelvinator_->raw, kKelvinatorStateLength / 2);
  Kelvinator_->Sum2 = kelvinatorCalcBlockChecksum(
      Kelvinator_->raw + 8, kKelvinatorStateLength / 2);
}

bool kelvinatorAcValidChecksum(const uint8_t state[], const uint16_t length) {
  for (uint16_t offset = 0; offset + 7 < length; offset += 8) {
    if (GETBITS8(state[offset + 7], kHighNibble, kNibbleSize) !=
        kelvinatorCalcBlockChecksum(state + offset,
                                    kKelvinatorStateLength / 2)) {
      return false;
    }
  }
  return true;
}

void kelvinatorAcStateReset(KelvinatorProtocol *Kelvinator_) {
  memset(Kelvinator_->raw, 0, kKelvinatorStateLength);
  Kelvinator_->raw[3] = 0x50;
  Kelvinator_->raw[11] = 0x70;
}

void kelvinatorAcBegin(void) {  }

void kelvinatorAcFixup(KelvinatorProtocol *Kelvinator_) {

  if (Kelvinator_->Mode != kKelvinatorCool &&
      Kelvinator_->Mode != kKelvinatorDry) {
    kelvinatorAcSetXFan(Kelvinator_, false);
  }

  Kelvinator_->raw[8]  = Kelvinator_->raw[0];
  Kelvinator_->raw[9]  = Kelvinator_->raw[1];
  Kelvinator_->raw[10] = Kelvinator_->raw[2];
  kelvinatorAcChecksum(Kelvinator_);
}

void kelvinatorAcSend(ir_send_ctx_t *sctx, KelvinatorProtocol *Kelvinator_, const uint16_t repeat) {
  uint8_t tmp[kKelvinatorStateLength];

  kelvinatorAcGetRaw(Kelvinator_, tmp);

  sendKelvinator(sctx, tmp, kKelvinatorStateLength, repeat);
}

void kelvinatorAcGetRaw(KelvinatorProtocol *Kelvinator_, uint8_t *output) {
  kelvinatorAcFixup(Kelvinator_);

  memcpy(output, Kelvinator_->raw, kKelvinatorStateLength);
}

void kelvinatorAcSetRaw(KelvinatorProtocol *Kelvinator_, const uint8_t new_code[]) {
  memcpy(Kelvinator_->raw, new_code, kKelvinatorStateLength);
}

void kelvinatorAcOn(KelvinatorProtocol *Kelvinator_)  { kelvinatorAcSetPower(Kelvinator_, true); }
void kelvinatorAcOff(KelvinatorProtocol *Kelvinator_) { kelvinatorAcSetPower(Kelvinator_, false); }

void kelvinatorAcSetPower(KelvinatorProtocol *Kelvinator_, const bool on) { Kelvinator_->Power = on; }
bool kelvinatorAcGetPower(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->Power; }

void kelvinatorAcSetTemp(KelvinatorProtocol *Kelvinator_, const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kKelvinatorMinTemp, degrees);
  temp = MIN((uint8_t)kKelvinatorMaxTemp, temp);
  Kelvinator_->Temp = temp - kKelvinatorMinTemp;
}

uint8_t kelvinatorAcGetTemp(KelvinatorProtocol *Kelvinator_) {
  return Kelvinator_->Temp + kKelvinatorMinTemp;
}

void kelvinatorAcSetFan(KelvinatorProtocol *Kelvinator_, const uint8_t speed) {
  uint8_t fan = MIN((uint8_t)kKelvinatorFanMax, speed);
  if (fan != Kelvinator_->Fan) {
    Kelvinator_->BasicFan = MIN((uint8_t)kKelvinatorBasicFanMax, fan);
    Kelvinator_->Fan = fan;
    kelvinatorAcSetTurbo(Kelvinator_, false);
  }
}

uint8_t kelvinatorAcGetFan(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->Fan; }

uint8_t kelvinatorAcGetMode(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->Mode; }

void kelvinatorAcSetMode(KelvinatorProtocol *Kelvinator_, const uint8_t mode) {
  switch (mode) {
    case kKelvinatorAuto:
    case kKelvinatorDry:
      kelvinatorAcSetTemp(Kelvinator_, kKelvinatorAutoTemp);
      __attribute__((fallthrough));
    case kKelvinatorHeat:
    case kKelvinatorCool:
    case kKelvinatorFan:
      Kelvinator_->Mode = mode;
      break;
    default:
      kelvinatorAcSetTemp(Kelvinator_, kKelvinatorAutoTemp);
      Kelvinator_->Mode = kKelvinatorAuto;
      break;
  }
}

void kelvinatorAcSetSwingVertical(KelvinatorProtocol *Kelvinator_,
                                  const bool automatic,
                                  const uint8_t position) {
  Kelvinator_->SwingAuto = (automatic || Kelvinator_->SwingH);
  uint8_t new_position = position;
  if (!automatic) {
    switch (position) {
      case kKelvinatorSwingVHighest:
      case kKelvinatorSwingVUpperMiddle:
      case kKelvinatorSwingVMiddle:
      case kKelvinatorSwingVLowerMiddle:
      case kKelvinatorSwingVLowest:
        break;
      default:
        new_position = kKelvinatorSwingVOff;
    }
  } else {
    switch (position) {
      case kKelvinatorSwingVAuto:
      case kKelvinatorSwingVLowAuto:
      case kKelvinatorSwingVMiddleAuto:
      case kKelvinatorSwingVHighAuto:
        break;
      default:
        new_position = kKelvinatorSwingVAuto;
    }
  }
  Kelvinator_->SwingV = new_position;
}

bool kelvinatorAcGetSwingVerticalAuto(KelvinatorProtocol *Kelvinator_) {
  return Kelvinator_->SwingV & 0x01;
}

uint8_t kelvinatorAcGetSwingVerticalPosition(KelvinatorProtocol *Kelvinator_) {
  return Kelvinator_->SwingV;
}

void kelvinatorAcSetSwingHorizontal(KelvinatorProtocol *Kelvinator_, const bool on) {
  Kelvinator_->SwingH = on;
  Kelvinator_->SwingAuto = (on || (Kelvinator_->SwingV & 0x01));
}

bool kelvinatorAcGetSwingHorizontal(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->SwingH; }

void kelvinatorAcSetQuiet(KelvinatorProtocol *Kelvinator_, const bool on) { Kelvinator_->Quiet = on; }
bool kelvinatorAcGetQuiet(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->Quiet; }

void kelvinatorAcSetIonFilter(KelvinatorProtocol *Kelvinator_, const bool on) { Kelvinator_->IonFilter = on; }
bool kelvinatorAcGetIonFilter(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->IonFilter; }

void kelvinatorAcSetLight(KelvinatorProtocol *Kelvinator_, const bool on) { Kelvinator_->Light = on; }
bool kelvinatorAcGetLight(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->Light; }

void kelvinatorAcSetXFan(KelvinatorProtocol *Kelvinator_, const bool on) { Kelvinator_->XFan = on; }
bool kelvinatorAcGetXFan(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->XFan; }

void kelvinatorAcSetTurbo(KelvinatorProtocol *Kelvinator_, const bool on) { Kelvinator_->Turbo = on; }
bool kelvinatorAcGetTurbo(KelvinatorProtocol *Kelvinator_) { return Kelvinator_->Turbo; }

uint8_t kelvinatorAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kKelvinatorCool;
    case kHeatOpMode: return kKelvinatorHeat;
    case kDryOpMode:  return kKelvinatorDry;
    case kFanOpMode:  return kKelvinatorFan;
    default:          return kKelvinatorAuto;
  }
}

uint8_t kelvinatorAcConvertSwingV(const swingv_t swingv) {
  switch (swingv) {
    case kHighestSwingV: return kKelvinatorSwingVHighest;
    case kHighSwingV:    return kKelvinatorSwingVHighAuto;
    case kMiddleSwingV:  return kKelvinatorSwingVMiddle;
    case kLowSwingV:     return kKelvinatorSwingVLowAuto;
    case kLowestSwingV:  return kKelvinatorSwingVLowest;
    default:             return kKelvinatorSwingVAuto;
  }
}

opmode_t kelvinatorAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kKelvinatorCool: return kCoolOpMode;
    case kKelvinatorHeat: return kHeatOpMode;
    case kKelvinatorDry:  return kDryOpMode;
    case kKelvinatorFan:  return kFanOpMode;
    default:              return kAutoOpMode;
  }
}

fanspeed_t kelvinatorAcToCommonFanSpeed(const uint8_t speed) {
  return (fanspeed_t)speed;
}

state_t kelvinatorAcToCommon(KelvinatorProtocol *Kelvinator_) {
  state_t result;
  result.protocol = KELVINATOR;
  result.model = -1;
  result.power = Kelvinator_->Power;
  result.mode = kelvinatorAcToCommonMode(Kelvinator_->Mode);
  result.celsius = true;
  result.degrees = kelvinatorAcGetTemp(Kelvinator_);
  result.fanspeed = kelvinatorAcToCommonFanSpeed(Kelvinator_->Fan);
  result.swingv = Kelvinator_->SwingV ? kAutoSwingV : kOffSwingV;
  result.swingh = Kelvinator_->SwingH ? kAutoSwingH : kOffSwingH;
  result.quiet = Kelvinator_->Quiet;
  result.turbo = Kelvinator_->Turbo;
  result.light = Kelvinator_->Light;
  result.filter = Kelvinator_->IonFilter;
  result.clean = Kelvinator_->XFan;

  result.econo = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void kelvinatorAcToString(KelvinatorProtocol *Kelvinator_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Kelvinator_->Power, kPowerStr, false);
  addModeToString(buf, cap, Kelvinator_->Mode, kKelvinatorAuto, kKelvinatorCool,
                  kKelvinatorHeat, kKelvinatorDry, kKelvinatorFan);
  addTempToString(buf, cap, kelvinatorAcGetTemp(Kelvinator_), true, true);
  addFanToString(buf, cap, Kelvinator_->Fan, kKelvinatorFanMax, kKelvinatorFanMin,
                 kKelvinatorFanAuto, kKelvinatorFanAuto,
                 kKelvinatorBasicFanMax, kKelvinatorFanMax);
  addBoolToString(buf, cap, Kelvinator_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, Kelvinator_->Quiet, kQuietStr, true);
  addBoolToString(buf, cap, Kelvinator_->XFan, kXFanStr, true);
  addBoolToString(buf, cap, Kelvinator_->IonFilter, kIonStr, true);
  addBoolToString(buf, cap, Kelvinator_->Light, kLightStr, true);
  addBoolToString(buf, cap, Kelvinator_->SwingH, kSwingHStr, true);
  addSwingVToString(buf, cap, Kelvinator_->SwingV,
                    kKelvinatorSwingVAuto,
                    kKelvinatorSwingVHighest,
                    kKelvinatorSwingVHighAuto,
                    kKelvinatorSwingVUpperMiddle,
                    kKelvinatorSwingVMiddle,
                    kKelvinatorSwingVLowerMiddle,
                    kKelvinatorSwingVLowAuto,
                    kKelvinatorSwingVLowest,
                    kKelvinatorSwingVOff,
                    kKelvinatorSwingVAuto,
                    kKelvinatorSwingVAuto,
                    kKelvinatorSwingVAuto);
}
