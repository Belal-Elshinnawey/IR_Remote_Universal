// Copyright 2015 Kristian Lauszus
// Copyright 2017, 2018, 2019 David Conran
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include "ir_Panasonic.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kPanasonicHdrMark              3456
#define kPanasonicHdrSpace             1728
#define kPanasonicBitMark               432
#define kPanasonicOneSpace             1296
#define kPanasonicZeroSpace             432
#define kPanasonicMinCommandLength   163296
#define kPanasonicEndGap               5000
#define kPanasonicMinGap              74736
#define kPanasonicFreq                36700

#define kPanasonicAcSectionGap        10000
#define kPanasonicAcSection1Length        8
#define kPanasonicAcMessageGap        kDefaultMessageGap
#define kPanasonicAcTolerance            40
#define kPanasonicAcExcess                0
#define kPanasonicAcChecksumInit       0xF4

#define kPanasonicAc32HdrMark          3543
#define kPanasonicAc32BitMark           920
#define kPanasonicAc32HdrSpace         3450
#define kPanasonicAc32OneSpace         2575
#define kPanasonicAc32ZeroSpace         828
#define kPanasonicAc32SectionGap      13946
#define kPanasonicAc32Sections            2
#define kPanasonicAc32BlocksPerSection    2

void sendPanasonic64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kPanasonicHdrMark, kPanasonicHdrSpace,
                kPanasonicBitMark, kPanasonicOneSpace,
                kPanasonicBitMark, kPanasonicZeroSpace,
                kPanasonicBitMark, kPanasonicMinGap,
                kPanasonicMinCommandLength,
                data, nbits, kPanasonicFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendPanasonic(ir_send_ctx_t *sctx, const uint16_t address, const uint32_t data,
                   const uint16_t nbits, const uint16_t repeat) {
  sendPanasonic64(sctx, ((uint64_t)address << 32) | (uint64_t)data, nbits, repeat);
}

uint64_t encodePanasonic(const uint16_t manufacturer,
                         const uint8_t device,
                         const uint8_t subdevice,
                         const uint8_t function) {
  uint8_t checksum = device ^ subdevice ^ function;
  return (((uint64_t)manufacturer << 32) | ((uint64_t)device << 24) |
          ((uint64_t)subdevice << 16) | ((uint64_t)function << 8) | checksum);
}

