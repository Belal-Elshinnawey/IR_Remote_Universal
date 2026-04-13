// Copyright 2020 Christian Nilsson
#include "ir_Corona.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kCoronaAcHdrMark         3500
#define kCoronaAcHdrSpace        1680
#define kCoronaAcBitMark          450
#define kCoronaAcOneSpace        1270
#define kCoronaAcZeroSpace        420
#define kCoronaAcSpaceGap       10800
#define kCoronaAcFreq              38
#define kCoronaAcOverheadShort      3
#define kCoronaAcOverhead          11
#define kCoronaTolerance            5

void sendCoronaAc(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat) {
  if (nbytes < kCoronaAcSectionBytes) {
      return;
  }
  if (kCoronaAcSectionBytes < nbytes && nbytes < kCoronaAcStateLength) {
      return;
  }

  reset_ir_data_burst(sctx);
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kCoronaAcSections; section++) {
    sendGeneric8(sctx, kCoronaAcHdrMark, kCoronaAcHdrSpace,
                 kCoronaAcBitMark, kCoronaAcOneSpace,
                 kCoronaAcBitMark, kCoronaAcZeroSpace,
                 kCoronaAcBitMark, kCoronaAcSpaceGap,
                 data + pos, kCoronaAcSectionBytes,
                 kCoronaAcFreq, false, 0, 50);
    pos += kCoronaAcSectionBytes;
    if (nbytes <= pos) {
        break;
    }
  }

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeCoronaAc(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  bool isLong = results->rawlen >= kCoronaAcBits * 2;
  if (results->rawlen < 2 * nbits +
      (isLong ? kCoronaAcOverhead : kCoronaAcOverheadShort) - offset) {
    return false;
  }
  if (strict && nbits != kCoronaAcBits && nbits != kCoronaAcBitsShort) {
    return false;
  }

  uint16_t pos = 0;
  for (uint8_t section = 0; section < kCoronaAcSections; section++) {
    uint16_t used = matchGeneric8(results->rawbuf + offset,
                                  results->state + pos,
                                  results->rawlen - offset,
                                  kCoronaAcBitsShort,
                                  kCoronaAcHdrMark, kCoronaAcHdrSpace,
                                  kCoronaAcBitMark, kCoronaAcOneSpace,
                                  kCoronaAcBitMark, kCoronaAcZeroSpace,
                                  kCoronaAcBitMark, kCoronaAcSpaceGap, true,
                                  kTolerance + kCoronaTolerance, kMarkExcess,
                                  false);
    if (!used) {
        return false;
    }
    offset += used;
    pos += kCoronaAcSectionBytes;
    if (results->rawlen <= offset) {
        break;
    }
  }

  if (strict && pos * 8 != kCoronaAcBits && pos * 8 != kCoronaAcBitsShort) {
    return false;
  }

  results->decode_type = CORONA_AC;
  results->bits = pos * 8;
  return true;
}

uint8_t coronaAcGetSectionByte(const uint8_t section) {
  uint8_t b = kCoronaAcSectionLabelBase;
  if (section >= 3) {
    return 0b10010000 | b;
  }
  setBits8(&b, kHighNibble, kNibbleSize, 0b11 << section);
  return b;
}

void coronaAcChecksum(uint8_t* data) {
  CoronaProtocol *p = (CoronaProtocol*)data;
  for (uint8_t i = 0; i < kCoronaAcSections; i++) {
    p->sections[i].Header0 = kCoronaAcSectionHeader0;
    p->sections[i].Header1 = kCoronaAcSectionHeader1;
    p->sections[i].Label = coronaAcGetSectionByte(i);
    p->sections[i].Data0Inv = ~p->sections[i].Data0;
    p->sections[i].Data1Inv = ~p->sections[i].Data1;
  }
}

void coronaAcSetPowerButton(CoronaProtocol *Corona_, const bool on) {
  Corona_->PowerButton = on;
}

void coronaAc_setTimer(CoronaProtocol *Corona_, const uint8_t section,
                              const uint16_t nr_of_mins) {
  uint16_t hsecs = kCoronaAcTimerOff;
  if (1 <= nr_of_mins && nr_of_mins <= kCoronaAcTimerMax) {
    hsecs = nr_of_mins * kCoronaAcTimerUnitsPerMin;
  }
  Corona_->sections[section].Data1 = hsecs >> 8;
  Corona_->sections[section].Data0 = hsecs;
  if (hsecs != kCoronaAcTimerOff) {
    Corona_->Power = true;
    coronaAcSetPowerButton(Corona_, false);
  }
}

uint16_t coronaAc_getTimer(CoronaProtocol *Corona_,
                                  const uint8_t section) {
  uint16_t hsecs = (Corona_->sections[section].Data1 << 8) |
                    Corona_->sections[section].Data0;
  if (hsecs == kCoronaAcTimerOff) {
      return 0;
  }
  return hsecs / kCoronaAcTimerUnitsPerMin;
}

