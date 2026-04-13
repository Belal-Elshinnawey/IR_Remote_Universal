// Copyright 2022 David Conran
// Copyright 2022 Nico Thien
#include "ir_Bosch.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

const uint8_t kBosch144TempMap[kBosch144TempRange] = {
    0b00001,
    0b00000,
    0b00010,
    0b00110,
    0b00100,
    0b01100,
    0b01110,
    0b01010,
    0b01000,
    0b11000,
    0b11010,
    0b10010,
    0b10000,
    0b10100,
    0b10110
};

const uint8_t kBosch144Off[12] = {0xB2, 0x4D, 0x7B, 0x84, 0xE0, 0x1F,
                                  0xB2, 0x4D, 0x7B, 0x84, 0xE0, 0x1F};

const uint8_t kBosch144DefaultState[kBosch144StateLength] = {
  0xB2, 0x4D, 0x1F, 0xE0, 0xC8, 0x37,
  0xB2, 0x4D, 0x1F, 0xE0, 0xC8, 0x37,
  0xD5, 0x65, 0x00, 0x00, 0x00, 0x3A};

void bosch144SetInvertBytes(Bosch144Protocol *Bosch144_) {
  for (uint8_t i = 0; i <= 10; i += 2) {
    Bosch144_->raw[i + 1] = ~Bosch144_->raw[i];
  }
}

void bosch144SetCheckSumS3(Bosch144Protocol *Bosch144_) {
  Bosch144_->ChecksumS3 = sumBytes8(&(Bosch144_->raw[12]), 5, 0);
}

void sendBosch144(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat) {
  if (nbytes % kBosch144BytesPerSection != 0) {
      return;
  }
  reset_ir_data_burst(sctx);
  for (uint16_t offset = 0; offset < nbytes;
       offset += kBosch144BytesPerSection) {
    sendGeneric8(sctx, kBoschHdrMark, kBoschHdrSpace,
                 kBoschBitMark, kBoschOneSpace,
                 kBoschBitMark, kBoschZeroSpace,
                 kBoschBitMark, kBoschFooterSpace,
                 data + offset, kBosch144BytesPerSection,
                 kBoschFreq, true, 0, 50);
  }
  add_ir_single_mark(sctx, 0, kDefaultMessageGap);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void IRBosch144Ac(ir_send_ctx_t *sctx, Bosch144Protocol *Bosch144_, const uint16_t pin, const bool inverted,
                  const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  bosch144StateReset(Bosch144_);
}

void bosch144StateReset(Bosch144Protocol *Bosch144_) {
  bosch144SetRaw(Bosch144_, kBosch144DefaultState, kBosch144StateLength);
  bosch144SetPower(Bosch144_, true);
}

void bosch144Begin(void) { return; }

void bosch144Send(ir_send_ctx_t *sctx, Bosch144Protocol *Bosch144_, const uint16_t repeat) {
  if (!Bosch144_->powerFlag) {
    sendBosch144(sctx, kBosch144Off, sizeof(kBosch144Off), repeat);
  } else {
    uint8_t tmp[kBosch144StateLength];

    bosch144GetRaw(Bosch144_, tmp);

    sendBosch144(sctx, tmp, kBosch144StateLength, repeat);
  }
}

void bosch144GetRaw(Bosch144Protocol *Bosch144_, uint8_t *output) {
  bosch144SetInvertBytes(Bosch144_);
  bosch144SetCheckSumS3(Bosch144_);

  memcpy(output, Bosch144_->raw, kBosch144StateLength);
}

void bosch144SetRaw(Bosch144Protocol *Bosch144_, const uint8_t new_code[], const uint16_t length) {
  const uint16_t len = MIN(length, kBosch144StateLength);
  const uint16_t lenOff = sizeof(kBosch144Off);

  if (memcmp(kBosch144Off, new_code, MIN(lenOff, len)) == 0) {
    bosch144SetPower(Bosch144_, false);
  }
  else {
    bosch144SetPower(Bosch144_, true);
  }
  memcpy(Bosch144_->raw, new_code, len);
}

void bosch144SetPower(Bosch144Protocol *Bosch144_, const bool on) {
  Bosch144_->powerFlag = on;
}

bool bosch144GetPower(Bosch144Protocol *Bosch144_) {
  return Bosch144_->powerFlag;
}

void bosch144SetTempRaw(Bosch144Protocol *Bosch144_, const uint8_t code) {
  Bosch144_->TempS1 = Bosch144_->TempS2 = code >> 1;
  Bosch144_->TempS3 = code & 1;
}

void bosch144SetTemp(Bosch144Protocol *Bosch144_, const uint8_t degrees) {
  uint8_t temp = MAX(kBosch144TempMin, degrees);
  temp = MIN(kBosch144TempMax, temp);
  bosch144SetTempRaw(Bosch144_, kBosch144TempMap[temp - kBosch144TempMin]);
}

uint8_t bosch144GetTemp(Bosch144Protocol *Bosch144_) {
  uint8_t temp = (Bosch144_->TempS1 << 1) + Bosch144_->TempS3;
  uint8_t retemp = 25;
  for (uint8_t i = 0; i < kBosch144TempRange; i++) {
    if (temp == kBosch144TempMap[i]) {
      retemp = kBosch144TempMin + i;
    }
  }
  return retemp;
}

void bosch144SetFan(Bosch144Protocol *Bosch144_, const uint16_t speed) {
  Bosch144_->FanS1 = Bosch144_->FanS2 = speed >> 6;
  Bosch144_->FanS3 = speed & 0b111111;
}

uint16_t bosch144GetFan(Bosch144Protocol *Bosch144_) {
  return (Bosch144_->FanS1 << 6) + Bosch144_->FanS3;
}

void bosch144SetMode(Bosch144Protocol *Bosch144_, const uint8_t mode) {
  Bosch144_->ModeS1 = Bosch144_->ModeS2 = mode >> 1;
  Bosch144_->ModeS3 = mode & 0b1;
  if (mode == kBosch144Auto || mode == kBosch144Dry) {
    Bosch144_->FanS1 = Bosch144_->FanS2 = 0b000;
    Bosch144_->FanS3 = kBosch144FanAuto0;
  }
}

uint8_t bosch144GetMode(Bosch144Protocol *Bosch144_) {
  return (Bosch144_->ModeS1 << 1) + Bosch144_->ModeS3;
}

void bosch144SetQuiet(Bosch144Protocol *Bosch144_, const bool on) {
  Bosch144_->Quiet = on;
  bosch144SetFan(Bosch144_, kBosch144FanAuto);
}

bool bosch144GetQuiet(Bosch144Protocol *Bosch144_) { return Bosch144_->Quiet; }

uint8_t bosch144ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kBosch144Cool;
    case kHeatOpMode: return kBosch144Heat;
    case kDryOpMode:  return kBosch144Dry;
    case kFanOpMode:  return kBosch144Fan;
    default:          return kBosch144Auto;
  }
}