bool decodePanasonic(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict,
                     const uint32_t manufacturer) {
  if (strict && nbits != kPanasonicBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      kPanasonicHdrMark, kPanasonicHdrSpace,
                      kPanasonicBitMark, kPanasonicOneSpace,
                      kPanasonicBitMark, kPanasonicZeroSpace,
                      kPanasonicBitMark, kPanasonicEndGap, true,
                      kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  uint32_t address = (uint32_t)(data >> 32);
  uint32_t command = (uint32_t)data;
  if (strict) {
    if (address != manufacturer) {
        return false;
    }
    uint8_t checksumOrig = (uint8_t)data;
    uint8_t checksumCalc = (uint8_t)((data >> 24) ^ (data >> 16) ^ (data >> 8));
    if (checksumOrig != checksumCalc) {
        return false;
    }
  }

  results->value = data;
  results->address = address;
  results->command = command;
  results->decode_type = PANASONIC;
  results->bits = nbits;
  return true;
}

void sendPanasonicAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                     const uint16_t repeat) {
  if (nbytes < kPanasonicAcSection1Length) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kPanasonicHdrMark, kPanasonicHdrSpace,
               kPanasonicBitMark, kPanasonicOneSpace,
               kPanasonicBitMark, kPanasonicZeroSpace,
               kPanasonicBitMark, kPanasonicAcSectionGap,
               data, kPanasonicAcSection1Length,
               kPanasonicFreq, false, 0, 50);
  sendGeneric8(sctx, kPanasonicHdrMark, kPanasonicHdrSpace,
               kPanasonicBitMark, kPanasonicOneSpace,
               kPanasonicBitMark, kPanasonicZeroSpace,
               kPanasonicBitMark, kPanasonicAcMessageGap,
               data + kPanasonicAcSection1Length,
               nbytes - kPanasonicAcSection1Length,
               kPanasonicFreq, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodePanasonicAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (strict) {
    if (nbits != kPanasonicAcBits && nbits != kPanasonicAcShortBits) {
      return false;
    }
  }

  if (results->rawlen <= (2 * nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset,
                                kPanasonicAcSection1Length * 8,
                                kPanasonicHdrMark, kPanasonicHdrSpace,
                                kPanasonicBitMark, kPanasonicOneSpace,
                                kPanasonicBitMark, kPanasonicZeroSpace,
                                kPanasonicBitMark, kPanasonicAcSectionGap,
                                false,
                                kPanasonicAcTolerance, kPanasonicAcExcess,
                                false);
  if (!used) {
      return false;
  }
  offset += used;

  if (!matchGeneric8(results->rawbuf + offset,
                     results->state + kPanasonicAcSection1Length,
                     results->rawlen - offset,
                     nbits - kPanasonicAcSection1Length * 8,
                     kPanasonicHdrMark, kPanasonicHdrSpace,
                     kPanasonicBitMark, kPanasonicOneSpace,
                     kPanasonicBitMark, kPanasonicZeroSpace,
                     kPanasonicBitMark, kPanasonicAcMessageGap, true,
                     kPanasonicAcTolerance, kPanasonicAcExcess, false)) {
    return false;
  }

  if (strict) {
    if (results->state[0] != 0x02 || results->state[1] != 0x20 ||
        results->state[8] != 0x02 || results->state[9] != 0x20) {
      return false;
    }
    const uint16_t length = nbits / 8;
    if (length < 2) {
        return false;
    }
    if (results->state[length - 1] !=
        sumBytes8(results->state, length - 1, kPanasonicAcChecksumInit)) {
      return false;
    }
  }

  results->decode_type = PANASONIC_AC;
  results->bits = nbits;
  return true;
}

void sendPanasonicAC32(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                       const uint16_t repeat) {
  uint16_t section_bits;
  uint16_t sections;
  uint16_t blocks;
  if (nbits > kPanasonicAc32Bits / 2) {
    section_bits = nbits / kPanasonicAc32Sections;
    sections = kPanasonicAc32Sections;
    blocks = kPanasonicAc32BlocksPerSection;
  } else {
    section_bits = nbits;
    sections = kPanasonicAc32Sections - 1;
    blocks = kPanasonicAc32BlocksPerSection + 1;
  }

  reset_ir_data_burst(sctx);

  for (uint8_t section = 0; section < sections; section++) {
    uint64_t section_data = GETBITS64(data,
                                      section_bits * (sections - section - 1),
                                      section_bits);
    uint64_t expanded_data = 0;
    for (uint8_t i = 0; i < sizeof(expanded_data); i++) {
      const uint8_t first_byte = (uint8_t)(section_data >> 56);
      for (uint8_t j = 0; j < 2; j++) {
        expanded_data = (expanded_data << 8) | first_byte;
      }
      section_data <<= 8;
    }
    sendGenericMT(sctx, kPanasonicAc32HdrMark, kPanasonicAc32HdrSpace,
                  kPanasonicAc32BitMark, kPanasonicAc32OneSpace,
                  kPanasonicAc32BitMark, kPanasonicAc32ZeroSpace,
                  0, 0, 0,
                  expanded_data, section_bits * 2,
                  kPanasonicFreq, false, blocks - 1, 50);
    sendGenericMT(sctx, kPanasonicAc32HdrMark, kPanasonicAc32HdrSpace,
                  0, 0, 0, 0,
                  kPanasonicAc32BitMark, kPanasonicAc32SectionGap, 0,
                  0, 0, kPanasonicFreq, true, 0, 50);
  }

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodePanasonicAC32(decode_results *results, uint16_t offset,
                         const uint16_t nbits, const bool strict) {
  if (strict && (nbits != kPanasonicAc32Bits &&
                 nbits != kPanasonicAc32Bits / 2)) {
      return false;
  }

  const bool is_long = (nbits > kPanasonicAc32Bits / 2);
  const uint16_t min_length = is_long ?
      kPanasonicAc32Sections * kPanasonicAc32BlocksPerSection *
          ((2 * nbits) + kHeader + kFooter) - 1 + offset :
      (kPanasonicAc32BlocksPerSection + 1) * ((4 * nbits) + kHeader) +
          kFooter - 1 + offset;
  if (results->rawlen < min_length) {
      return false;
  }

  uint16_t sections;
  uint16_t blocks_per_section;
  if (is_long) {
    sections = kPanasonicAc32Sections;
    blocks_per_section = kPanasonicAc32BlocksPerSection;
  } else {
    sections = kPanasonicAc32Sections - 1;
    blocks_per_section = kPanasonicAc32BlocksPerSection + 1;
  }
  const uint16_t bits_per_block = nbits / sections;

  uint64_t data = 0;
  uint64_t section_data = 0;
  uint64_t prev_section_data;

  for (uint16_t block = 0; block < sections * blocks_per_section; block++) {
    prev_section_data = section_data;
    uint16_t used = matchGeneric64(results->rawbuf + offset, &section_data,
                                   results->rawlen - offset, bits_per_block * 2,
                                   kPanasonicAc32HdrMark,
                                   kPanasonicAc32HdrSpace,
                                   kPanasonicAc32BitMark,
                                   kPanasonicAc32OneSpace,
                                   kPanasonicAc32BitMark,
                                   kPanasonicAc32ZeroSpace,
                                   0, 0, false,
                                   kUseDefTol, kMarkExcess, false);
    if (!used) {
        return false;
    }
    offset += used;

    if (block % blocks_per_section == 0) {
      uint64_t shrunk_data = 0;
      uint64_t data_copy = section_data;
      for (uint8_t i = 0; i < sizeof(data_copy); i += 2) {
        const uint8_t first_byte = (uint8_t)GETBITS64(data_copy,
                                                      (sizeof(data_copy) - 1) * 8, 8);
        shrunk_data = (shrunk_data << 8) | first_byte;
        if (strict) {
          const uint8_t next_byte = (uint8_t)GETBITS64(data_copy,
                                                       (sizeof(data_copy) - 2) * 8, 8);
          if (first_byte != next_byte) {
              return false;
          }
        }
        data_copy <<= 16;
      }
      data = (data << bits_per_block) | shrunk_data;
    } else {
      if (strict && section_data != prev_section_data) {
          return false;
      }
      if ((block + 1) % blocks_per_section == 0) {
        uint64_t junk;
        used = matchGeneric64(results->rawbuf + offset, &junk,
                              results->rawlen - offset, 0,
                              kPanasonicAc32HdrMark, kPanasonicAc32HdrSpace,
                              0, 0, 0, 0,
                              kPanasonicAc32BitMark, kPanasonicAc32SectionGap,
                              true, kUseDefTol, kMarkExcess, true);
        if (!used) {
            return false;
        }
        offset += used;
      }
    }
  }

  results->value = data;
  results->decode_type = PANASONIC_AC32;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}

static const uint8_t kPanasonicKnownGoodState[kPanasonicAcStateLength] = {
    0x02, 0x20, 0xE0, 0x04, 0x00, 0x00, 0x00, 0x06, 0x02,
    0x20, 0xE0, 0x04, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00,
    0x00, 0x0E, 0xE0, 0x00, 0x00, 0x81, 0x00, 0x00, 0x00};

bool panasonicAcValidChecksum(const uint8_t *state, const uint16_t length) {
  if (length < 2) {
      return false;
  }
  return (state[length - 1] ==
          sumBytes8(state, length - 1, kPanasonicAcChecksumInit));
}

uint8_t panasonicAcCalcChecksum(const uint8_t *state, const uint16_t length) {
  return sumBytes8(state, length - 1, kPanasonicAcChecksumInit);
}

void panasonicAcFixChecksum(PanasonicProtocol *Panasonic_,
                                   const uint16_t length) {
  Panasonic_->remote_state[length - 1] =
      panasonicAcCalcChecksum(Panasonic_->remote_state, length);
}

void panasonicAcStateReset(PanasonicProtocol *Panasonic_) {
  memcpy(Panasonic_->remote_state, kPanasonicKnownGoodState,
         kPanasonicAcStateLength);
  Panasonic_->_temp = 25;
  Panasonic_->_swingh = kPanasonicAcSwingHMiddle;
}

void panasonicAcBegin(void) {  }

void panasonicAcSend(ir_send_ctx_t *sctx, PanasonicProtocol *Panasonic_, const uint16_t repeat) {
  uint8_t tmp[kPanasonicAcStateLength];

  panasonicAcGetRaw(Panasonic_, tmp);

  sendPanasonicAC(sctx, tmp, kPanasonicAcStateLength,
                  repeat);
}

void panasonicAcGetRaw(PanasonicProtocol *Panasonic_, uint8_t *output) {
  panasonicAcFixChecksum(Panasonic_, kPanasonicAcStateLength);

  memcpy(output, Panasonic_->remote_state, kPanasonicAcStateLength);
}

void panasonicAcSetRaw(PanasonicProtocol *Panasonic_, const uint8_t state[]) {
  memcpy(Panasonic_->remote_state, state, kPanasonicAcStateLength);
}

panasonic_ac_remote_model_t panasonicAcGetModel(PanasonicProtocol *Panasonic_) {
  if (Panasonic_->remote_state[23] == 0x89) {
      return kPanasonicRkr;
  }
  if (Panasonic_->remote_state[17] == 0x00) {
    if ((Panasonic_->remote_state[21] & 0x10) &&
        (Panasonic_->remote_state[23] & 0x01)) {
      return kPanasonicCkp;
    }
    if (Panasonic_->remote_state[23] & 0x80) {
        return kPanasonicJke;
    }
  }
  if (Panasonic_->remote_state[17] == 0x06 &&
      (Panasonic_->remote_state[13] & 0x0F) == 0x02) {
    return kPanasonicLke;
  }
  if (Panasonic_->remote_state[23] == 0x01) {
      return kPanasonicDke;
  }
  if (Panasonic_->remote_state[17] == 0x06) {
      return kPanasonicNke;
  }
  return kPanasonicUnknown;
}

void panasonicAcSetModel(PanasonicProtocol *Panasonic_,
                         const panasonic_ac_remote_model_t model) {
  switch (model) {
    case kPanasonicDke:
    case kPanasonicJke:
    case kPanasonicLke:
    case kPanasonicNke:
    case kPanasonicCkp:
    case kPanasonicRkr:
      break;
    default: return;
  }
  Panasonic_->remote_state[13] &= 0xF0;
  Panasonic_->remote_state[17] = 0x00;
  Panasonic_->remote_state[21] &= 0xEF;
  Panasonic_->remote_state[23] = 0x81;
  Panasonic_->remote_state[25] = 0x00;

  switch (model) {
    case kPanasonicLke:
      Panasonic_->remote_state[13] |= 0x02;
      Panasonic_->remote_state[17] = 0x06;
      break;
    case kPanasonicDke:
      Panasonic_->remote_state[23] = 0x01;
      Panasonic_->remote_state[25] = 0x06;
      panasonicAcSetSwingHorizontal(Panasonic_, Panasonic_->_swingh);
      break;
    case kPanasonicNke:
      Panasonic_->remote_state[17] = 0x06;
      break;
    case kPanasonicJke:
      break;
    case kPanasonicCkp:
      Panasonic_->remote_state[21] |= 0x10;
      Panasonic_->remote_state[23] = 0x01;
      break;
    case kPanasonicRkr:
      Panasonic_->remote_state[13] |= 0x08;
      Panasonic_->remote_state[23] = 0x89;
      break;
    default:
      break;
  }
  panasonicAcSetIon(Panasonic_, panasonicAcGetIon(Panasonic_));
  Panasonic_->_model = model;
}

void panasonicAcSetPower(PanasonicProtocol *Panasonic_, const bool on) {
  if (on) {
    Panasonic_->remote_state[13] |= (uint8_t)(1u << kPanasonicAcPowerOffset);
  }
  else {
    Panasonic_->remote_state[13] &= (uint8_t)~(1u << kPanasonicAcPowerOffset);
  }
}

bool panasonicAcGetPower(PanasonicProtocol *Panasonic_) {
  return GETBIT8(Panasonic_->remote_state[13], kPanasonicAcPowerOffset) != 0;
}

void panasonicAcOn(PanasonicProtocol *Panasonic_) {
  panasonicAcSetPower(Panasonic_, true);
}
void panasonicAcOff(PanasonicProtocol *Panasonic_) {
  panasonicAcSetPower(Panasonic_, false);
}

uint8_t panasonicAcGetMode(PanasonicProtocol *Panasonic_) {
  return GETBITS8(Panasonic_->remote_state[13], kHighNibble, kModeBitsSize);
}

void panasonicAcSetMode(PanasonicProtocol *Panasonic_, const uint8_t desired) {
  uint8_t mode = kPanasonicAcAuto;
  switch (desired) {
    case kPanasonicAcFan:
      panasonicAcSetTemp(Panasonic_, kPanasonicAcFanModeTemp, false);
      mode = desired;
      break;
    case kPanasonicAcAuto:
    case kPanasonicAcCool:
    case kPanasonicAcHeat:
    case kPanasonicAcDry:
      mode = desired;
      panasonicAcSetTemp(Panasonic_, Panasonic_->_temp, true);
      break;
  }
  Panasonic_->remote_state[13] &= 0x0F;
  setBits8(&Panasonic_->remote_state[13], kHighNibble, kModeBitsSize, mode);
}

uint8_t panasonicAcGetTemp(PanasonicProtocol *Panasonic_) {
  return GETBITS8(Panasonic_->remote_state[14], kPanasonicAcTempOffset,
                  kPanasonicAcTempSize);
}

void panasonicAcSetTemp(PanasonicProtocol *Panasonic_, const uint8_t celsius,
                        const bool remember) {
  uint8_t temperature = celsius;
  temperature = MAX(temperature, (uint8_t)kPanasonicAcMinTemp);
  temperature = MIN(temperature, (uint8_t)kPanasonicAcMaxTemp);
  if (remember) {
      Panasonic_->_temp = temperature;
  }
  setBits8(&Panasonic_->remote_state[14], kPanasonicAcTempOffset,
           kPanasonicAcTempSize, temperature);
}

uint8_t panasonicAcGetSwingVertical(PanasonicProtocol *Panasonic_) {
  return GETBITS8(Panasonic_->remote_state[16], kLowNibble, kNibbleSize);
}

void panasonicAcSetSwingVertical(PanasonicProtocol *Panasonic_,
                                 const uint8_t desired_elevation) {
  uint8_t elevation = desired_elevation;
  if (elevation != kPanasonicAcSwingVAuto) {
    elevation = MAX(elevation, (uint8_t)kPanasonicAcSwingVHighest);
    elevation = MIN(elevation, (uint8_t)kPanasonicAcSwingVLowest);
  }
  setBits8(&Panasonic_->remote_state[16], kLowNibble, kNibbleSize, elevation);
}

uint8_t panasonicAcGetSwingHorizontal(PanasonicProtocol *Panasonic_) {
  return GETBITS8(Panasonic_->remote_state[17], kLowNibble, kNibbleSize);
}

void panasonicAcSetSwingHorizontal(PanasonicProtocol *Panasonic_,
                                   const uint8_t desired_direction) {
  switch (desired_direction) {
    case kPanasonicAcSwingHAuto:
    case kPanasonicAcSwingHMiddle:
    case kPanasonicAcSwingHFullLeft:
    case kPanasonicAcSwingHLeft:
    case kPanasonicAcSwingHRight:
    case kPanasonicAcSwingHFullRight:
      break;
    default: return;
  }
  Panasonic_->_swingh = desired_direction;
  uint8_t direction = desired_direction;
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicDke:
    case kPanasonicRkr:
      break;
    case kPanasonicNke:
    case kPanasonicLke:
      direction = kPanasonicAcSwingHMiddle;
      break;
    default:
      return;
  }
  setBits8(&Panasonic_->remote_state[17], kLowNibble, kNibbleSize, direction);
}

void panasonicAcSetFan(PanasonicProtocol *Panasonic_, const uint8_t speed) {
  switch (speed) {
    case kPanasonicAcFanMin:
    case kPanasonicAcFanLow:
    case kPanasonicAcFanMed:
    case kPanasonicAcFanHigh:
    case kPanasonicAcFanMax:
    case kPanasonicAcFanAuto:
      setBits8(&Panasonic_->remote_state[16], kHighNibble, kNibbleSize,
               (uint8_t)(speed + kPanasonicAcFanDelta));
      break;
    default:
      panasonicAcSetFan(Panasonic_, kPanasonicAcFanAuto);
  }
}

uint8_t panasonicAcGetFan(PanasonicProtocol *Panasonic_) {
  return (uint8_t)(GETBITS8(Panasonic_->remote_state[16], kHighNibble,
                            kNibbleSize) - kPanasonicAcFanDelta);
}

bool panasonicAcGetQuiet(PanasonicProtocol *Panasonic_) {
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicRkr:
    case kPanasonicCkp:
      return GETBIT8(Panasonic_->remote_state[21],
                     kPanasonicAcQuietCkpOffset) != 0;
    default:
      return GETBIT8(Panasonic_->remote_state[21],
                     kPanasonicAcQuietOffset) != 0;
  }
}