void IRCoronaAc(ir_send_ctx_t *sctx, CoronaProtocol *Corona_, const uint16_t pin, const bool inverted,
                const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  coronaAcStateReset(Corona_);
}

void coronaAcStateReset(CoronaProtocol *Corona_) {
  Corona_->sections[kCoronaAcSettingsSection].Data0 = kCoronaAcSectionData0Base;
  Corona_->sections[kCoronaAcSettingsSection].Data1 = 0x00;
  coronaAcSetPowerButton(Corona_, true);
  coronaAcSetTemp(Corona_, kCoronaAcMinTemp);
  coronaAcSetMode(Corona_, kCoronaAcModeCool);
  coronaAcSetFan(Corona_, kCoronaAcFanAuto);
  coronaAcSetOnTimer(Corona_, kCoronaAcTimerOff);
  coronaAcSetOffTimer(Corona_, kCoronaAcTimerOff);
}

bool coronaAcValidSection(const uint8_t state[], const uint16_t pos,
                          const uint8_t section) {
  if ((section % kCoronaAcSections) * kCoronaAcSectionBytes != pos) {
    return false;
  }
  const CoronaSection *p = (const CoronaSection*)(state + pos);
  if (p->Header0 != kCoronaAcSectionHeader0) {
      return false;
  }
  if (p->Header1 != kCoronaAcSectionHeader1) {
      return false;
  }
  if (p->Label != coronaAcGetSectionByte(section)) {
      return false;
  }
  uint8_t d0invinv = ~p->Data0Inv;
  if (p->Data0 != d0invinv) {
      return false;
  }
  uint8_t d1invinv = ~p->Data1Inv;
  if (p->Data1 != d1invinv) {
      return false;
  }
  return true;
}

void coronaAcBegin(void) { return; }

void coronaAcSend(ir_send_ctx_t *sctx, CoronaProtocol *Corona_, const uint16_t repeat) {
  if (!coronaAcGetOnTimer(Corona_) && !coronaAcGetOffTimer(Corona_)) {
    coronaAcSetPowerButton(Corona_, false);
    uint8_t tmp[kCoronaAcStateLength];

    coronaAcGetRaw(Corona_, tmp);

    sendCoronaAc(sctx, tmp, kCoronaAcStateLength, repeat);
    coronaAcSetPowerButton(Corona_, true);
  }
  uint8_t tmp[kCoronaAcStateLength];

  coronaAcGetRaw(Corona_, tmp);

  sendCoronaAc(sctx, tmp, kCoronaAcStateLength, repeat);
}

void coronaAcGetRaw(CoronaProtocol *Corona_, uint8_t *output) {
  coronaAcChecksum(Corona_->raw);

  memcpy(output, Corona_->raw, kCoronaAcStateLength);
}

void coronaAcSetRaw(CoronaProtocol *Corona_, const uint8_t new_code[],
                    const uint16_t length) {
  memcpy(Corona_->raw, new_code, MIN(length, kCoronaAcStateLength));
}

void coronaAcSetTemp(CoronaProtocol *Corona_, const uint8_t temp) {
  uint8_t degrees = MAX(temp, kCoronaAcMinTemp);
  degrees = MIN(degrees, kCoronaAcMaxTemp);
  Corona_->Temp = degrees - kCoronaAcMinTemp + 1;
}

uint8_t coronaAcGetTemp(CoronaProtocol *Corona_) {
  return Corona_->Temp + kCoronaAcMinTemp - 1;
}

void coronaAcSetPower(CoronaProtocol *Corona_, const bool on) {
  Corona_->Power = on;
  if (on) {
    coronaAcSetOnTimer(Corona_, kCoronaAcTimerOff);
  }
  else {
    coronaAcSetOffTimer(Corona_, kCoronaAcTimerOff);
  }
}

bool coronaAcGetPower(CoronaProtocol *Corona_) { return Corona_->Power; }
bool coronaAcGetPowerButton(CoronaProtocol *Corona_) {
  return Corona_->PowerButton;
}
void coronaAcOn(CoronaProtocol *Corona_) { coronaAcSetPower(Corona_, true); }
void coronaAcOff(CoronaProtocol *Corona_) { coronaAcSetPower(Corona_, false); }

uint8_t coronaAcGetMode(CoronaProtocol *Corona_) { return Corona_->Mode; }

void coronaAcSetMode(CoronaProtocol *Corona_, const uint8_t mode) {
  switch (mode) {
    case kCoronaAcModeCool:
    case kCoronaAcModeDry:
    case kCoronaAcModeFan:
    case kCoronaAcModeHeat:
      Corona_->Mode = mode;
      return;
    default:
      Corona_->Mode = kCoronaAcModeCool;
  }
}