uint16_t bosch144ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kBosch144Fan20;
    case kLowFanSpeed:    return kBosch144Fan40;
    case kMediumFanSpeed: return kBosch144Fan60;
    case kHighFanSpeed:   return kBosch144Fan80;
    case kMaxFanSpeed:    return kBosch144Fan100;
    default:              return kBosch144FanAuto;
  }
}

opmode_t bosch144ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kBosch144Cool: return kCoolOpMode;
    case kBosch144Heat: return kHeatOpMode;
    case kBosch144Dry:  return kDryOpMode;
    case kBosch144Fan:  return kFanOpMode;
    default:            return kAutoOpMode;
  }
}

fanspeed_t bosch144ToCommonFanSpeed(const uint16_t speed) {
  switch (speed) {
    case kBosch144Fan100: return kMaxFanSpeed;
    case kBosch144Fan80:  return kHighFanSpeed;
    case kBosch144Fan60:  return kMediumFanSpeed;
    case kBosch144Fan40:  return kLowFanSpeed;
    case kBosch144Fan20:  return kMinFanSpeed;
    default:              return kAutoFanSpeed;
  }
}

state_t bosch144ToCommon(Bosch144Protocol *Bosch144_) {
  state_t result = {};
  result.protocol = BOSCH144;
  result.power = bosch144GetPower(Bosch144_);
  result.mode = bosch144ToCommonMode(bosch144GetMode(Bosch144_));
  result.celsius = true;
  result.degrees = bosch144GetTemp(Bosch144_);
  result.fanspeed = bosch144ToCommonFanSpeed(bosch144GetFan(Bosch144_));
  result.quiet = bosch144GetQuiet(Bosch144_);

  result.model = -1;
  result.turbo = false;
  result.swingv = kOffSwingV;
  result.swingh = kOffSwingH;
  result.light = false;
  result.filter = false;
  result.econo = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  result.sleep = -1;
  return result;
}

void bosch144ToString(Bosch144Protocol *Bosch144_, char *buf, size_t cap) {
  addBoolToString(buf, cap, bosch144GetPower(Bosch144_), kPowerStr, false);
  addModeToString(buf, cap, bosch144GetMode(Bosch144_), kBosch144Auto, kBosch144Cool,
                  kBosch144Heat, kBosch144Dry, kBosch144Fan);
  addFanToString(buf, cap, bosch144ToCommonFanSpeed(bosch144GetFan(Bosch144_)),
                 kHighFanSpeed, kLowFanSpeed, kAutoFanSpeed,
                 kAutoFanSpeed, kMediumFanSpeed, kMaxFanSpeed);
  addTempToString(buf, cap, bosch144GetTemp(Bosch144_), true, true);
  addBoolToString(buf, cap, Bosch144_->Quiet, kQuietStr, true);
}

bool decodeBosch144(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits +
                        kBosch144NrOfSections * (kHeader + kFooter) -
                        1 + offset) {
    return false;
  }
  if (strict && nbits != kBosch144Bits) {
      return false;
  }
  if (nbits % 8 != 0) {
      return false;
  }
  if (nbits % kBosch144NrOfSections != 0) {
      return false;
  }

  const uint16_t kSectionBits = nbits / kBosch144NrOfSections;
  const uint16_t kSectionBytes = kSectionBits / 8;
  const uint16_t kNBytes = kSectionBytes * kBosch144NrOfSections;
  for (uint16_t pos = 0, section = 0;
       pos < kNBytes;
       pos += kSectionBytes, section++) {
    uint16_t used = matchGeneric8(results->rawbuf + offset,
                                  results->state + pos,
                                  results->rawlen - offset, kSectionBits,
                                  kBoschHdrMark, kBoschHdrSpace,
                                  kBoschBitMark, kBoschOneSpace,
                                  kBoschBitMark, kBoschZeroSpace,
                                  kBoschBitMark, kBoschFooterSpace,
                                  section >= kBosch144NrOfSections - 1,
                                  kUseDefTol, kMarkExcess, true);
    if (!used) {
        return false;
    }
    offset += used;
  }

  results->decode_type = BOSCH144;
  results->bits = nbits;
  return true;
}