void panasonicAcSetQuiet(PanasonicProtocol *Panasonic_, const bool on) {
  uint8_t offset;
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicRkr:
    case kPanasonicCkp: offset = kPanasonicAcQuietCkpOffset; break;
    default:            offset = kPanasonicAcQuietOffset;
  }
  if (on) {
      panasonicAcSetPowerful(Panasonic_, false);
  }
  setBit8PTR(&Panasonic_->remote_state[21], offset, on);
}

bool panasonicAcGetPowerful(PanasonicProtocol *Panasonic_) {
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicRkr:
    case kPanasonicCkp:
      return GETBIT8(Panasonic_->remote_state[21],
                     kPanasonicAcPowerfulCkpOffset) != 0;
    default:
      return GETBIT8(Panasonic_->remote_state[21],
                     kPanasonicAcPowerfulOffset) != 0;
  }
}

void panasonicAcSetPowerful(PanasonicProtocol *Panasonic_, const bool on) {
  uint8_t offset;
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicRkr:
    case kPanasonicCkp: offset = kPanasonicAcPowerfulCkpOffset; break;
    default:            offset = kPanasonicAcPowerfulOffset;
  }
  if (on) {
      panasonicAcSetQuiet(Panasonic_, false);
  }
  setBit8PTR(&Panasonic_->remote_state[21], offset, on);
}