uint8_t coronaAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kFanOpMode:  return kCoronaAcModeFan;
    case kDryOpMode:  return kCoronaAcModeDry;
    case kHeatOpMode: return kCoronaAcModeHeat;
    default:          return kCoronaAcModeCool;
  }
}

opmode_t coronaAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kCoronaAcModeFan:  return kFanOpMode;
    case kCoronaAcModeDry:  return kDryOpMode;
    case kCoronaAcModeHeat: return kHeatOpMode;
    default:                return kCoolOpMode;
  }
}

uint8_t coronaAcGetFan(CoronaProtocol *Corona_) { return Corona_->Fan; }

void coronaAcSetFan(CoronaProtocol *Corona_, const uint8_t speed) {
  if (speed > kCoronaAcFanHigh) {
    Corona_->Fan = kCoronaAcFanAuto;
  }
  else {
    Corona_->Fan = speed;
  }
}

void coronaAcSetEcono(CoronaProtocol *Corona_, const bool on) {
  Corona_->Econo = on;
}
bool coronaAcGetEcono(CoronaProtocol *Corona_) { return Corona_->Econo; }

uint8_t coronaAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kCoronaAcFanLow;
    case kMediumFanSpeed: return kCoronaAcFanMedium;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kCoronaAcFanHigh;
    default:              return kCoronaAcFanAuto;
  }
}

fanspeed_t coronaAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kCoronaAcFanHigh:   return kHighFanSpeed;
    case kCoronaAcFanMedium: return kMediumFanSpeed;
    case kCoronaAcFanLow:    return kLowFanSpeed;
    default:                 return kAutoFanSpeed;
  }
}

void coronaAcSetSwingVToggle(CoronaProtocol *Corona_, const bool on) {
  Corona_->SwingVToggle = on;
}
bool coronaAcGetSwingVToggle(CoronaProtocol *Corona_) {
  return Corona_->SwingVToggle;
}

uint16_t coronaAcGetOnTimer(CoronaProtocol *Corona_) {
  return coronaAc_getTimer(Corona_, kCoronaAcOnTimerSection);
}

void coronaAcSetOnTimer(CoronaProtocol *Corona_, const uint16_t nr_of_mins) {
  coronaAc_setTimer(Corona_, kCoronaAcOnTimerSection, nr_of_mins);
  if (coronaAcGetOnTimer(Corona_)) {
    coronaAcSetOffTimer(Corona_, kCoronaAcTimerOff);
  }
}

uint16_t coronaAcGetOffTimer(CoronaProtocol *Corona_) {
  return coronaAc_getTimer(Corona_, kCoronaAcOffTimerSection);
}

void coronaAcSetOffTimer(CoronaProtocol *Corona_, const uint16_t nr_of_mins) {
  coronaAc_setTimer(Corona_, kCoronaAcOffTimerSection, nr_of_mins);
  if (coronaAcGetOffTimer(Corona_)) {
    coronaAcSetOnTimer(Corona_, kCoronaAcTimerOff);
  }
}

void coronaAcToString(CoronaProtocol *Corona_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Corona_->Power, kPowerStr, false);
  addBoolToString(buf, cap, Corona_->PowerButton, kPowerStr, true);
  addModeToString(buf, cap, Corona_->Mode, 0xFF, kCoronaAcModeCool,
                  kCoronaAcModeHeat, kCoronaAcModeDry, kCoronaAcModeFan);
  addTempToString(buf, cap, coronaAcGetTemp(Corona_), true, true);
  addFanToString(buf, cap, Corona_->Fan, kCoronaAcFanHigh, kCoronaAcFanLow,
                 kCoronaAcFanAuto, kCoronaAcFanAuto, kCoronaAcFanMedium,
                 kCoronaAcFanHigh);
  addBoolToString(buf, cap, Corona_->SwingVToggle, kSwingVStr, true);
  addBoolToString(buf, cap, Corona_->Econo, kEconoStr, true);
  addIntToString(buf, cap, coronaAcGetOnTimer(Corona_), kOnTimerStr, true);
  addIntToString(buf, cap, coronaAcGetOffTimer(Corona_), kOffTimerStr, true);
}

state_t coronaAcToCommon(CoronaProtocol *Corona_) {
  state_t result = {};
  result.protocol = CORONA_AC;
  result.model = -1;
  result.power = Corona_->Power;
  result.mode = coronaAcToCommonMode(Corona_->Mode);
  result.celsius = true;
  result.degrees = coronaAcGetTemp(Corona_);
  result.fanspeed = coronaAcToCommonFanSpeed(Corona_->Fan);
  result.swingv = Corona_->SwingVToggle ? kAutoSwingV : kOffSwingV;
  result.econo = Corona_->Econo;

  result.sleep = -1;
  result.swingh = kOffSwingH;
  result.turbo = false;
  result.quiet = false;
  result.clean = false;
  result.filter = false;
  result.beep = false;
  result.light = false;
  result.clock = -1;
  return result;
}