uint16_t panasonicAcEncodeTime(const uint8_t hours, const uint8_t mins) {
  return (uint16_t)(MIN(hours, (uint8_t)23) * 60 + MIN(mins, (uint8_t)59));
}

uint16_t panasonicAc_getTime(const uint8_t ptr[]) {
  uint16_t result = (uint16_t)((GETBITS8(ptr[1], kLowNibble,
                                         kPanasonicAcTimeOverflowSize) <<
                                (kPanasonicAcTimeSize -
                                 kPanasonicAcTimeOverflowSize)) +
                               ptr[0]);
  if (result == kPanasonicAcTimeSpecial) {
      return 0;
  }
  return result;
}

uint16_t panasonicAcGetClock(PanasonicProtocol *Panasonic_) {
  return panasonicAc_getTime(&Panasonic_->remote_state[24]);
}

void panasonicAc_setTime(uint8_t * const ptr,
                                const uint16_t mins_since_midnight,
                                const bool round_down) {
  uint16_t corrected = MIN(mins_since_midnight, (uint16_t)kPanasonicAcTimeMax);
  if (round_down) {
      corrected -= corrected % 10;
  }
  if (mins_since_midnight == kPanasonicAcTimeSpecial) {
    corrected = kPanasonicAcTimeSpecial;
  }
  ptr[0] = (uint8_t)corrected;
  setBits8(&ptr[1], kLowNibble, kPanasonicAcTimeOverflowSize,
           (uint8_t)(corrected >> (kPanasonicAcTimeSize -
                                   kPanasonicAcTimeOverflowSize)));
}

void panasonicAcSetClock(PanasonicProtocol *Panasonic_,
                         const uint16_t mins_since_midnight) {
  panasonicAc_setTime(&Panasonic_->remote_state[24], mins_since_midnight,
                      false);
}

uint16_t panasonicAcGetOnTimer(PanasonicProtocol *Panasonic_) {
  return panasonicAc_getTime(&Panasonic_->remote_state[18]);
}

void panasonicAcSetOnTimer(PanasonicProtocol *Panasonic_,
                           const uint16_t mins_since_midnight,
                           const bool enable) {
  setBit8PTR(&Panasonic_->remote_state[13], kPanasonicAcOnTimerOffset, enable);
  panasonicAc_setTime(&Panasonic_->remote_state[18], mins_since_midnight,
                      true);
}

void panasonicAcCancelOnTimer(PanasonicProtocol *Panasonic_) {
  panasonicAcSetOnTimer(Panasonic_, 0, false);
}

bool panasonicAcIsOnTimerEnabled(PanasonicProtocol *Panasonic_) {
  return GETBIT8(Panasonic_->remote_state[13],
                 kPanasonicAcOnTimerOffset) != 0;
}

uint16_t panasonicAcGetOffTimer(PanasonicProtocol *Panasonic_) {
  uint16_t result =
      (uint16_t)((GETBITS8(Panasonic_->remote_state[20], 0, 7) << kNibbleSize) |
                 GETBITS8(Panasonic_->remote_state[19], kHighNibble,
                          kNibbleSize));
  if (result == kPanasonicAcTimeSpecial) {
      return 0;
  }
  return result;
}

void panasonicAcSetOffTimer(PanasonicProtocol *Panasonic_,
                            const uint16_t mins_since_midnight,
                            const bool enable) {
  uint16_t corrected = MIN(mins_since_midnight, (uint16_t)kPanasonicAcTimeMax);
  corrected -= corrected % 10;
  if (mins_since_midnight == kPanasonicAcTimeSpecial) {
    corrected = kPanasonicAcTimeSpecial;
  }
  setBit8PTR(&Panasonic_->remote_state[13], kPanasonicAcOffTimerOffset,
             enable);
  setBits8(&Panasonic_->remote_state[19], kHighNibble, kNibbleSize,
           (uint8_t)corrected);
  setBits8(&Panasonic_->remote_state[20], 0, 7,
           (uint8_t)(corrected >> kNibbleSize));
}

void panasonicAcCancelOffTimer(PanasonicProtocol *Panasonic_) {
  panasonicAcSetOffTimer(Panasonic_, 0, false);
}

bool panasonicAcIsOffTimerEnabled(PanasonicProtocol *Panasonic_) {
  return GETBIT8(Panasonic_->remote_state[13],
                 kPanasonicAcOffTimerOffset) != 0;
}

bool panasonicAcGetIon(PanasonicProtocol *Panasonic_) {
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicDke:
      return GETBIT8(Panasonic_->remote_state[kPanasonicAcIonFilterByte],
                     kPanasonicAcIonFilterOffset) != 0;
    default:
      return false;
  }
}

void panasonicAcSetIon(PanasonicProtocol *Panasonic_, const bool on) {
  if (panasonicAcGetModel(Panasonic_) == kPanasonicDke) {
    setBit8PTR(&Panasonic_->remote_state[kPanasonicAcIonFilterByte],
               kPanasonicAcIonFilterOffset, on);
  }
}

uint8_t panasonicAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kPanasonicAcCool;
    case kHeatOpMode: return kPanasonicAcHeat;
    case kDryOpMode:  return kPanasonicAcDry;
    case kFanOpMode:  return kPanasonicAcFan;
    default:          return kPanasonicAcAuto;
  }
}

uint8_t panasonicAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kPanasonicAcFanMin;
    case kLowFanSpeed:    return kPanasonicAcFanLow;
    case kMediumFanSpeed: return kPanasonicAcFanMed;
    case kHighFanSpeed:   return kPanasonicAcFanHigh;
    case kMaxFanSpeed:    return kPanasonicAcFanMax;
    default:              return kPanasonicAcFanAuto;
  }
}

uint8_t panasonicAcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV:
    case kHighSwingV:
    case kMiddleSwingV:
    case kLowSwingV:
    case kLowestSwingV: return (uint8_t)position;
    default:            return kPanasonicAcSwingVAuto;
  }
}

uint8_t panasonicAcConvertSwingH(const swingh_t position) {
  switch (position) {
    case kLeftMaxSwingH:  return kPanasonicAcSwingHFullLeft;
    case kLeftSwingH:     return kPanasonicAcSwingHLeft;
    case kMiddleSwingH:   return kPanasonicAcSwingHMiddle;
    case kRightSwingH:    return kPanasonicAcSwingHRight;
    case kRightMaxSwingH: return kPanasonicAcSwingHFullRight;
    default:              return kPanasonicAcSwingHAuto;
  }
}

opmode_t panasonicAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kPanasonicAcCool: return kCoolOpMode;
    case kPanasonicAcHeat: return kHeatOpMode;
    case kPanasonicAcDry:  return kDryOpMode;
    case kPanasonicAcFan:  return kFanOpMode;
    default:               return kAutoOpMode;
  }
}

fanspeed_t panasonicAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kPanasonicAcFanMax:  return kMaxFanSpeed;
    case kPanasonicAcFanHigh: return kHighFanSpeed;
    case kPanasonicAcFanMed:  return kMediumFanSpeed;
    case kPanasonicAcFanLow:  return kLowFanSpeed;
    case kPanasonicAcFanMin:  return kMinFanSpeed;
    default:                  return kAutoFanSpeed;
  }
}

swingh_t panasonicAcToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kPanasonicAcSwingHFullLeft:  return kLeftMaxSwingH;
    case kPanasonicAcSwingHLeft:      return kLeftSwingH;
    case kPanasonicAcSwingHMiddle:    return kMiddleSwingH;
    case kPanasonicAcSwingHRight:     return kRightSwingH;
    case kPanasonicAcSwingHFullRight: return kRightMaxSwingH;
    default:                          return kAutoSwingH;
  }
}

swingv_t panasonicAcToCommonSwingV(const uint8_t pos) {
  if (pos >= kPanasonicAcSwingVHighest && pos <= kPanasonicAcSwingVLowest) {
    return (swingv_t)pos;
  }
  return kAutoSwingV;
}

state_t panasonicAcToCommon(PanasonicProtocol *Panasonic_) {
  state_t result;
  result.protocol = PANASONIC_AC;
  result.model = panasonicAcGetModel(Panasonic_);
  result.power = panasonicAcGetPower(Panasonic_);
  result.mode = panasonicAcToCommonMode(panasonicAcGetMode(Panasonic_));
  result.celsius = true;
  result.degrees = panasonicAcGetTemp(Panasonic_);
  result.fanspeed = panasonicAcToCommonFanSpeed(panasonicAcGetFan(Panasonic_));
  result.swingv =
      panasonicAcToCommonSwingV(panasonicAcGetSwingVertical(Panasonic_));
  result.swingh =
      panasonicAcToCommonSwingH(panasonicAcGetSwingHorizontal(Panasonic_));
  result.quiet = panasonicAcGetQuiet(Panasonic_);
  result.turbo = panasonicAcGetPowerful(Panasonic_);
  result.filter = panasonicAcGetIon(Panasonic_);
  result.econo = false;
  result.clean = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void panasonicAcToString(PanasonicProtocol *Panasonic_, char *buf, size_t cap) {
  addModelToString(buf, cap, PANASONIC_AC, panasonicAcGetModel(Panasonic_),
                   false);
  addBoolToString(buf, cap, panasonicAcGetPower(Panasonic_), kPowerStr, true);
  addModeToString(buf, cap, panasonicAcGetMode(Panasonic_), kPanasonicAcAuto,
                  kPanasonicAcCool, kPanasonicAcHeat, kPanasonicAcDry,
                  kPanasonicAcFan);
  addTempToString(buf, cap, panasonicAcGetTemp(Panasonic_), true, true);
  addFanToString(buf, cap, panasonicAcGetFan(Panasonic_), kPanasonicAcFanHigh,
                 kPanasonicAcFanLow, kPanasonicAcFanAuto,
                 kPanasonicAcFanMin, kPanasonicAcFanMed, kPanasonicAcFanMax);
  addSwingVToString(buf, cap, panasonicAcGetSwingVertical(Panasonic_),
                    kPanasonicAcSwingVAuto,
                    kPanasonicAcSwingVHighest, kPanasonicAcSwingVHigh,
                    kPanasonicAcSwingVAuto,
                    kPanasonicAcSwingVMiddle,
                    kPanasonicAcSwingVAuto,
                    kPanasonicAcSwingVLow, kPanasonicAcSwingVLowest,
                    kPanasonicAcSwingVAuto, kPanasonicAcSwingVAuto,
                    kPanasonicAcSwingVAuto, kPanasonicAcSwingVAuto);
  switch (panasonicAcGetModel(Panasonic_)) {
    case kPanasonicJke:
    case kPanasonicCkp:
      break;
    default:
      addSwingHToString(buf, cap, panasonicAcGetSwingHorizontal(Panasonic_),
                        kPanasonicAcSwingHAuto,
                        kPanasonicAcSwingHFullLeft,
                        kPanasonicAcSwingHLeft,
                        kPanasonicAcSwingHMiddle,
                        kPanasonicAcSwingHRight,
                        kPanasonicAcSwingHFullRight,
                        kPanasonicAcSwingHAuto, kPanasonicAcSwingHAuto,
                        kPanasonicAcSwingHAuto, kPanasonicAcSwingHAuto,
                        kPanasonicAcSwingHAuto);
  }
  addBoolToString(buf, cap, panasonicAcGetQuiet(Panasonic_), kQuietStr, true);
  addBoolToString(buf, cap, panasonicAcGetPowerful(Panasonic_), kPowerfulStr,
                  true);
  if (panasonicAcGetModel(Panasonic_) == kPanasonicDke) {
    addBoolToString(buf, cap, panasonicAcGetIon(Panasonic_), kIonStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    minsToString(tmp, sizeof(tmp), panasonicAcGetClock(Panasonic_));
    addLabeledString(buf, cap, tmp, kClockStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (panasonicAcIsOnTimerEnabled(Panasonic_)) {
      minsToString(tmp, sizeof(tmp), panasonicAcGetOnTimer(Panasonic_));
    } else {
      snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOnTimerStr, true);
  }
  {
    char tmp[64];
    tmp[0] = '\0';
    if (panasonicAcIsOffTimerEnabled(Panasonic_)) {
      minsToString(tmp, sizeof(tmp), panasonicAcGetOffTimer(Panasonic_));
    } else {
      snprintf(tmp, sizeof(tmp), "%s", kOffStr);
    }
    addLabeledString(buf, cap, tmp, kOffTimerStr, true);
  }
}

void panasonicAc32StateReset(PanasonicAc32Protocol *PanasonicAc32_) {
  panasonicAc32SetRaw(PanasonicAc32_, kPanasonicAc32KnownGood);
}

void panasonicAc32Begin(void) {  }

void panasonicAc32Send(ir_send_ctx_t *sctx, PanasonicAc32Protocol *PanasonicAc32_,
                       const uint16_t repeat) {
  sendPanasonicAC32(sctx, panasonicAc32GetRaw(PanasonicAc32_), kPanasonicAc32Bits,
                    repeat);
}

uint32_t panasonicAc32GetRaw(PanasonicAc32Protocol *PanasonicAc32_) {
  return PanasonicAc32_->raw;
}
void panasonicAc32SetRaw(PanasonicAc32Protocol *PanasonicAc32_,
                         const uint32_t state) {
  PanasonicAc32_->raw = state;
}

void panasonicAc32SetPowerToggle(PanasonicAc32Protocol *PanasonicAc32_,
                                 const bool on) {
  PanasonicAc32_->PowerToggle = !on;
}

bool panasonicAc32GetPowerToggle(PanasonicAc32Protocol *PanasonicAc32_) {
  return !PanasonicAc32_->PowerToggle;
}

void panasonicAc32SetTemp(PanasonicAc32Protocol *PanasonicAc32_,
                          const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kPanasonicAcMinTemp, degrees);
  temp = MIN((uint8_t)kPanasonicAcMaxTemp, temp);
  PanasonicAc32_->Temp = temp - (kPanasonicAcMinTemp - 1);
}

uint8_t panasonicAc32GetTemp(PanasonicAc32Protocol *PanasonicAc32_) {
  return PanasonicAc32_->Temp + (kPanasonicAcMinTemp - 1);
}

uint8_t panasonicAc32GetMode(PanasonicAc32Protocol *PanasonicAc32_) {
  return PanasonicAc32_->Mode;
}

void panasonicAc32SetMode(PanasonicAc32Protocol *PanasonicAc32_,
                          const uint8_t mode) {
  switch (mode) {
    case kPanasonicAc32Auto:
    case kPanasonicAc32Cool:
    case kPanasonicAc32Dry:
    case kPanasonicAc32Heat:
    case kPanasonicAc32Fan:
      PanasonicAc32_->Mode = mode;
      break;
    default: PanasonicAc32_->Mode = kPanasonicAc32Auto;
  }
}

uint8_t panasonicAc32ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kPanasonicAc32Cool;
    case kHeatOpMode: return kPanasonicAc32Heat;
    case kDryOpMode:  return kPanasonicAc32Dry;
    case kFanOpMode:  return kPanasonicAc32Fan;
    default:          return kPanasonicAc32Auto;
  }
}

opmode_t panasonicAc32ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kPanasonicAc32Cool: return kCoolOpMode;
    case kPanasonicAc32Heat: return kHeatOpMode;
    case kPanasonicAc32Dry:  return kDryOpMode;
    case kPanasonicAc32Fan:  return kFanOpMode;
    default:                 return kAutoOpMode;
  }
}

void panasonicAc32SetFan(PanasonicAc32Protocol *PanasonicAc32_,
                         const uint8_t speed) {
  switch (speed) {
    case kPanasonicAc32FanMin:
    case kPanasonicAc32FanLow:
    case kPanasonicAc32FanMed:
    case kPanasonicAc32FanHigh:
    case kPanasonicAc32FanMax:
    case kPanasonicAc32FanAuto:
      PanasonicAc32_->Fan = speed;
      break;
    default: PanasonicAc32_->Fan = kPanasonicAc32FanAuto;
  }
}

uint8_t panasonicAc32GetFan(PanasonicAc32Protocol *PanasonicAc32_) {
  return PanasonicAc32_->Fan;
}

fanspeed_t panasonicAc32ToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kPanasonicAc32FanMax:  return kMaxFanSpeed;
    case kPanasonicAc32FanHigh: return kHighFanSpeed;
    case kPanasonicAc32FanMed:  return kMediumFanSpeed;
    case kPanasonicAc32FanLow:  return kLowFanSpeed;
    case kPanasonicAc32FanMin:  return kMinFanSpeed;
    default:                    return kAutoFanSpeed;
  }
}

uint8_t panasonicAc32ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kPanasonicAc32FanMin;
    case kLowFanSpeed:    return kPanasonicAc32FanLow;
    case kMediumFanSpeed: return kPanasonicAc32FanMed;
    case kHighFanSpeed:   return kPanasonicAc32FanHigh;
    case kMaxFanSpeed:    return kPanasonicAc32FanMax;
    default:              return kPanasonicAc32FanAuto;
  }
}

bool panasonicAc32GetSwingHorizontal(PanasonicAc32Protocol *PanasonicAc32_) {
  return PanasonicAc32_->SwingH != 0;
}

void panasonicAc32SetSwingHorizontal(PanasonicAc32Protocol *PanasonicAc32_,
                                     const bool on) {
  PanasonicAc32_->SwingH = on;
}

uint8_t panasonicAc32GetSwingVertical(PanasonicAc32Protocol *PanasonicAc32_) {
  return PanasonicAc32_->SwingV;
}

void panasonicAc32SetSwingVertical(PanasonicAc32Protocol *PanasonicAc32_,
                                   const uint8_t pos) {
  uint8_t elevation = pos;
  if (elevation != kPanasonicAc32SwingVAuto) {
    elevation = MAX(elevation, (uint8_t)kPanasonicAcSwingVHighest);
    elevation = MIN(elevation, (uint8_t)kPanasonicAcSwingVLowest);
  }
  PanasonicAc32_->SwingV = elevation;
}

swingv_t panasonicAc32ToCommonSwingV(const uint8_t pos) {
  return panasonicAcToCommonSwingV(pos);
}

uint8_t panasonicAc32ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV:
    case kHighSwingV:
    case kMiddleSwingV:
    case kLowSwingV:
    case kLowestSwingV: return (uint8_t)position;
    default:            return kPanasonicAc32SwingVAuto;
  }
}

void panasonicAc32ToString(PanasonicAc32Protocol *PanasonicAc32_,
                           char *buf, size_t cap) {
  addBoolToString(buf, cap, panasonicAc32GetPowerToggle(PanasonicAc32_),
                  kPowerToggleStr, false);
  addModeToString(buf, cap, PanasonicAc32_->Mode, kPanasonicAc32Auto,
                  kPanasonicAc32Cool, kPanasonicAc32Heat, kPanasonicAc32Dry,
                  kPanasonicAc32Fan);
  addTempToString(buf, cap, panasonicAc32GetTemp(PanasonicAc32_), true, true);
  addFanToString(buf, cap, PanasonicAc32_->Fan, kPanasonicAc32FanHigh,
                 kPanasonicAc32FanLow, kPanasonicAc32FanAuto,
                 kPanasonicAc32FanMin, kPanasonicAc32FanMed,
                 kPanasonicAc32FanMax);
  addBoolToString(buf, cap, PanasonicAc32_->SwingH, kSwingHStr, true);
  addSwingVToString(buf, cap, panasonicAc32GetSwingVertical(PanasonicAc32_),
                    kPanasonicAc32SwingVAuto,
                    kPanasonicAcSwingVHighest, kPanasonicAcSwingVHigh,
                    kPanasonicAc32SwingVAuto,
                    kPanasonicAcSwingVMiddle,
                    kPanasonicAc32SwingVAuto,
                    kPanasonicAcSwingVLow, kPanasonicAcSwingVLowest,
                    kPanasonicAc32SwingVAuto, kPanasonicAc32SwingVAuto,
                    kPanasonicAc32SwingVAuto, kPanasonicAc32SwingVAuto);
}

state_t panasonicAc32ToCommon(PanasonicAc32Protocol *PanasonicAc32_,
                              const state_t *prev) {
  state_t result;
  if (prev != NULL) {
    result = *prev;
  } else {
    result.power = false;
  }
  result.protocol = PANASONIC_AC32;
  result.model = -1;
  if (panasonicAc32GetPowerToggle(PanasonicAc32_)) {
    result.power = !result.power;
  }
  result.mode = panasonicAc32ToCommonMode(panasonicAc32GetMode(PanasonicAc32_));
  result.celsius = true;
  result.degrees = panasonicAc32GetTemp(PanasonicAc32_);
  result.fanspeed =
      panasonicAc32ToCommonFanSpeed(panasonicAc32GetFan(PanasonicAc32_));
  result.swingv = panasonicAc32ToCommonSwingV(
      panasonicAc32GetSwingVertical(PanasonicAc32_));
  result.swingh = panasonicAc32GetSwingHorizontal(PanasonicAc32_)
                      ? kAutoSwingH : kOffSwingH;
  result.quiet = false;
  result.turbo = false;
  result.filter = false;
  result.econo = false;
  result.clean = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}
