// Copyright 2016 sillyfrog
// Copyright 2017 sillyfrog, crankyoldgit
// Copyright 2018-2022 crankyoldgit
// Copyright 2019 pasna (IRDaikin160 / Daikin176)

#include <string.h>
#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_utils.h"
#include "ir_Daikin.h"
#include <stdint.h>
#include <stdbool.h>

bool daikinValidChecksum(const uint8_t *state, const uint16_t length) {

  if (length < kDaikinSection1Length ||
      state[kDaikinByteChecksum1] !=
          sumBytes8(state, kDaikinSection1Length - 1, 0)) {
    return false;
  }

  if (length < kDaikinSection1Length + kDaikinSection2Length ||
      state[kDaikinByteChecksum2] !=
          sumBytes8(state + kDaikinSection1Length,
                    kDaikinSection2Length - 1, 0)) {
    return false;
  }

  if (length < kDaikinSection1Length + kDaikinSection2Length + 2 ||
      state[length - 1] !=
          sumBytes8(state + kDaikinSection1Length + kDaikinSection2Length,
                    length - (kDaikinSection1Length +
                              kDaikinSection2Length) - 1, 0)) {
    return false;
  }
  return true;
}

bool _daikin2ValidChecksum(const uint8_t *state, const uint16_t length) {

  if (length < kDaikin2Section1Length) {
      return false;
  }
  if (state[kDaikin2Section1Length - 1] !=
      sumBytes8(state, kDaikin2Section1Length - 1, 0)) {
    return false;
  }
  if (length < kDaikin2Section1Length + kDaikin2Section2Length) {
      return false;
  }
  if (state[length - 1] !=
      sumBytes8(state + kDaikin2Section1Length,
                length - kDaikin2Section1Length - 1, 0)) {
    return false;
  }
  return true;
}

bool daikinTwoSectionValidChecksum(const uint8_t *state,
                                          const uint16_t length,
                                          const uint16_t sec1len) {
  if (length <= sec1len - 1) {
      return false;
  }
  if (state[sec1len - 1] != sumBytes8(state, sec1len - 1, 0)) {
      return false;
  }
  if (length <= sec1len + 1) {
      return false;
  }
  if (state[length - 1] != sumBytes8(state + sec1len, length - sec1len - 1, 0)) {
    return false;
  }
  return true;
}

bool _daikin216ValidChecksum(const uint8_t *state, const uint16_t length) {
  return daikinTwoSectionValidChecksum(state, length, kDaikin216Section1Length);
}

bool _daikin160ValidChecksum(const uint8_t *state, const uint16_t length) {
  return daikinTwoSectionValidChecksum(state, length, kDaikin160Section1Length);
}

bool _daikin176ValidChecksum(const uint8_t *state, const uint16_t length) {
  return daikinTwoSectionValidChecksum(state, length, kDaikin176Section1Length);
}

uint8_t _daikin128CalcFirstChecksum(const uint8_t *state) {
  return sumNibbles8(state, kDaikin128SectionLength - 1,
                     state[kDaikin128SectionLength - 1] & 0x0F) & 0x0F;
}

uint8_t _daikin128CalcSecondChecksum(const uint8_t *state) {
  return sumNibbles8(state + kDaikin128SectionLength,
                     kDaikin128SectionLength - 1, 0);
}

bool _daikin128ValidChecksum(const uint8_t *state) {
  if ((state[kDaikin128SectionLength - 1] >> 4) !=
      _daikin128CalcFirstChecksum(state)) {
    return false;
  }
  if (state[kDaikin128StateLength - 1] != _daikin128CalcSecondChecksum(state)) {
    return false;
  }
  return true;
}

bool _daikin152ValidChecksum(const uint8_t *state, const uint16_t length) {
  if (length <= 1) {
      return false;
  }
  return state[length - 1] == sumBytes8(state, length - 1, 0);
}

uint8_t _daikin64CalcChecksum(const uint64_t state) {
  uint64_t data = GETBITS64(state, 0, kDaikin64ChecksumOffset);
  uint8_t result = 0;
  for (; data; data >>= 4) {
      result += GETBITS64(data, 0, 4);
  }
  return result & 0xF;
}

bool _daikin64ValidChecksum(const uint64_t state) {
  return GETBITS64(state, kDaikin64ChecksumOffset, kDaikin64ChecksumSize) ==
         _daikin64CalcChecksum(state);
}

void sendDaikin(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat) {
  if (nbytes < kDaikinStateLengthShort) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric64(sctx, 0, 0,
               kDaikinBitMark, kDaikinOneSpace,
               kDaikinBitMark, kDaikinZeroSpace,
               kDaikinBitMark, kDaikinZeroSpace + kDaikinGap,
               (uint64_t)0, kDaikinHeaderLength, 38, false, 0, 50);

  uint16_t offset = 0;

  if (nbytes < kDaikinStateLength) {
    sendGeneric64(sctx, kDaikinHdrMark, kDaikinHdrSpace, kDaikinBitMark,
                 kDaikinOneSpace, kDaikinBitMark, kDaikinZeroSpace,
                 kDaikinBitMark, kDaikinZeroSpace + kDaikinGap,
                 kDaikinFirstHeader64, 64, 38, false, 0, 50);
  } else {
    sendGeneric8(sctx, kDaikinHdrMark, kDaikinHdrSpace, kDaikinBitMark,
                 kDaikinOneSpace, kDaikinBitMark, kDaikinZeroSpace,
                 kDaikinBitMark, kDaikinZeroSpace + kDaikinGap,
                 data, kDaikinSection1Length, 38, false, 0, 50);
    offset += kDaikinSection1Length;
  }

  sendGeneric8(sctx, kDaikinHdrMark, kDaikinHdrSpace, kDaikinBitMark,
               kDaikinOneSpace, kDaikinBitMark, kDaikinZeroSpace,
               kDaikinBitMark, kDaikinZeroSpace + kDaikinGap,
               data + offset, kDaikinSection2Length, 38, false, 0, 50);
  offset += kDaikinSection2Length;

  sendGeneric8(sctx, kDaikinHdrMark, kDaikinHdrSpace, kDaikinBitMark,
               kDaikinOneSpace, kDaikinBitMark, kDaikinZeroSpace,
               kDaikinBitMark, kDaikinZeroSpace + kDaikinGap,
               data + offset, nbytes - offset, 38, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (results->rawlen < (2 * (nbits + kDaikinHeaderLength) +
                         kDaikinSections * (kHeader + kFooter) + kFooter - 1) +
                            offset) {
    return false;
  }
  if (strict && nbits != kDaikinBits) {
      return false;
  }

  match_result_t data_result;

  data_result = matchData(&(results->rawbuf[offset]), kDaikinHeaderLength,
                          kDaikinBitMark, kDaikinOneSpace,
                          kDaikinBitMark, kDaikinZeroSpace,
                          kDaikinTolerance, kDaikinMarkExcess, false, true);
  offset += data_result.used;
  if (!data_result.success) {
      return false;
  }
  if (data_result.data) {
      return false;
  }
  if (!matchMark(results->rawbuf[offset++], kDaikinBitMark,
                 kDaikinTolerance, kDaikinMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kDaikinZeroSpace + kDaikinGap,
                  kDaikinTolerance, kDaikinMarkExcess)) {
      return false;
  }

  const uint8_t ksectionSize[kDaikinSections] = {
      kDaikinSection1Length, kDaikinSection2Length, kDaikinSection3Length};
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikinSections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikinHdrMark, kDaikinHdrSpace,
        kDaikinBitMark, kDaikinOneSpace,
        kDaikinBitMark, kDaikinZeroSpace,
        kDaikinBitMark, kDaikinZeroSpace + kDaikinGap,
        section >= kDaikinSections - 1,
        kDaikinTolerance, kDaikinMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (pos * 8 != kDaikinBits) {
        return false;
    }
    if (!daikinValidChecksum(results->state, kDaikinStateLength)) {
        return false;
    }
  }
  results->decode_type = DAIKIN;
  results->bits = nbits;
  return true;
}

void sendDaikin2(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat) {
  if (nbytes < kDaikin2Section1Length) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric64(sctx, kDaikin2LeaderMark, kDaikin2LeaderSpace,
                0, 0, 0, 0, 0, 0, (uint64_t)0,
                0, kDaikin2Freq, false, 0, 50);

  sendGeneric8(sctx, kDaikin2HdrMark, kDaikin2HdrSpace, kDaikin2BitMark,
               kDaikin2OneSpace, kDaikin2BitMark, kDaikin2ZeroSpace,
               kDaikin2BitMark, kDaikin2Gap, data, kDaikin2Section1Length,
               kDaikin2Freq, false, 0, 50);

  sendGeneric8(sctx, kDaikin2HdrMark, kDaikin2HdrSpace, kDaikin2BitMark,
               kDaikin2OneSpace, kDaikin2BitMark, kDaikin2ZeroSpace,
               kDaikin2BitMark, kDaikin2Gap, data + kDaikin2Section1Length,
               nbytes - kDaikin2Section1Length, kDaikin2Freq, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin2(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader + kFooter) + kHeader - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDaikin2Bits) {
      return false;
  }

  const uint8_t ksectionSize[kDaikin2Sections] = {kDaikin2Section1Length,
                                                  kDaikin2Section2Length};
  if (!matchMark(results->rawbuf[offset++], kDaikin2LeaderMark,
                 kTolerance + kDaikin2Tolerance, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kDaikin2LeaderSpace,
                  kTolerance + kDaikin2Tolerance, kMarkExcess)) {
      return false;
  }

  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin2Sections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikin2HdrMark, kDaikin2HdrSpace,
        kDaikin2BitMark, kDaikin2OneSpace,
        kDaikin2BitMark, kDaikin2ZeroSpace,
        kDaikin2BitMark, kDaikin2Gap,
        section >= kDaikin2Sections - 1,
        kTolerance + kDaikin2Tolerance, kDaikinMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (pos * 8 != kDaikin2Bits) {
        return false;
    }
    if (!_daikin2ValidChecksum(results->state, kDaikin2StateLength)) {
        return false;
    }
  }
  results->decode_type = DAIKIN2;
  results->bits = nbits;
  return true;
}

void sendDaikin216(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kDaikin216Section1Length) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kDaikin216HdrMark, kDaikin216HdrSpace, kDaikin216BitMark,
               kDaikin216OneSpace, kDaikin216BitMark, kDaikin216ZeroSpace,
               kDaikin216BitMark, kDaikin216Gap, data, kDaikin216Section1Length,
               kDaikin216Freq, false, 0, kDutyDefault);
  sendGeneric8(sctx, kDaikin216HdrMark, kDaikin216HdrSpace, kDaikin216BitMark,
               kDaikin216OneSpace, kDaikin216BitMark, kDaikin216ZeroSpace,
               kDaikin216BitMark, kDaikin216Gap,
               data + kDaikin216Section1Length,
               nbytes - kDaikin216Section1Length,
               kDaikin216Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin216(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDaikin216Bits) {
      return false;
  }

  const uint8_t ksectionSize[kDaikin216Sections] = {kDaikin216Section1Length,
                                                    kDaikin216Section2Length};
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin216Sections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikin216HdrMark, kDaikin216HdrSpace,
        kDaikin216BitMark, kDaikin216OneSpace,
        kDaikin216BitMark, kDaikin216ZeroSpace,
        kDaikin216BitMark, kDaikin216Gap,
        section >= kDaikin216Sections - 1,
        kDaikinTolerance, kDaikinMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (pos * 8 != kDaikin216Bits) {
        return false;
    }
    if (!_daikin216ValidChecksum(results->state, kDaikin216StateLength)) {
      return false;
    }
  }
  results->decode_type = DAIKIN216;
  results->bits = nbits;
  return true;
}

void sendDaikin160(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kDaikin160Section1Length) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kDaikin160HdrMark, kDaikin160HdrSpace, kDaikin160BitMark,
               kDaikin160OneSpace, kDaikin160BitMark, kDaikin160ZeroSpace,
               kDaikin160BitMark, kDaikin160Gap, data, kDaikin160Section1Length,
               kDaikin160Freq, false, 0, kDutyDefault);
  sendGeneric8(sctx, kDaikin160HdrMark, kDaikin160HdrSpace, kDaikin160BitMark,
               kDaikin160OneSpace, kDaikin160BitMark, kDaikin160ZeroSpace,
               kDaikin160BitMark, kDaikin160Gap,
               data + kDaikin160Section1Length,
               nbytes - kDaikin160Section1Length,
               kDaikin160Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin160(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDaikin160Bits) {
      return false;
  }

  const uint8_t ksectionSize[kDaikin160Sections] = {kDaikin160Section1Length,
                                                    kDaikin160Section2Length};
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin160Sections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikin160HdrMark, kDaikin160HdrSpace,
        kDaikin160BitMark, kDaikin160OneSpace,
        kDaikin160BitMark, kDaikin160ZeroSpace,
        kDaikin160BitMark, kDaikin160Gap,
        section >= kDaikin160Sections - 1,
        kDaikinTolerance, kDaikinMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (!_daikin160ValidChecksum(results->state, kDaikin160StateLength)) {
      return false;
    }
  }
  results->decode_type = DAIKIN160;
  results->bits = nbits;
  return true;
}

void sendDaikin176(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kDaikin176Section1Length) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kDaikin176HdrMark, kDaikin176HdrSpace, kDaikin176BitMark,
               kDaikin176OneSpace, kDaikin176BitMark, kDaikin176ZeroSpace,
               kDaikin176BitMark, kDaikin176Gap, data, kDaikin176Section1Length,
               kDaikin176Freq, false, 0, kDutyDefault);
  sendGeneric8(sctx, kDaikin176HdrMark, kDaikin176HdrSpace, kDaikin176BitMark,
               kDaikin176OneSpace, kDaikin176BitMark, kDaikin176ZeroSpace,
               kDaikin176BitMark, kDaikin176Gap,
               data + kDaikin176Section1Length,
               nbytes - kDaikin176Section1Length,
               kDaikin176Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin176(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDaikin176Bits) {
      return false;
  }

  const uint8_t ksectionSize[kDaikin176Sections] = {kDaikin176Section1Length,
                                                    kDaikin176Section2Length};
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin176Sections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikin176HdrMark, kDaikin176HdrSpace,
        kDaikin176BitMark, kDaikin176OneSpace,
        kDaikin176BitMark, kDaikin176ZeroSpace,
        kDaikin176BitMark, kDaikin176Gap,
        section >= kDaikin176Sections - 1,
        kDaikinTolerance, kDaikinMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (!_daikin176ValidChecksum(results->state, kDaikin176StateLength)) {
      return false;
    }
  }
  results->decode_type = DAIKIN176;
  results->bits = nbits;
  return true;
}

void sendDaikin128(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kDaikin128SectionLength) {
      return;
  }

  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kDaikin128LeaderMark, kDaikin128LeaderSpace);
  add_ir_single_mark(sctx, kDaikin128LeaderMark, kDaikin128LeaderSpace);

  sendGeneric8(sctx, kDaikin128HdrMark, kDaikin128HdrSpace, kDaikin128BitMark,
               kDaikin128OneSpace, kDaikin128BitMark, kDaikin128ZeroSpace,
               kDaikin128BitMark, kDaikin128Gap,
               data, kDaikin128SectionLength,
               kDaikin128Freq, false, 0, kDutyDefault);

  sendGeneric8(sctx, 0, 0, kDaikin128BitMark, kDaikin128OneSpace,
               kDaikin128BitMark, kDaikin128ZeroSpace,
               kDaikin128FooterMark, kDaikin128Gap,
               data + kDaikin128SectionLength,
               nbytes - kDaikin128SectionLength,
               kDaikin128Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin128(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader) + kFooter - 1 + offset) {
    return false;
  }
  if (nbits / 8 <= kDaikin128SectionLength) {
      return false;
  }
  if (strict && nbits != kDaikin128Bits) {
      return false;
  }

  for (uint8_t i = 0; i < 2; i++) {
    if (!matchMark(results->rawbuf[offset++], kDaikin128LeaderMark,
                   kDaikinTolerance, kDaikinMarkExcess)) {
        return false;
    }
    if (!matchSpace(results->rawbuf[offset++], kDaikin128LeaderSpace,
                    kDaikinTolerance, kDaikinMarkExcess)) {
        return false;
    }
  }

  const uint16_t ksectionSize[kDaikin128Sections] = {
      kDaikin128SectionLength,
      (uint16_t)(nbits / 8 - kDaikin128SectionLength)};
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin128Sections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        section == 0 ? kDaikin128HdrMark : 0,
        section == 0 ? kDaikin128HdrSpace : 0,
        kDaikin128BitMark, kDaikin128OneSpace,
        kDaikin128BitMark, kDaikin128ZeroSpace,
        section > 0 ? kDaikin128FooterMark : kDaikin128BitMark,
        kDaikin128Gap,
        section > 0,
        kDaikinTolerance, kDaikinMarkExcess, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (!_daikin128ValidChecksum(results->state)) {
        return false;
    }
  }
  results->decode_type = DAIKIN128;
  results->bits = nbits;
  return true;
}

void sendDaikin152(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);

  sendGeneric64(sctx, 0, 0,
                kDaikin152BitMark, kDaikin152OneSpace,
                kDaikin152BitMark, kDaikin152ZeroSpace,
                kDaikin152BitMark, kDaikin152Gap,
                (uint64_t)0, kDaikin152LeaderBits,
                kDaikin152Freq, false, 0, kDutyDefault);

  sendGeneric8(sctx, kDaikin152HdrMark, kDaikin152HdrSpace, kDaikin152BitMark,
               kDaikin152OneSpace, kDaikin152BitMark, kDaikin152ZeroSpace,
               kDaikin152BitMark, kDaikin152Gap, data, nbytes,
               kDaikin152Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin152(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (5 + nbits + kFooter) + kHeader - 1 + offset) {
    return false;
  }
  if (nbits / 8 < kDaikin152StateLength) {
      return false;
  }
  if (strict && nbits != kDaikin152Bits) {
      return false;
  }

  uint64_t leader = 0;
  uint16_t used = matchGeneric64(
      results->rawbuf + offset, &leader,
      results->rawlen - offset, kDaikin152LeaderBits,
      0, 0,
      kDaikin152BitMark, kDaikin152OneSpace,
      kDaikin152BitMark, kDaikin152ZeroSpace,
      kDaikin152BitMark, kDaikin152Gap,
      false, kUseDefTol, kMarkExcess, false);
  if (used == 0 || leader != 0) {
      return false;
  }
  offset += used;

  used = matchGeneric8(
      results->rawbuf + offset, results->state,
      results->rawlen - offset, nbits,
      kDaikin152HdrMark, kDaikin152HdrSpace,
      kDaikin152BitMark, kDaikin152OneSpace,
      kDaikin152BitMark, kDaikin152ZeroSpace,
      kDaikin152BitMark, kDaikin152Gap,
      true, kUseDefTol, kMarkExcess, false);
  if (used == 0) {
      return false;
  }

  if (strict) {
    if (!_daikin152ValidChecksum(results->state, kDaikin152StateLength)) {
      return false;
    }
  }
  results->decode_type = DAIKIN152;
  results->bits = nbits;
  return true;
}

void sendDaikin64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat) {
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kDaikin64LdrMark, kDaikin64LdrSpace);
  add_ir_single_mark(sctx, kDaikin64LdrMark, kDaikin64LdrSpace);

  sendGeneric64(sctx, kDaikin64HdrMark, kDaikin64HdrSpace,
                kDaikin64BitMark, kDaikin64OneSpace,
                kDaikin64BitMark, kDaikin64ZeroSpace,
                kDaikin64BitMark, kDaikin64Gap,
                data, nbits, kDaikin64Freq, false, 0, 50);

  add_ir_single_mark(sctx, kDaikin64HdrMark, kDefaultMessageGap);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin64(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kDaikin64Overhead - offset) {
      return false;
  }
  if (strict && nbits != kDaikin64Bits) {
      return false;
  }

  for (uint8_t i = 0; i < 2; i++) {
    if (!matchMark(results->rawbuf[offset++], kDaikin64LdrMark,
                   kUseDefTol, kMarkExcess)) {
        return false;
    }
    if (!matchSpace(results->rawbuf[offset++], kDaikin64LdrSpace,
                    kUseDefTol, kMarkExcess)) {
        return false;
    }
  }
  uint16_t used = matchGeneric64(
      results->rawbuf + offset, &results->value,
      results->rawlen - offset, nbits,
      kDaikin64HdrMark, kDaikin64HdrSpace,
      kDaikin64BitMark, kDaikin64OneSpace,
      kDaikin64BitMark, kDaikin64ZeroSpace,
      kDaikin64BitMark, kDaikin64Gap,
      false, kTolerance + kDaikin64ToleranceDelta, kMarkExcess, false);
  if (used == 0) {
      return false;
  }
  offset += used;
  if (!matchMark(results->rawbuf[offset++], kDaikin64HdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }

  if (strict && !_daikin64ValidChecksum(results->value)) {
      return false;
  }
  results->decode_type = DAIKIN64;
  results->bits = nbits;
  results->command = 0;
  results->address = 0;
  return true;
}

void sendDaikin200(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kDaikin200Section1Length) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kDaikin200HdrMark, kDaikin200HdrSpace, kDaikin200BitMark,
               kDaikin200OneSpace, kDaikin200BitMark, kDaikin200ZeroSpace,
               kDaikin200BitMark, kDaikin200Gap, data, kDaikin200Section1Length,
               kDaikin200Freq, false, 0, kDutyDefault);
  sendGeneric8(sctx, kDaikin200HdrMark, kDaikin200HdrSpace, kDaikin200BitMark,
               kDaikin200OneSpace, kDaikin200BitMark, kDaikin200ZeroSpace,
               kDaikin200BitMark, kDaikin200Gap,
               data + kDaikin200Section1Length,
               nbytes - kDaikin200Section1Length,
               kDaikin200Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin200(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDaikin200Bits) {
      return false;
  }

  const uint8_t ksectionSize[kDaikin200Sections] = {kDaikin200Section1Length,
                                                    kDaikin200Section2Length};
  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin200Sections; section++) {
    uint16_t used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikin200HdrMark, kDaikin200HdrSpace,
        kDaikin200BitMark, kDaikin200OneSpace,
        kDaikin200BitMark, kDaikin200ZeroSpace,
        kDaikin200BitMark, kDaikin200Gap,
        section >= kDaikin200Sections - 1,
        kDaikinTolerance, 0, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (pos * 8 != kDaikin200Bits) {
        return false;
    }

    if (!_daikin176ValidChecksum(results->state, pos)) {
        return false;
    }
  }
  results->decode_type = DAIKIN200;
  results->bits = nbits;
  return true;
}

void sendDaikin312(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  if (nbytes < kDaikin312Section1Length) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric64(sctx, 0, 0,
                kDaikin312BitMark, kDaikin312OneSpace,
                kDaikin312BitMark, kDaikin312ZeroSpace,
                kDaikin312BitMark, kDaikin312HdrGap,
                (uint64_t)0, kDaikinHeaderLength,
                kDaikin2Freq, false, 0, kDutyDefault);

  sendGeneric8(sctx, kDaikin312HdrMark, kDaikin312HdrSpace, kDaikin312BitMark,
               kDaikin312OneSpace, kDaikin312BitMark, kDaikin312ZeroSpace,
               kDaikin312BitMark, kDaikin312SectionGap, data,
               kDaikin312Section1Length,
               kDaikin2Freq, false, 0, kDutyDefault);

  sendGeneric8(sctx, kDaikin312HdrMark, kDaikin312HdrSpace, kDaikin312BitMark,
               kDaikin312OneSpace, kDaikin312BitMark, kDaikin312ZeroSpace,
               kDaikin312BitMark, kDaikin312SectionGap,
               data + kDaikin312Section1Length,
               nbytes - kDaikin312Section1Length,
               kDaikin2Freq, false, 0, kDutyDefault);

  for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
  }
}

bool decodeDaikin312(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kDaikinHeaderLength + kHeader + kFooter) +
                            kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDaikin312Bits) {
      return false;
  }

  const uint8_t ksectionSize[kDaikin312Sections] = {kDaikin312Section1Length,
                                                    kDaikin312Section2Length};
  uint64_t leader = 0;
  uint16_t used = matchGeneric64(
      results->rawbuf + offset, &leader,
      results->rawlen - offset, kDaikinHeaderLength,
      0, 0,
      kDaikin312BitMark, kDaikin312OneSpace,
      kDaikin312BitMark, kDaikin312ZeroSpace,
      kDaikin312BitMark, kDaikin312HdrGap,
      false, kDaikinTolerance, 0, false);
  if (!used) {
      return false;
  }
  if (leader) {
      return false;
  }
  offset += used;

  uint16_t pos = 0;
  for (uint8_t section = 0; section < kDaikin312Sections; section++) {
    used = matchGeneric8(
        results->rawbuf + offset, results->state + pos,
        results->rawlen - offset, ksectionSize[section] * 8,
        kDaikin312HdrMark, kDaikin312HdrSpace,
        kDaikin312BitMark, kDaikin312OneSpace,
        kDaikin312BitMark, kDaikin312ZeroSpace,
        kDaikin312BitMark, kDaikin312SectionGap,
        section >= kDaikin312Sections - 1,
        kDaikinTolerance, 0, false);
    if (used == 0) {
        return false;
    }
    offset += used;
    pos += ksectionSize[section];
  }
  if (strict) {
    if (pos * 8 != kDaikin312Bits) {
        return false;
    }
  }
  results->decode_type = DAIKIN312;
  results->bits = nbits;
  return true;
}

#include "irtext.h"

void IRDaikinESP(ir_send_ctx_t *sctx, DaikinESPProtocol *DaikinESP_,
                 const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
  daikinESPstateReset(DaikinESP_);
}

void daikinESPbegin(void) {  }

void daikinESPchecksum(DaikinESPProtocol *DaikinESP_) {
  DaikinESP_->Sum1 = sumBytes8(DaikinESP_->raw,
                              kDaikinSection1Length - 1, 0);
  DaikinESP_->Sum2 = sumBytes8(DaikinESP_->raw + kDaikinSection1Length,
                              kDaikinSection2Length - 1, 0);
  DaikinESP_->Sum3 = sumBytes8(DaikinESP_->raw + kDaikinSection1Length +
                                  kDaikinSection2Length,
                              kDaikinSection3Length - 1, 0);
}

void daikinESPstateReset(DaikinESPProtocol *DaikinESP_) {
  for (uint8_t i = 0; i < kDaikinStateLength; i++) {
      DaikinESP_->raw[i] = 0x0;
  }
  DaikinESP_->raw[0]  = 0x11;
  DaikinESP_->raw[1]  = 0xDA;
  DaikinESP_->raw[2]  = 0x27;
  DaikinESP_->raw[4]  = 0xC5;
  DaikinESP_->raw[8]  = 0x11;
  DaikinESP_->raw[9]  = 0xDA;
  DaikinESP_->raw[10] = 0x27;
  DaikinESP_->raw[12] = 0x42;
  DaikinESP_->raw[16] = 0x11;
  DaikinESP_->raw[17] = 0xDA;
  DaikinESP_->raw[18] = 0x27;
  DaikinESP_->raw[21] = 0x49;
  DaikinESP_->raw[22] = 0x1E;
  DaikinESP_->raw[24] = 0xB0;
  DaikinESP_->raw[27] = 0x06;
  DaikinESP_->raw[28] = 0x60;
  DaikinESP_->raw[31] = 0xC0;
  daikinESPchecksum(DaikinESP_);
}

bool daikinESPvalidChecksum(uint8_t state[], const uint16_t length) {
  return daikinValidChecksum(state, length);
}

void daikinESPgetRaw(DaikinESPProtocol *DaikinESP_, uint8_t *output) {
  daikinESPchecksum(DaikinESP_);

  memcpy(output, DaikinESP_->raw, kDaikinStateLength);
}

void daikinESPsetRaw(DaikinESPProtocol *DaikinESP_,
                     const uint8_t new_code[], const uint16_t length) {
  uint8_t offset = 0;
  if (length == kDaikinStateLengthShort) {
    offset = kDaikinStateLength - kDaikinStateLengthShort;
    daikinESPstateReset(DaikinESP_);
  }
  for (uint8_t i = 0; i < length && i < kDaikinStateLength; i++) {
    DaikinESP_->raw[i + offset] = new_code[i];
  }
}

void daikinESPsend(ir_send_ctx_t *sctx, DaikinESPProtocol *DaikinESP_, const uint16_t repeat) {
  uint8_t tmp[kDaikinStateLength];

  daikinESPgetRaw(DaikinESP_, tmp);

  sendDaikin(sctx, tmp, kDaikinStateLength, repeat);
}

void daikinESPon(DaikinESPProtocol *DaikinESP_)  {
  daikinESPsetPower(DaikinESP_, true);
}
void daikinESPoff(DaikinESPProtocol *DaikinESP_) {
  daikinESPsetPower(DaikinESP_, false);
}

void daikinESPsetPower(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Power = on;
}
bool daikinESPgetPower(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Power;
}

void daikinESPsetTemp(DaikinESPProtocol *DaikinESP_, const uint8_t temp) {
  uint8_t degrees = (temp < kDaikinMinTemp) ? kDaikinMinTemp : temp;
  if (degrees > kDaikinMaxTemp) {
      degrees = kDaikinMaxTemp;
  }
  DaikinESP_->Temp = degrees;
}
uint8_t daikinESPgetTemp(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Temp;
}

void daikinESPsetFan(DaikinESPProtocol *DaikinESP_, const uint8_t fan) {
  uint8_t fanset;
  if (fan == kDaikinFanQuiet || fan == kDaikinFanAuto) {
    fanset = fan;
  }
  else if (fan < kDaikinFanMin || fan > kDaikinFanMax) {
    fanset = kDaikinFanAuto;
  }
  else {
    fanset = 2 + fan;
  }
  DaikinESP_->Fan = fanset;
}
uint8_t daikinESPgetFan(DaikinESPProtocol *DaikinESP_) {
  uint8_t fan = DaikinESP_->Fan;
  if (fan != kDaikinFanQuiet && fan != kDaikinFanAuto) {
      fan -= 2;
  }
  return fan;
}

uint8_t daikinESPgetMode(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Mode;
}
void daikinESPsetMode(DaikinESPProtocol *DaikinESP_, const uint8_t mode) {
  switch (mode) {
    case kDaikinAuto:
    case kDaikinCool:
    case kDaikinHeat:
    case kDaikinFan:
    case kDaikinDry:
      DaikinESP_->Mode = mode;
      break;
    default:
      DaikinESP_->Mode = kDaikinAuto;
  }
}

void daikinESPsetSwingVertical(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->SwingV = on ? kDaikinSwingOn : kDaikinSwingOff;
}
bool daikinESPgetSwingVertical(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->SwingV;
}

void daikinESPsetSwingHorizontal(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->SwingH = on ? kDaikinSwingOn : kDaikinSwingOff;
}
bool daikinESPgetSwingHorizontal(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->SwingH;
}

void daikinESPsetQuiet(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Quiet = on;
  if (on) {
      daikinESPsetPowerful(DaikinESP_, false);
  }
}
bool daikinESPgetQuiet(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Quiet;
}

void daikinESPsetPowerful(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Powerful = on;
  if (on) {
    daikinESPsetQuiet(DaikinESP_, false);
    daikinESPsetEcono(DaikinESP_, false);
  }
}
bool daikinESPgetPowerful(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Powerful;
}

void daikinESPsetSensor(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Sensor = on;
}
bool daikinESPgetSensor(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Sensor;
}

void daikinESPsetEcono(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Econo = on;
  if (on) {
      daikinESPsetPowerful(DaikinESP_, false);
  }
}
bool daikinESPgetEcono(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Econo;
}

void daikinESPsetMold(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Mold = on;
}
bool daikinESPgetMold(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Mold;
}

void daikinESPsetComfort(DaikinESPProtocol *DaikinESP_, const bool on) {
  DaikinESP_->Comfort = on;
}
bool daikinESPgetComfort(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->Comfort;
}

void daikinESPenableOnTimer(DaikinESPProtocol *DaikinESP_,
                            const uint16_t starttime) {
  DaikinESP_->OnTimer = true;
  DaikinESP_->OnTime  = starttime;
}
void daikinESPdisableOnTimer(DaikinESPProtocol *DaikinESP_) {
  DaikinESP_->OnTimer = false;
  DaikinESP_->OnTime  = kDaikinUnusedTime;
}
uint16_t daikinESPgetOnTime(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->OnTime;
}
bool daikinESPgetOnTimerEnabled(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->OnTimer;
}

void daikinESPenableOffTimer(DaikinESPProtocol *DaikinESP_,
                             const uint16_t endtime) {
  DaikinESP_->OffTimer = true;
  DaikinESP_->OffTime  = endtime;
}
void daikinESPdisableOffTimer(DaikinESPProtocol *DaikinESP_) {
  DaikinESP_->OffTimer = false;
  DaikinESP_->OffTime  = kDaikinUnusedTime;
}
uint16_t daikinESPgetOffTime(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->OffTime;
}
bool daikinESPgetOffTimerEnabled(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->OffTimer;
}

void daikinESPsetCurrentTime(DaikinESPProtocol *DaikinESP_,
                             const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins > 24 * 60) {
      mins = 0;
  }
  DaikinESP_->CurrentTime = mins;
}
uint16_t daikinESPgetCurrentTime(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->CurrentTime;
}

void daikinESPsetCurrentDay(DaikinESPProtocol *DaikinESP_,
                            const uint8_t day_of_week) {
  DaikinESP_->CurrentDay = day_of_week;
}
uint8_t daikinESPgetCurrentDay(DaikinESPProtocol *DaikinESP_) {
  return DaikinESP_->CurrentDay;
}

void daikinESPsetWeeklyTimerEnable(DaikinESPProtocol *DaikinESP_,
                                   const bool on) {
  DaikinESP_->WeeklyTimer = !on;
}
bool daikinESPgetWeeklyTimerEnable(DaikinESPProtocol *DaikinESP_) {
  return !DaikinESP_->WeeklyTimer;
}

uint8_t daikinESPconvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kDaikinCool;
    case kHeatOpMode: return kDaikinHeat;
    case kDryOpMode:  return kDaikinDry;
    case kFanOpMode:  return kDaikinFan;
    default:          return kDaikinAuto;
  }
}

uint8_t daikinESPconvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kDaikinFanQuiet;
    case kLowFanSpeed:    return kDaikinFanMin;
    case kMediumFanSpeed: return kDaikinFanMed;
    case kHighFanSpeed:   return kDaikinFanMax - 1;
    case kMaxFanSpeed:    return kDaikinFanMax;
    default:              return kDaikinFanAuto;
  }
}

opmode_t daikinESPtoCommonMode(const uint8_t mode) {
  switch (mode) {
    case kDaikinCool: return kCoolOpMode;
    case kDaikinHeat: return kHeatOpMode;
    case kDaikinDry:  return kDryOpMode;
    case kDaikinFan:  return kFanOpMode;
    default:          return kAutoOpMode;
  }
}

fanspeed_t daikinESPtoCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kDaikinFanMax:     return kMaxFanSpeed;
    case kDaikinFanMax - 1: return kHighFanSpeed;
    case kDaikinFanMed:
    case kDaikinFanMin + 1: return kMediumFanSpeed;
    case kDaikinFanMin:     return kLowFanSpeed;
    case kDaikinFanQuiet:   return kMinFanSpeed;
    default:                return kAutoFanSpeed;
  }
}

state_t daikinESPtoCommon(DaikinESPProtocol *DaikinESP_) {
  state_t result = state_t_init;
  result.protocol = DAIKIN;
  result.model    = -1;
  result.power    = DaikinESP_->Power;
  result.mode     = daikinESPtoCommonMode(DaikinESP_->Mode);
  result.celsius  = true;
  result.degrees  = DaikinESP_->Temp;
  result.fanspeed = daikinESPtoCommonFanSpeed(daikinESPgetFan(DaikinESP_));
  result.swingv   = DaikinESP_->SwingV ? kAutoSwingV : kOffSwingV;
  result.swingh   = DaikinESP_->SwingH ? kAutoSwingH : kOffSwingH;
  result.quiet    = DaikinESP_->Quiet;
  result.turbo    = DaikinESP_->Powerful;
  result.clean    = DaikinESP_->Mold;
  result.econo    = DaikinESP_->Econo;
  result.filter   = false;
  result.light    = false;
  result.beep     = false;
  result.sleep    = -1;
  result.clock    = -1;
  return result;
}

void daikinESPtoString(DaikinESPProtocol *DaikinESP_, char *buf, size_t cap) {
  addBoolToString(buf, cap, DaikinESP_->Power, kPowerStr, false);
  addModeToString(buf, cap, DaikinESP_->Mode, kDaikinAuto, kDaikinCool,
                  kDaikinHeat, kDaikinDry, kDaikinFan);
  addTempToString(buf, cap, DaikinESP_->Temp, true, true);
  addFanToString(buf, cap, daikinESPgetFan(DaikinESP_), kDaikinFanMax,
                 kDaikinFanMin, kDaikinFanAuto, kDaikinFanQuiet, kDaikinFanMed,
                 kDaikinFanMax);
  addBoolToString(buf, cap, DaikinESP_->Powerful, kPowerfulStr, true);
  addBoolToString(buf, cap, DaikinESP_->Quiet,    kQuietStr,    true);
  addBoolToString(buf, cap, daikinESPgetSensor(DaikinESP_), kSensorStr,  true);
  addBoolToString(buf, cap, DaikinESP_->Mold,     kMouldStr,    true);
  addBoolToString(buf, cap, DaikinESP_->Comfort,  kComfortStr,  true);
  addBoolToString(buf, cap, DaikinESP_->SwingH,   kSwingHStr,   true);
  addBoolToString(buf, cap, DaikinESP_->SwingV,   kSwingVStr,   true);

  addLabeledString(buf, cap, "", kClockStr, true);
  minsToString(buf, cap, DaikinESP_->CurrentTime);
  addDayToString(buf, cap, DaikinESP_->CurrentDay, -1, true);

  if (DaikinESP_->OnTimer) {
    addLabeledString(buf, cap, "", kOnTimerStr, true);
    minsToString(buf, cap, DaikinESP_->OnTime);
  } else {
    addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
  }

  if (DaikinESP_->OffTimer) {
    addLabeledString(buf, cap, "", kOffTimerStr, true);
    minsToString(buf, cap, DaikinESP_->OffTime);
  } else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
  addBoolToString(buf, cap, daikinESPgetWeeklyTimerEnable(DaikinESP_),
                  kWeeklyTimerStr, true);
}

#include <string.h>

void IRDaikin2(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
               const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin2Begin(void) {  }

void daikin2Checksum(Daikin2Protocol *daikin2_) {
  daikin2_->Sum1 = sumBytes8(daikin2_->raw, kDaikin2Section1Length - 1, 0);
  daikin2_->Sum2 = sumBytes8(daikin2_->raw + kDaikin2Section1Length,
                            kDaikin2Section2Length - 1, 0);
}

bool daikin2ValidChecksum(uint8_t state[], const uint16_t length) {
  return _daikin2ValidChecksum(state, length);
}

void daikin2ClearOnTimerFlag(Daikin2Protocol *daikin2_)    { daikin2_->OnTimer = false; }
void daikin2ClearSleepTimerFlag(Daikin2Protocol *daikin2_) { daikin2_->SleepTimer = false; }

void daikin2DisableOnTimer(Daikin2Protocol *daikin2_) {
  daikin2_->OnTime = kDaikinUnusedTime;
  daikin2ClearOnTimerFlag(daikin2_);
  daikin2ClearSleepTimerFlag(daikin2_);
}

void daikin2DisableOffTimer(Daikin2Protocol *daikin2_) {
  daikin2_->OffTime = kDaikinUnusedTime;
  daikin2_->OffTimer = false;
}

void daikin2DisableSleepTimer(Daikin2Protocol *daikin2_) { daikin2DisableOnTimer(daikin2_); }

void daikin2StateReset(Daikin2Protocol *daikin2_) {
  for (uint8_t i = 0; i < kDaikin2StateLength; i++) {
      daikin2_->raw[i] = 0x0;
  }
  daikin2_->raw[0]  = 0x11;
  daikin2_->raw[1]  = 0xDA;
  daikin2_->raw[2]  = 0x27;
  daikin2_->raw[4]  = 0x01;
  daikin2_->raw[6]  = 0xC0;
  daikin2_->raw[7]  = 0x70;
  daikin2_->raw[8]  = 0x08;
  daikin2_->raw[9]  = 0x0C;
  daikin2_->raw[10] = 0x80;
  daikin2_->raw[11] = 0x04;
  daikin2_->raw[12] = 0xB0;
  daikin2_->raw[13] = 0x16;
  daikin2_->raw[14] = 0x24;
  daikin2_->raw[17] = 0xBE;
  daikin2_->raw[18] = 0xD0;
  daikin2_->raw[20] = 0x11;
  daikin2_->raw[21] = 0xDA;
  daikin2_->raw[22] = 0x27;
  daikin2_->raw[25] = 0x08;
  daikin2_->raw[28] = 0xA0;
  daikin2_->raw[35] = 0xC1;
  daikin2_->raw[36] = 0x80;
  daikin2_->raw[37] = 0x60;
  daikin2DisableOnTimer(daikin2_);
  daikin2DisableOffTimer(daikin2_);
  daikin2DisableSleepTimer(daikin2_);
  daikin2Checksum(daikin2_);
}

void daikin2GetRaw(Daikin2Protocol *daikin2_, uint8_t *output) {
  daikin2Checksum(daikin2_);
  memcpy(output, daikin2_->raw, kDaikin2StateLength);
}

void daikin2SetRaw(Daikin2Protocol *daikin2_, const uint8_t new_code[]) {
  memcpy(daikin2_->raw, new_code, kDaikin2StateLength);
}

void daikin2Send(ir_send_ctx_t *sctx, Daikin2Protocol *daikin2_, const uint16_t repeat) {
  uint8_t tmp[kDaikin2StateLength];

  daikin2GetRaw(daikin2_, tmp);

  sendDaikin2(sctx, tmp, kDaikin2StateLength, repeat);
}

void daikin2On(Daikin2Protocol *daikin2_)  { daikin2SetPower(daikin2_, true); }
void daikin2Off(Daikin2Protocol *daikin2_) { daikin2SetPower(daikin2_, false); }

void daikin2SetPower(Daikin2Protocol *daikin2_, const bool on) {
  daikin2_->Power  = on;
  daikin2_->Power2 = !on;
}
bool daikin2GetPower(Daikin2Protocol *daikin2_) {
  return daikin2_->Power && !daikin2_->Power2;
}

uint8_t daikin2GetMode(Daikin2Protocol *daikin2_) { return daikin2_->Mode; }
void daikin2SetMode(Daikin2Protocol *daikin2_, const uint8_t desired_mode) {
  uint8_t mode = desired_mode;
  switch (mode) {
    case kDaikinCool:
    case kDaikinHeat:
    case kDaikinFan:
    case kDaikinDry: break;
    default: mode = kDaikinAuto;
  }
  daikin2_->Mode = mode;
  if (mode == kDaikinCool) {
      daikin2SetTemp(daikin2_, daikin2GetTemp(daikin2_));
  }
  daikin2SetHumidity(daikin2_, daikin2GetHumidity(daikin2_));
}

void daikin2SetTemp(Daikin2Protocol *daikin2_, const uint8_t desired) {
  const uint8_t min_temp = (daikin2_->Mode == kDaikinCool) ? kDaikin2MinCoolTemp
                                                          : kDaikinMinTemp;
  uint8_t temp = (desired < min_temp) ? min_temp : desired;
  if (temp > kDaikinMaxTemp) {
      temp = kDaikinMaxTemp;
  }
  daikin2_->Temp = temp;
  if (daikin2_->HumidOn) {
      daikin2_->Temp = kDaikinMaxTemp;
  }
}
uint8_t daikin2GetTemp(Daikin2Protocol *daikin2_) { return daikin2_->Temp; }

void daikin2SetFan(Daikin2Protocol *daikin2_, const uint8_t fan) {
  uint8_t fanset;
  if (fan == kDaikinFanQuiet || fan == kDaikinFanAuto) {
    fanset = fan;
  }
  else if (fan < kDaikinFanMin || fan > kDaikinFanMax) {
    fanset = kDaikinFanAuto;
  }
  else {
    fanset = 2 + fan;
  }
  daikin2_->Fan = fanset;
}
uint8_t daikin2GetFan(Daikin2Protocol *daikin2_) {
  const uint8_t fan = daikin2_->Fan;
  if (fan == kDaikinFanAuto || fan == kDaikinFanQuiet) {
      return fan;
  }
  return fan - 2;
}

void daikin2SetSwingVertical(Daikin2Protocol *daikin2_, const uint8_t position) {
  switch (position) {
    case kDaikin2SwingVHighest:
    case kDaikin2SwingVHigh:
    case kDaikin2SwingVUpperMiddle:
    case kDaikin2SwingVLowerMiddle:
    case kDaikin2SwingVLow:
    case kDaikin2SwingVLowest:
    case kDaikin2SwingVOff:
    case kDaikin2SwingVBreeze:
    case kDaikin2SwingVCirculate:
    case kDaikin2SwingVAuto:
      daikin2_->SwingV = position;
  }
}
uint8_t daikin2GetSwingVertical(Daikin2Protocol *daikin2_) { return daikin2_->SwingV; }

uint8_t daikin2ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV:
    case kHighSwingV:
    case kMiddleSwingV:
    case kLowSwingV:
    case kLowestSwingV:
      return (uint8_t)position + kDaikin2SwingVHighest - 1;
    case kOffSwingV: return kDaikin2SwingVOff;
    default:         return kDaikin2SwingVAuto;
  }
}

swingv_t daikin2ToCommonSwingV(const uint8_t setting) {
  switch (setting) {
    case kDaikin2SwingVHighest:     return kHighestSwingV;
    case kDaikin2SwingVHigh:        return kHighSwingV;
    case kDaikin2SwingVUpperMiddle:
    case kDaikin2SwingVLowerMiddle: return kMiddleSwingV;
    case kDaikin2SwingVLow:         return kLowSwingV;
    case kDaikin2SwingVLowest:      return kLowestSwingV;
    case kDaikin2SwingVOff:         return kOffSwingV;
    default:                        return kAutoSwingV;
  }
}

void daikin2SetSwingHorizontal(Daikin2Protocol *daikin2_, const uint8_t position) {
  daikin2_->SwingH = position;
}
uint8_t daikin2GetSwingHorizontal(Daikin2Protocol *daikin2_) { return daikin2_->SwingH; }

uint8_t daikin2ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kAutoSwingH:     return kDaikin2SwingHSwing;
    case kLeftMaxSwingH:  return kDaikin2SwingHLeftMax;
    case kLeftSwingH:     return kDaikin2SwingHLeft;
    case kMiddleSwingH:   return kDaikin2SwingHMiddle;
    case kRightSwingH:    return kDaikin2SwingHRight;
    case kRightMaxSwingH: return kDaikin2SwingHRightMax;
    case kWideSwingH:     return kDaikin2SwingHWide;
    default:              return kDaikin2SwingHAuto;
  }
}

swingh_t daikin2ToCommonSwingH(const uint8_t setting) {
  switch (setting) {
    case kDaikin2SwingHSwing:    return kAutoSwingH;
    case kDaikin2SwingHLeftMax:  return kLeftMaxSwingH;
    case kDaikin2SwingHLeft:     return kLeftSwingH;
    case kDaikin2SwingHMiddle:   return kMiddleSwingH;
    case kDaikin2SwingHRight:    return kRightSwingH;
    case kDaikin2SwingHRightMax: return kRightMaxSwingH;
    case kDaikin2SwingHWide:     return kWideSwingH;
    default:                     return kOffSwingH;
  }
}

void daikin2SetCurrentTime(Daikin2Protocol *daikin2_, const uint16_t numMins) {
  uint16_t mins = numMins;
  if (mins > 24 * 60) {
      mins = 0;
  }
  daikin2_->CurrentTime = mins;
}
uint16_t daikin2GetCurrentTime(Daikin2Protocol *daikin2_) { return daikin2_->CurrentTime; }

void daikin2EnableOnTimer(Daikin2Protocol *daikin2_, const uint16_t starttime) {
  daikin2ClearSleepTimerFlag(daikin2_);
  daikin2_->OnTimer = true;
  daikin2_->OnTime  = starttime;
}
uint16_t daikin2GetOnTime(Daikin2Protocol *daikin2_)         { return daikin2_->OnTime; }
bool     daikin2GetOnTimerEnabled(Daikin2Protocol *daikin2_) { return daikin2_->OnTimer; }

void daikin2EnableOffTimer(Daikin2Protocol *daikin2_, const uint16_t endtime) {
  daikin2_->OffTimer = true;
  daikin2_->OffTime  = endtime;
}
uint16_t daikin2GetOffTime(Daikin2Protocol *daikin2_)         { return daikin2_->OffTime; }
bool     daikin2GetOffTimerEnabled(Daikin2Protocol *daikin2_) { return daikin2_->OffTimer; }

uint8_t daikin2GetBeep(Daikin2Protocol *daikin2_)            { return daikin2_->Beep; }
void    daikin2SetBeep(Daikin2Protocol *daikin2_, const uint8_t beep) { daikin2_->Beep = beep; }
uint8_t daikin2GetLight(Daikin2Protocol *daikin2_)           { return daikin2_->Light; }
void    daikin2SetLight(Daikin2Protocol *daikin2_, const uint8_t light) { daikin2_->Light = light; }

void daikin2SetMold(Daikin2Protocol *daikin2_, const bool on)  { daikin2_->Mold = on; }
bool daikin2GetMold(Daikin2Protocol *daikin2_)           { return daikin2_->Mold; }
void daikin2SetClean(Daikin2Protocol *daikin2_, const bool on) { daikin2_->Clean = on; }
bool daikin2GetClean(Daikin2Protocol *daikin2_)          { return daikin2_->Clean; }

void daikin2SetFreshAir(Daikin2Protocol *daikin2_, const bool on)     { daikin2_->FreshAir = on; }
bool daikin2GetFreshAir(Daikin2Protocol *daikin2_)              { return daikin2_->FreshAir; }
void daikin2SetFreshAirHigh(Daikin2Protocol *daikin2_, const bool on) { daikin2_->FreshAirHigh = on; }
bool daikin2GetFreshAirHigh(Daikin2Protocol *daikin2_)          { return daikin2_->FreshAirHigh; }

void daikin2SetEyeAuto(Daikin2Protocol *daikin2_, const bool on) { daikin2_->EyeAuto = on; }
bool daikin2GetEyeAuto(Daikin2Protocol *daikin2_)          { return daikin2_->EyeAuto; }
void daikin2SetEye(Daikin2Protocol *daikin2_, const bool on)     { daikin2_->Eye = on; }
bool daikin2GetEye(Daikin2Protocol *daikin2_)              { return daikin2_->Eye; }
void daikin2SetEcono(Daikin2Protocol *daikin2_, const bool on)   { daikin2_->Econo = on; }
bool daikin2GetEcono(Daikin2Protocol *daikin2_)            { return daikin2_->Econo; }

void daikin2EnableSleepTimer(Daikin2Protocol *daikin2_, const uint16_t sleeptime) {
  daikin2EnableOnTimer(daikin2_, sleeptime);
  daikin2ClearOnTimerFlag(daikin2_);
  daikin2_->SleepTimer = true;
}
uint16_t daikin2GetSleepTime(Daikin2Protocol *daikin2_)         { return daikin2GetOnTime(daikin2_); }
bool     daikin2GetSleepTimerEnabled(Daikin2Protocol *daikin2_) { return daikin2_->SleepTimer; }

void daikin2SetQuiet(Daikin2Protocol *daikin2_, const bool on) {
  daikin2_->Quiet = on;
  if (on) {
      daikin2SetPowerful(daikin2_, false);
  }
}
bool daikin2GetQuiet(Daikin2Protocol *daikin2_) { return daikin2_->Quiet; }

void daikin2SetPowerful(Daikin2Protocol *daikin2_, const bool on) {
  daikin2_->Powerful = on;
  if (on) {
      daikin2SetQuiet(daikin2_, false);
  }
}
bool daikin2GetPowerful(Daikin2Protocol *daikin2_) { return daikin2_->Powerful; }

void daikin2SetPurify(Daikin2Protocol *daikin2_, const bool on) { daikin2_->Purify = on; }
bool daikin2GetPurify(Daikin2Protocol *daikin2_)          { return daikin2_->Purify; }

uint8_t daikin2GetHumidity(Daikin2Protocol *daikin2_) { return daikin2_->Humidity; }
void daikin2SetHumidity(Daikin2Protocol *daikin2_, const uint8_t percent) {
  daikin2_->Humidity = kDaikin2HumidityOff;
  switch (daikin2GetMode(daikin2_)) {
    case kDaikinHeat:
      switch (percent) {
        case kDaikin2HumidityOff:
        case kDaikin2HumidityHeatLow:
        case kDaikin2HumidityHeatMedium:
        case kDaikin2HumidityHeatHigh:
        case kDaikin2HumidityAuto:
          daikin2_->Humidity = percent;
      }
      break;
    case kDaikinDry:
      switch (percent) {
        case kDaikin2HumidityOff:
        case kDaikin2HumidityDryLow:
        case kDaikin2HumidityDryMedium:
        case kDaikin2HumidityDryHigh:
        case kDaikin2HumidityAuto:
          daikin2_->Humidity = percent;
      }
      break;
  }
  daikin2_->HumidOn = (daikin2_->Humidity != kDaikin2HumidityOff);
  daikin2SetTemp(daikin2_, daikin2GetTemp(daikin2_));
}

uint8_t daikin2ConvertMode(const opmode_t mode) {
  return daikinESPconvertMode(mode);
}
uint8_t daikin2ConvertFan(const fanspeed_t speed) {
  return daikinESPconvertFan(speed);
}

state_t daikin2ToCommon(Daikin2Protocol *daikin2_) {
  state_t result = state_t_init;
  result.protocol = DAIKIN2;
  result.model    = -1;
  result.power    = daikin2GetPower(daikin2_);
  result.mode     = daikinESPtoCommonMode(daikin2_->Mode);
  result.celsius  = true;
  result.degrees  = daikin2_->Temp;
  result.fanspeed = daikinESPtoCommonFanSpeed(daikin2GetFan(daikin2_));
  result.swingv   = daikin2ToCommonSwingV(daikin2_->SwingV);
  result.swingh   = daikin2ToCommonSwingH(daikin2_->SwingH);
  result.quiet    = daikin2_->Quiet;
  result.light    = (daikin2_->Light != 3);
  result.turbo    = daikin2_->Powerful;
  result.clean    = daikin2_->Mold;
  result.econo    = daikin2_->Econo;
  result.filter   = daikin2_->Purify;
  result.beep     = (daikin2_->Beep != 3);
  result.sleep    = daikin2_->SleepTimer ? (int16_t)daikin2GetSleepTime(daikin2_) : -1;
  result.clock    = -1;
  return result;
}

void daikin2ToString(Daikin2Protocol *daikin2_, char *buf, size_t cap) {
  addBoolToString(buf, cap, daikin2GetPower(daikin2_), kPowerStr, false);
  addModeToString(buf, cap, daikin2_->Mode, kDaikinAuto, kDaikinCool,
                  kDaikinHeat, kDaikinDry, kDaikinFan);
  addTempToString(buf, cap, daikin2_->Temp, true, true);
  addFanToString(buf, cap, daikin2GetFan(daikin2_), kDaikinFanMax, kDaikinFanMin,
                 kDaikinFanAuto, kDaikinFanQuiet, kDaikinFanMed,
                 kDaikinFanMax);
  addIntToString(buf, cap, daikin2_->SwingV, kSwingVStr, true);
  addIntToString(buf, cap, daikin2_->SwingH, kSwingHStr, true);
  addLabeledString(buf, cap, "", kClockStr, true);
  minsToString(buf, cap, daikin2_->CurrentTime);
  if (daikin2_->OnTimer) {
    addLabeledString(buf, cap, "", kOnTimerStr, true);
    minsToString(buf, cap, daikin2_->OnTime);
  } else {
    addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
  }
  if (daikin2_->OffTimer) {
    addLabeledString(buf, cap, "", kOffTimerStr, true);
    minsToString(buf, cap, daikin2_->OffTime);
  } else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
  if (daikin2_->SleepTimer) {
    addLabeledString(buf, cap, "", kSleepTimerStr, true);
    minsToString(buf, cap, daikin2GetSleepTime(daikin2_));
  } else {
    addLabeledString(buf, cap, kOffStr, kSleepTimerStr, true);
  }
  addIntToString(buf, cap, daikin2_->Beep, kBeepStr, true);
  addIntToString(buf, cap, daikin2_->Light, kLightStr, true);
  addBoolToString(buf, cap, daikin2_->Mold,    kMouldStr,    true);
  addBoolToString(buf, cap, daikin2_->Clean,   kCleanStr,    true);
  addBoolToString(buf, cap, daikin2_->FreshAir, kFreshStr,   true);
  addBoolToString(buf, cap, daikin2_->Eye,     kEyeStr,      true);
  addBoolToString(buf, cap, daikin2_->EyeAuto, kEyeAutoStr,  true);
  addBoolToString(buf, cap, daikin2_->Quiet,   kQuietStr,    true);
  addBoolToString(buf, cap, daikin2_->Powerful, kPowerfulStr, true);
  addBoolToString(buf, cap, daikin2_->Purify,  kPurifyStr,   true);
  addBoolToString(buf, cap, daikin2_->Econo,   kEconoStr,    true);
  addIntToString(buf, cap, daikin2_->Humidity, kHumidStr,    true);
}

void IRDaikin216(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin216Begin(void) {  }

void daikin216Checksum(Daikin216Protocol *Daikin216_) {
  Daikin216_->Sum1 = sumBytes8(Daikin216_->raw, kDaikin216Section1Length - 1, 0);
  Daikin216_->Sum2 = sumBytes8(Daikin216_->raw + kDaikin216Section1Length,
                              kDaikin216Section2Length - 1, 0);
}

void daikin216StateReset(Daikin216Protocol *Daikin216_) {
  for (uint8_t i = 0; i < kDaikin216StateLength; i++) {
      Daikin216_->raw[i] = 0x00;
  }
  Daikin216_->raw[0]  = 0x11;
  Daikin216_->raw[1]  = 0xDA;
  Daikin216_->raw[2]  = 0x27;
  Daikin216_->raw[3]  = 0xF0;
  Daikin216_->raw[8]  = 0x11;
  Daikin216_->raw[9]  = 0xDA;
  Daikin216_->raw[10] = 0x27;
  Daikin216_->raw[23] = 0xC0;
  daikin216Checksum(Daikin216_);
}

bool daikin216ValidChecksum(uint8_t state[], const uint16_t length) {
  return _daikin216ValidChecksum(state, length);
}

void daikin216GetRaw(Daikin216Protocol *Daikin216_, uint8_t *output) {
  daikin216Checksum(Daikin216_);
  memcpy(output, Daikin216_->raw, kDaikin216StateLength);
}

void daikin216SetRaw(Daikin216Protocol *Daikin216_, const uint8_t new_code[]) {
  memcpy(Daikin216_->raw, new_code, kDaikin216StateLength);
}

void daikin216Send(ir_send_ctx_t *sctx, Daikin216Protocol *Daikin216_, const uint16_t repeat) {
  uint8_t tmp[kDaikin216StateLength];

  daikin216GetRaw(Daikin216_, tmp);

  sendDaikin216(sctx, tmp, kDaikin216StateLength, repeat);
}

void daikin216On(Daikin216Protocol *Daikin216_)  { daikin216SetPower(Daikin216_, true); }
void daikin216Off(Daikin216Protocol *Daikin216_) { daikin216SetPower(Daikin216_, false); }

void daikin216SetPower(Daikin216Protocol *Daikin216_, const bool on) { Daikin216_->Power = on; }
bool daikin216GetPower(Daikin216Protocol *Daikin216_)          { return Daikin216_->Power; }

uint8_t daikin216GetMode(Daikin216Protocol *Daikin216_) { return Daikin216_->Mode; }
void daikin216SetMode(Daikin216Protocol *Daikin216_, const uint8_t mode) {
  switch (mode) {
    case kDaikinAuto:
    case kDaikinCool:
    case kDaikinHeat:
    case kDaikinFan:
    case kDaikinDry:
      Daikin216_->Mode = mode;
      break;
    default:
      Daikin216_->Mode = kDaikinAuto;
  }
}
uint8_t daikin216ConvertMode(const opmode_t mode) {
  return daikinESPconvertMode(mode);
}

void daikin216SetTemp(Daikin216Protocol *Daikin216_, const uint8_t temp) {
  uint8_t degrees = (temp < kDaikinMinTemp) ? kDaikinMinTemp : temp;
  if (degrees > kDaikinMaxTemp) {
      degrees = kDaikinMaxTemp;
  }
  Daikin216_->Temp = degrees;
}
uint8_t daikin216GetTemp(Daikin216Protocol *Daikin216_) { return Daikin216_->Temp; }

void daikin216SetFan(Daikin216Protocol *Daikin216_, const uint8_t fan) {
  uint8_t fanset;
  if (fan == kDaikinFanQuiet || fan == kDaikinFanAuto) {
    fanset = fan;
  }
  else if (fan < kDaikinFanMin || fan > kDaikinFanMax) {
    fanset = kDaikinFanAuto;
  }
  else {
    fanset = 2 + fan;
  }
  Daikin216_->Fan = fanset;
}
uint8_t daikin216GetFan(Daikin216Protocol *Daikin216_) {
  uint8_t fan = Daikin216_->Fan;
  if (fan != kDaikinFanQuiet && fan != kDaikinFanAuto) {
      fan -= 2;
  }
  return fan;
}
uint8_t daikin216ConvertFan(const fanspeed_t speed) {
  return daikinESPconvertFan(speed);
}

void daikin216SetSwingVertical(Daikin216Protocol *Daikin216_, const bool on) {
  Daikin216_->SwingV = on ? kDaikin216SwingOn : kDaikin216SwingOff;
}
bool daikin216GetSwingVertical(Daikin216Protocol *Daikin216_) { return Daikin216_->SwingV; }

void daikin216SetSwingHorizontal(Daikin216Protocol *Daikin216_, const bool on) {
  Daikin216_->SwingH = on ? kDaikin216SwingOn : kDaikin216SwingOff;
}
bool daikin216GetSwingHorizontal(Daikin216Protocol *Daikin216_) { return Daikin216_->SwingH; }

void daikin216SetPowerful(Daikin216Protocol *Daikin216_, const bool on) {
  Daikin216_->Powerful = on;
  if (on) {
      daikin216SetQuiet(Daikin216_, false);
  }
}
bool daikin216GetPowerful(Daikin216Protocol *Daikin216_) { return Daikin216_->Powerful; }

void daikin216SetQuiet(Daikin216Protocol *Daikin216_, const bool on) {
  if (on) {
    daikin216SetFan(Daikin216_, kDaikinFanQuiet);
    daikin216SetPowerful(Daikin216_, false);
  } else if (daikin216GetFan(Daikin216_) == kDaikinFanQuiet) {
    daikin216SetFan(Daikin216_, kDaikinFanAuto);
  }
}
bool daikin216GetQuiet(Daikin216Protocol *Daikin216_) {
  return daikin216GetFan(Daikin216_) == kDaikinFanQuiet;
}

state_t daikin216ToCommon(Daikin216Protocol *Daikin216_) {
  state_t result = state_t_init;
  result.protocol = DAIKIN216;
  result.model    = -1;
  result.power    = Daikin216_->Power;
  result.mode     = daikinESPtoCommonMode(Daikin216_->Mode);
  result.celsius  = true;
  result.degrees  = Daikin216_->Temp;
  result.fanspeed = daikinESPtoCommonFanSpeed(daikin216GetFan(Daikin216_));
  result.swingv   = Daikin216_->SwingV ? kAutoSwingV : kOffSwingV;
  result.swingh   = Daikin216_->SwingH ? kAutoSwingH : kOffSwingH;
  result.quiet    = daikin216GetQuiet(Daikin216_);
  result.turbo    = Daikin216_->Powerful;
  result.light    = false;
  result.clean    = false;
  result.econo    = false;
  result.filter   = false;
  result.beep     = false;
  result.sleep    = -1;
  result.clock    = -1;
  return result;
}

void daikin216ToString(Daikin216Protocol *Daikin216_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Daikin216_->Power, kPowerStr, false);
  addModeToString(buf, cap, Daikin216_->Mode, kDaikinAuto, kDaikinCool,
                  kDaikinHeat, kDaikinDry, kDaikinFan);
  addTempToString(buf, cap, Daikin216_->Temp, true, true);
  addFanToString(buf, cap, daikin216GetFan(Daikin216_), kDaikinFanMax, kDaikinFanMin,
                 kDaikinFanAuto, kDaikinFanQuiet, kDaikinFanMed,
                 kDaikinFanMax);
  addBoolToString(buf, cap, Daikin216_->SwingH,    kSwingHStr,   true);
  addBoolToString(buf, cap, Daikin216_->SwingV,    kSwingVStr,   true);
  addBoolToString(buf, cap, daikin216GetQuiet(Daikin216_),  kQuietStr,    true);
  addBoolToString(buf, cap, Daikin216_->Powerful,  kPowerfulStr, true);
}

void IRDaikin160(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin16Begin(void) {  }

void daikin160Checksum(Daikin160Protocol *Daikin160_) {
  Daikin160_->Sum1 = sumBytes8(Daikin160_->raw, kDaikin160Section1Length - 1, 0);
  Daikin160_->Sum2 = sumBytes8(Daikin160_->raw + kDaikin160Section1Length,
                              kDaikin160Section2Length - 1, 0);
}

void daikin160StateReset(Daikin160Protocol *Daikin160_) {
  for (uint8_t i = 0; i < kDaikin160StateLength; i++) {
      Daikin160_->raw[i] = 0x00;
  }
  Daikin160_->raw[0]  = 0x11;
  Daikin160_->raw[1]  = 0xDA;
  Daikin160_->raw[2]  = 0x27;
  Daikin160_->raw[3]  = 0xF0;
  Daikin160_->raw[4]  = 0x0D;
  Daikin160_->raw[7]  = 0x11;
  Daikin160_->raw[8]  = 0xDA;
  Daikin160_->raw[9]  = 0x27;
  Daikin160_->raw[11] = 0xD3;
  Daikin160_->raw[12] = 0x30;
  Daikin160_->raw[13] = 0x11;
  Daikin160_->raw[16] = 0x1E;
  Daikin160_->raw[17] = 0x0A;
  Daikin160_->raw[18] = 0x08;
  daikin160Checksum(Daikin160_);
}

bool daikin160ValidChecksum(uint8_t state[], const uint16_t length) {
  return _daikin160ValidChecksum(state, length);
}

void daikin160GetRaw(Daikin160Protocol *Daikin160_, uint8_t *output) {
  daikin160Checksum(Daikin160_);
  memcpy(output, Daikin160_->raw, kDaikin160StateLength);
}

void daikin160SetRaw(Daikin160Protocol *Daikin160_, const uint8_t new_code[]) {
  memcpy(Daikin160_->raw, new_code, kDaikin160StateLength);
}

void daikin160Send(ir_send_ctx_t *sctx, Daikin160Protocol *Daikin160_, const uint16_t repeat) {
  uint8_t tmp[kDaikin160StateLength];

  daikin160GetRaw(Daikin160_, tmp);

  sendDaikin160(sctx, tmp, kDaikin160StateLength, repeat);
}

void daikin160On(Daikin160Protocol *Daikin160_)  { daikin160SetPower(Daikin160_, true); }
void daikin160Off(Daikin160Protocol *Daikin160_) { daikin160SetPower(Daikin160_, false); }

void daikin160SetPower(Daikin160Protocol *Daikin160_, const bool on) { Daikin160_->Power = on; }
bool daikin160GetPower(Daikin160Protocol *Daikin160_)          { return Daikin160_->Power; }

uint8_t daikin160GetMode(Daikin160Protocol *Daikin160_) { return Daikin160_->Mode; }
void daikin160SetMode(Daikin160Protocol *Daikin160_, const uint8_t mode) {
  switch (mode) {
    case kDaikinAuto:
    case kDaikinCool:
    case kDaikinHeat:
    case kDaikinFan:
    case kDaikinDry:
      Daikin160_->Mode = mode;
      break;
    default:
      Daikin160_->Mode = kDaikinAuto;
  }
}
uint8_t daikin160ConvertMode(const opmode_t mode) {
  return daikinESPconvertMode(mode);
}

void daikin160SetTemp(Daikin160Protocol *Daikin160_, const uint8_t temp) {
  uint8_t degrees = (temp < kDaikinMinTemp) ? kDaikinMinTemp : temp;
  if (degrees > kDaikinMaxTemp) {
      degrees = kDaikinMaxTemp;
  }
  Daikin160_->Temp = degrees - 10;
}
uint8_t daikin160GetTemp(Daikin160Protocol *Daikin160_) { return Daikin160_->Temp + 10; }

void daikin160SetFan(Daikin160Protocol *Daikin160_, const uint8_t fan) {
  uint8_t fanset;
  if (fan == kDaikinFanQuiet || fan == kDaikinFanAuto) {
    fanset = fan;
  }
  else if (fan < kDaikinFanMin || fan > kDaikinFanMax) {
    fanset = kDaikinFanAuto;
  }
  else {
    fanset = 2 + fan;
  }
  Daikin160_->Fan = fanset;
}
uint8_t daikin160GetFan(Daikin160Protocol *Daikin160_) {
  uint8_t fan = Daikin160_->Fan;
  if (fan != kDaikinFanQuiet && fan != kDaikinFanAuto) {
      fan -= 2;
  }
  return fan;
}
uint8_t daikin160ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kDaikinFanMin;
    case kLowFanSpeed:    return kDaikinFanMin + 1;
    case kMediumFanSpeed: return kDaikinFanMin + 2;
    case kHighFanSpeed:   return kDaikinFanMax - 1;
    case kMaxFanSpeed:    return kDaikinFanMax;
    default:              return kDaikinFanAuto;
  }
}

void daikin160SetSwingVertical(Daikin160Protocol *Daikin160_, const uint8_t position) {
  switch (position) {
    case kDaikin160SwingVLowest:
    case kDaikin160SwingVLow:
    case kDaikin160SwingVMiddle:
    case kDaikin160SwingVHigh:
    case kDaikin160SwingVHighest:
    case kDaikin160SwingVAuto:
      Daikin160_->SwingV = position;
      break;
    default:
      Daikin160_->SwingV = kDaikin160SwingVAuto;
  }
}
uint8_t daikin160GetSwingVertical(Daikin160Protocol *Daikin160_) { return Daikin160_->SwingV; }

uint8_t daikin160ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kDaikin160SwingVHighest;
    case kHighSwingV:    return kDaikin160SwingVHigh;
    case kMiddleSwingV:  return kDaikin160SwingVMiddle;
    case kLowSwingV:     return kDaikin160SwingVLow;
    case kLowestSwingV:  return kDaikin160SwingVLowest;
    default:             return kDaikin160SwingVAuto;
  }
}

swingv_t daikin160ToCommonSwingV(const uint8_t setting) {
  switch (setting) {
    case kDaikin160SwingVHighest: return kHighestSwingV;
    case kDaikin160SwingVHigh:    return kHighSwingV;
    case kDaikin160SwingVMiddle:  return kMiddleSwingV;
    case kDaikin160SwingVLow:     return kLowSwingV;
    case kDaikin160SwingVLowest:  return kLowestSwingV;
    default:                      return kAutoSwingV;
  }
}

state_t daikin160ToCommon(Daikin160Protocol *Daikin160_) {
  state_t result = state_t_init;
  result.protocol = DAIKIN160;
  result.model    = -1;
  result.power    = Daikin160_->Power;
  result.mode     = daikinESPtoCommonMode(Daikin160_->Mode);
  result.celsius  = true;
  result.degrees  = daikin160GetTemp(Daikin160_);
  result.fanspeed = daikinESPtoCommonFanSpeed(daikin160GetFan(Daikin160_));
  result.swingv   = daikin160ToCommonSwingV(Daikin160_->SwingV);
  result.swingh   = kOffSwingH;
  result.quiet    = false;
  result.turbo    = false;
  result.light    = false;
  result.clean    = false;
  result.econo    = false;
  result.filter   = false;
  result.beep     = false;
  result.sleep    = -1;
  result.clock    = -1;
  return result;
}

void daikin160ToString(Daikin160Protocol *Daikin160_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Daikin160_->Power, kPowerStr, false);
  addModeToString(buf, cap, Daikin160_->Mode, kDaikinAuto, kDaikinCool,
                  kDaikinHeat, kDaikinDry, kDaikinFan);
  addTempToString(buf, cap, daikin160GetTemp(Daikin160_), true, true);
  addFanToString(buf, cap, daikin160GetFan(Daikin160_), kDaikinFanMax, kDaikinFanMin,
                 kDaikinFanAuto, kDaikinFanQuiet, kDaikinFanMed,
                 kDaikinFanMax);
  addIntToString(buf, cap, Daikin160_->SwingV, kSwingVStr, true);
}

void IRDaikin176(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin176Begin(void) {  }

void daikin176Checksum(Daikin176Protocol *Daikin176_) {
  Daikin176_->Sum1 = sumBytes8(Daikin176_->raw, kDaikin176Section1Length - 1, 0);
  Daikin176_->Sum2 = sumBytes8(Daikin176_->raw + kDaikin176Section1Length,
                              kDaikin176Section2Length - 1, 0);
}

void daikin176StateReset(Daikin176Protocol *Daikin176_) {
  for (uint8_t i = 0; i < kDaikin176StateLength; i++) {
      Daikin176_->raw[i] = 0x00;
  }
  Daikin176_->raw[0]  = 0x11;
  Daikin176_->raw[1]  = 0xDA;
  Daikin176_->raw[2]  = 0x17;
  Daikin176_->raw[3]  = 0x18;
  Daikin176_->raw[4]  = 0x04;
  Daikin176_->raw[7]  = 0x11;
  Daikin176_->raw[8]  = 0xDA;
  Daikin176_->raw[9]  = 0x17;
  Daikin176_->raw[10] = 0x18;
  Daikin176_->raw[12] = 0x73;
  Daikin176_->raw[14] = 0x20;
  Daikin176_->raw[18] = 0x16;
  Daikin176_->raw[20] = 0x20;
  daikin176Checksum(Daikin176_);
  Daikin176_->saved_temp = daikin176GetTemp(Daikin176_);
}

bool daikin176ValidChecksum(uint8_t state[], const uint16_t length) {
  return _daikin176ValidChecksum(state, length);
}

void daikin176GetRaw(Daikin176Protocol *Daikin176_, uint8_t *output) {
  daikin176Checksum(Daikin176_);
  memcpy(output, Daikin176_->raw, kDaikin176StateLength);
}

void daikin176SetRaw(Daikin176Protocol *Daikin176_, const uint8_t new_code[]) {
  memcpy(Daikin176_->raw, new_code, kDaikin176StateLength);
  Daikin176_->saved_temp = daikin176GetTemp(Daikin176_);
}

void daikin176Send(ir_send_ctx_t *sctx, Daikin176Protocol *Daikin176_, const uint16_t repeat) {
  uint8_t tmp[kDaikin176StateLength];

  daikin176GetRaw(Daikin176_, tmp);

  sendDaikin176(sctx, tmp, kDaikin176StateLength, repeat);
}

void daikin176On(Daikin176Protocol *Daikin176_)  { daikin176SetPower(Daikin176_, true); }
void daikin176Off(Daikin176Protocol *Daikin176_) { daikin176SetPower(Daikin176_, false); }

void daikin176SetPower(Daikin176Protocol *Daikin176_, const bool on) {
  Daikin176_->ModeButton = 0;
  Daikin176_->Power = on;
}
bool daikin176GetPower(Daikin176Protocol *Daikin176_) { return Daikin176_->Power; }

uint8_t daikin176GetMode(Daikin176Protocol *Daikin176_) { return Daikin176_->Mode; }
void daikin176SetMode(Daikin176Protocol *Daikin176_, const uint8_t mode) {
  uint8_t altmode = 0;
  Daikin176_->Mode = mode;
  switch (mode) {
    case kDaikin176Dry:  altmode = 2; break;
    case kDaikin176Fan:  altmode = 6; break;
    case kDaikin176Auto:
    case kDaikin176Cool:
    case kDaikin176Heat: altmode = 7; break;
    default: Daikin176_->Mode = kDaikin176Cool; altmode = 7; break;
  }
  Daikin176_->AltMode = altmode;
  daikin176SetTemp(Daikin176_, Daikin176_->saved_temp);
  Daikin176_->ModeButton = kDaikin176ModeButton;
}

uint8_t daikin176ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kDryOpMode:  return kDaikin176Dry;
    case kHeatOpMode: return kDaikin176Heat;
    case kFanOpMode:  return kDaikin176Fan;
    case kAutoOpMode: return kDaikin176Auto;
    default:          return kDaikin176Cool;
  }
}

opmode_t daikin176ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kDaikin176Dry:  return kDryOpMode;
    case kDaikin176Heat: return kHeatOpMode;
    case kDaikin176Fan:  return kFanOpMode;
    case kDaikin176Auto: return kAutoOpMode;
    default:             return kCoolOpMode;
  }
}

void daikin176SetTemp(Daikin176Protocol *Daikin176_, const uint8_t temp) {
  uint8_t degrees = (temp < kDaikinMinTemp) ? kDaikinMinTemp : temp;
  if (degrees > kDaikinMaxTemp) {
      degrees = kDaikinMaxTemp;
  }
  Daikin176_->saved_temp = degrees;
  switch (Daikin176_->Mode) {
    case kDaikin176Dry:
    case kDaikin176Fan:
      degrees = kDaikin176DryFanTemp;
      break;
  }
  Daikin176_->Temp = degrees - 9;
  Daikin176_->ModeButton = 0;
}
uint8_t daikin176GetTemp(Daikin176Protocol *Daikin176_) { return Daikin176_->Temp + 9; }

void daikin176SetFan(Daikin176Protocol *Daikin176_, const uint8_t fan) {
  switch (fan) {
    case kDaikinFanMin:
    case kDaikin176FanMax:
      Daikin176_->Fan = fan;
      break;
    default:
      Daikin176_->Fan = kDaikin176FanMax;
      break;
  }
  Daikin176_->ModeButton = 0;
}
uint8_t daikin176GetFan(Daikin176Protocol *Daikin176_) { return Daikin176_->Fan; }

uint8_t daikin176ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed: return kDaikinFanMin;
    default:           return kDaikin176FanMax;
  }
}

void daikin176SetSwingHorizontal(Daikin176Protocol *Daikin176_, const uint8_t position) {
  switch (position) {
    case kDaikin176SwingHOff:
    case kDaikin176SwingHAuto:
      Daikin176_->SwingH = position;
      break;
    default:
      Daikin176_->SwingH = kDaikin176SwingHAuto;
  }
}
uint8_t daikin176GetSwingHorizontal(Daikin176Protocol *Daikin176_) { return Daikin176_->SwingH; }

uint8_t daikin176GetId(Daikin176Protocol *Daikin176_) { return Daikin176_->Id1; }
void daikin176SetId(Daikin176Protocol *Daikin176_, const uint8_t num) {
  Daikin176_->Id1 = num;
  Daikin176_->Id2 = num;
}

uint8_t daikin176ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kOffSwingH:  return kDaikin176SwingHOff;
    case kAutoSwingH: return kDaikin176SwingHAuto;
    default:          return kDaikin176SwingHAuto;
  }
}

swingh_t daikin176ToCommonSwingH(const uint8_t setting) {
  switch (setting) {
    case kDaikin176SwingHOff:  return kOffSwingH;
    case kDaikin176SwingHAuto: return kAutoSwingH;
    default:                   return kAutoSwingH;
  }
}

fanspeed_t daikin176ToCommonFanSpeed(const uint8_t speed) {
  return (speed == kDaikinFanMin) ? kMinFanSpeed : kMaxFanSpeed;
}

state_t daikin176ToCommon(Daikin176Protocol *Daikin176_) {
  state_t result = state_t_init;
  result.protocol = DAIKIN176;
  result.model    = -1;
  result.power    = Daikin176_->Power;
  result.mode     = daikin176ToCommonMode(Daikin176_->Mode);
  result.celsius  = true;
  result.degrees  = daikin176GetTemp(Daikin176_);
  result.fanspeed = daikin176ToCommonFanSpeed(Daikin176_->Fan);
  result.swingh   = daikin176ToCommonSwingH(Daikin176_->SwingH);
  result.swingv   = kOffSwingV;
  result.quiet    = false;
  result.turbo    = false;
  result.light    = false;
  result.clean    = false;
  result.econo    = false;
  result.filter   = false;
  result.beep     = false;
  result.sleep    = -1;
  result.clock    = -1;
  return result;
}

void daikin176ToString(Daikin176Protocol *Daikin176_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Daikin176_->Power, kPowerStr, false);
  addModeToString(buf, cap, Daikin176_->Mode, kDaikin176Auto, kDaikin176Cool,
                  kDaikin176Heat, kDaikin176Dry, kDaikin176Fan);
  addTempToString(buf, cap, daikin176GetTemp(Daikin176_), true, true);
  addFanToString(buf, cap, Daikin176_->Fan, kDaikin176FanMax, kDaikinFanMin,
                 kDaikinFanMin, kDaikinFanMin, kDaikinFanMin, kDaikin176FanMax);
  addIntToString(buf, cap, Daikin176_->SwingH, kSwingHStr, true);
  addIntToString(buf, cap, Daikin176_->Id1, kIdStr, true);
}

void IRDaikin128(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin128Begin(void) {  }

uint8_t daikin128CalcFirstChecksum(const uint8_t state[]) {
  return _daikin128CalcFirstChecksum(state);
}

uint8_t daikin128CalcSecondChecksum(const uint8_t state[]) {
  return _daikin128CalcSecondChecksum(state);
}

void daikin128Checksum(Daikin128Protocol *Daikin128_) {
  Daikin128_->Sum1 = _daikin128CalcFirstChecksum(Daikin128_->raw);
  Daikin128_->Sum2 = _daikin128CalcSecondChecksum(Daikin128_->raw);
}

bool daikin128ValidChecksum(uint8_t state[]) {
  return _daikin128ValidChecksum(state);
}

void daikin128StateReset(Daikin128Protocol *Daikin128_) {
  for (uint8_t i = 0; i < kDaikin128StateLength; i++) {
      Daikin128_->raw[i] = 0x00;
  }
  Daikin128_->raw[0] = 0x16;
  Daikin128_->raw[7] = 0x04;
  Daikin128_->raw[8] = 0xA1;
}

void daikin128GetRaw(Daikin128Protocol *Daikin128_, uint8_t *output) {
  daikin128Checksum(Daikin128_);
  memcpy(output, Daikin128_->raw, kDaikin128StateLength);
}

void daikin128SetRaw(Daikin128Protocol *Daikin128_, const uint8_t new_code[]) {
  memcpy(Daikin128_->raw, new_code, kDaikin128StateLength);
}

void daikin128Send(ir_send_ctx_t *sctx, Daikin128Protocol *Daikin128_, const uint16_t repeat) {
  uint8_t tmp[kDaikin128StateLength];

  daikin128GetRaw(Daikin128_, tmp);

  sendDaikin128(sctx, tmp, kDaikin128StateLength, repeat);
}

void daikin128SetPowerToggle(Daikin128Protocol *Daikin128_, const bool toggle) { Daikin128_->Power = toggle; }
bool daikin128GetPowerToggle(Daikin128Protocol *Daikin128_) { return Daikin128_->Power; }

uint8_t daikin128GetMode(Daikin128Protocol *Daikin128_) { return Daikin128_->Mode; }

uint8_t daikin128GetFan(Daikin128Protocol *Daikin128_) { return Daikin128_->Fan; }

void daikin128SetFan(Daikin128Protocol *Daikin128_, const uint8_t speed) {
  uint8_t new_speed = speed;
  uint8_t mode = Daikin128_->Mode;
  switch (speed) {
    case kDaikin128FanQuiet:
    case kDaikin128FanPowerful:
      if (mode == kDaikin128Auto) {
          new_speed = kDaikin128FanAuto;
      }
      __attribute__((fallthrough));
    case kDaikin128FanAuto:
    case kDaikin128FanHigh:
    case kDaikin128FanMed:
    case kDaikin128FanLow:
      Daikin128_->Fan = new_speed;
      break;
    default:
      Daikin128_->Fan = kDaikin128FanAuto;
      return;
  }
}

bool daikin128GetEcono(Daikin128Protocol *Daikin128_) { return Daikin128_->Econo; }
void daikin128SetEcono(Daikin128Protocol *Daikin128_, const bool on) {
  uint8_t mode = Daikin128_->Mode;
  Daikin128_->Econo = (on && (mode == kDaikin128Cool || mode == kDaikin128Heat));
}

void daikin128SetMode(Daikin128Protocol *Daikin128_, const uint8_t mode) {
  switch (mode) {
    case kDaikin128Auto:
    case kDaikin128Cool:
    case kDaikin128Heat:
    case kDaikin128Fan:
    case kDaikin128Dry:
      Daikin128_->Mode = mode;
      break;
    default:
      Daikin128_->Mode = kDaikin128Auto;
      break;
  }
  daikin128SetFan(Daikin128_, daikin128GetFan(Daikin128_));
  daikin128SetEcono(Daikin128_, daikin128GetEcono(Daikin128_));
}

uint8_t daikin128ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kDaikin128Cool;
    case kHeatOpMode: return kDaikin128Heat;
    case kDryOpMode:  return kDaikinDry;
    case kFanOpMode:  return kDaikin128Fan;
    default:          return kDaikin128Auto;
  }
}

opmode_t daikin128ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kDaikin128Cool: return kCoolOpMode;
    case kDaikin128Heat: return kHeatOpMode;
    case kDaikin128Dry:  return kDryOpMode;
    case kDaikin128Fan:  return kFanOpMode;
    default:             return kAutoOpMode;
  }
}

void daikin128SetTemp(Daikin128Protocol *Daikin128_, const uint8_t temp) {
  uint8_t degrees = (temp < kDaikin128MinTemp) ? kDaikin128MinTemp : temp;
  if (degrees > kDaikin128MaxTemp) {
      degrees = kDaikin128MaxTemp;
  }
  Daikin128_->Temp = uint8ToBcd(degrees);
}
uint8_t daikin128GetTemp(Daikin128Protocol *Daikin128_) { return bcdToUint8(Daikin128_->Temp); }

uint8_t daikin128ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kDaikinFanQuiet;
    case kLowFanSpeed:    return kDaikin128FanLow;
    case kMediumFanSpeed: return kDaikin128FanMed;
    case kHighFanSpeed:   return kDaikin128FanHigh;
    case kMaxFanSpeed:    return kDaikin128FanPowerful;
    default:              return kDaikin128FanAuto;
  }
}

fanspeed_t daikin128ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kDaikin128FanPowerful: return kMaxFanSpeed;
    case kDaikin128FanHigh:     return kHighFanSpeed;
    case kDaikin128FanMed:      return kMediumFanSpeed;
    case kDaikin128FanLow:      return kLowFanSpeed;
    case kDaikinFanQuiet:       return kMinFanSpeed;
    default:                    return kAutoFanSpeed;
  }
}

void daikin128SetSwingVertical(Daikin128Protocol *Daikin128_, const bool on) { Daikin128_->SwingV = on; }
bool daikin128GetSwingVertical(Daikin128Protocol *Daikin128_) { return Daikin128_->SwingV; }

void daikin128SetSleep(Daikin128Protocol *Daikin128_, const bool on) { Daikin128_->Sleep = on; }
bool daikin128GetSleep(Daikin128Protocol *Daikin128_) { return Daikin128_->Sleep; }

void daikin128SetQuiet(Daikin128Protocol *Daikin128_, const bool on) {
  uint8_t mode = Daikin128_->Mode;
  if (on && (mode == kDaikin128Cool || mode == kDaikin128Heat)) {
    daikin128SetFan(Daikin128_, kDaikin128FanQuiet);
  }
  else if (Daikin128_->Fan == kDaikin128FanQuiet) {
    daikin128SetFan(Daikin128_, kDaikin128FanAuto);
  }
}
bool daikin128GetQuiet(Daikin128Protocol *Daikin128_) { return Daikin128_->Fan == kDaikin128FanQuiet; }

void daikin128SetPowerful(Daikin128Protocol *Daikin128_, const bool on) {
  uint8_t mode = Daikin128_->Mode;
  if (on && (mode == kDaikin128Cool || mode == kDaikin128Heat)) {
    daikin128SetFan(Daikin128_, kDaikin128FanPowerful);
  }
  else if (Daikin128_->Fan == kDaikin128FanPowerful) {
    daikin128SetFan(Daikin128_, kDaikin128FanAuto);
  }
}
bool daikin128GetPowerful(Daikin128Protocol *Daikin128_) {
  return Daikin128_->Fan == kDaikin128FanPowerful;
}

void daikin128SetClock(Daikin128Protocol *Daikin128_, const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins_since_midnight >= 24 * 60) {
      mins = 0;
  }
  Daikin128_->ClockHours = uint8ToBcd(mins / 60);
  Daikin128_->ClockMins  = uint8ToBcd(mins % 60);
}
uint16_t daikin128GetClock(Daikin128Protocol *Daikin128_) {
  return bcdToUint8(Daikin128_->ClockHours) * 60 +
         bcdToUint8(Daikin128_->ClockMins);
}

void daikin128SetOnTimerEnabled(Daikin128Protocol *Daikin128_, const bool on) { Daikin128_->OnTimer = on; }
bool daikin128GetOnTimerEnabled(Daikin128Protocol *Daikin128_) { return Daikin128_->OnTimer; }

void daikin128SetOnTimer(Daikin128Protocol *Daikin128_, const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins_since_midnight >= 24 * 60) {
      mins = 0;
  }
  Daikin128_->OnHalfHour = (mins % 60) >= 30;
  Daikin128_->OnHours    = uint8ToBcd(mins / 60);
}
uint16_t daikin128GetOnTimer(Daikin128Protocol *Daikin128_) {
  return bcdToUint8(Daikin128_->OnHours) * 60 +
         (Daikin128_->OnHalfHour ? 30 : 0);
}

void daikin128SetOffTimerEnabled(Daikin128Protocol *Daikin128_, const bool on) { Daikin128_->OffTimer = on; }
bool daikin128GetOffTimerEnabled(Daikin128Protocol *Daikin128_) { return Daikin128_->OffTimer; }

void daikin128SetOffTimer(Daikin128Protocol *Daikin128_, const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins_since_midnight >= 24 * 60) {
      mins = 0;
  }
  Daikin128_->OffHalfHour = (mins % 60) >= 30;
  Daikin128_->OffHours    = uint8ToBcd(mins / 60);
}
uint16_t daikin128GetOffTimer(Daikin128Protocol *Daikin128_) {
  return bcdToUint8(Daikin128_->OffHours) * 60 +
         (Daikin128_->OffHalfHour ? 30 : 0);
}

void daikin128SetLightToggle(Daikin128Protocol *Daikin128_, const uint8_t unit_type) {
  Daikin128_->Ceiling = 0;
  Daikin128_->Wall = 0;
  switch (unit_type) {
    case kDaikin128BitCeiling: Daikin128_->Ceiling = 1; break;
    case kDaikin128BitWall:    Daikin128_->Wall = 1;    break;
  }
}
uint8_t daikin128GetLightToggle(Daikin128Protocol *Daikin128_) {
  if (Daikin128_->Ceiling) {
      return kDaikin128BitCeiling;
  }
  if (Daikin128_->Wall) {
      return kDaikin128BitWall;
  }
  return 0;
}

state_t daikin128ToCommon(Daikin128Protocol *Daikin128_, const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
      result = *prev;
  }
  result.protocol = DAIKIN128;
  result.model    = -1;
  result.power    = result.power ^ Daikin128_->Power;
  result.mode     = daikin128ToCommonMode(Daikin128_->Mode);
  result.celsius  = true;
  result.degrees  = daikin128GetTemp(Daikin128_);
  result.fanspeed = daikin128ToCommonFanSpeed(Daikin128_->Fan);
  result.swingv   = Daikin128_->SwingV ? kAutoSwingV : kOffSwingV;
  result.quiet    = daikin128GetQuiet(Daikin128_);
  result.turbo    = daikin128GetPowerful(Daikin128_);
  result.econo    = Daikin128_->Econo;
  result.light    = result.light ^ (daikin128GetLightToggle(Daikin128_) != 0);
  result.sleep    = Daikin128_->Sleep ? 0 : -1;
  result.clock    = daikin128GetClock(Daikin128_);
  result.swingh   = kOffSwingH;
  result.clean    = false;
  result.filter   = false;
  result.beep     = false;
  return result;
}

void daikin128ToString(Daikin128Protocol *Daikin128_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Daikin128_->Power, kPowerToggleStr, false);
  addModeToString(buf, cap, Daikin128_->Mode, kDaikin128Auto, kDaikin128Cool,
                  kDaikin128Heat, kDaikin128Dry, kDaikin128Fan);
  addTempToString(buf, cap, daikin128GetTemp(Daikin128_), true, true);
  addFanToString(buf, cap, Daikin128_->Fan, kDaikin128FanHigh, kDaikin128FanLow,
                 kDaikin128FanAuto, kDaikin128FanQuiet, kDaikin128FanMed,
                 kDaikin128FanHigh);
  addBoolToString(buf, cap, daikin128GetPowerful(Daikin128_), kPowerfulStr, true);
  addBoolToString(buf, cap, daikin128GetQuiet(Daikin128_),    kQuietStr,    true);
  addBoolToString(buf, cap, Daikin128_->SwingV,      kSwingVStr,   true);
  addBoolToString(buf, cap, Daikin128_->Sleep,       kSleepStr,    true);
  addBoolToString(buf, cap, Daikin128_->Econo,       kEconoStr,    true);
  addLabeledString(buf, cap, "", kClockStr, true);
  minsToString(buf, cap, daikin128GetClock(Daikin128_));
  addBoolToString(buf, cap, Daikin128_->OnTimer, kOnTimerStr, true);
  addLabeledString(buf, cap, "", kOnTimerStr, true);
  minsToString(buf, cap, daikin128GetOnTimer(Daikin128_));
  addBoolToString(buf, cap, Daikin128_->OffTimer, kOffTimerStr, true);
  addLabeledString(buf, cap, "", kOffTimerStr, true);
  minsToString(buf, cap, daikin128GetOffTimer(Daikin128_));
  addIntToString(buf, cap, daikin128GetLightToggle(Daikin128_), kLightToggleStr, true);
}

void IRDaikin152(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                 const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin152Begin(void) {  }

void daikin152Checksum(Daikin152Protocol *Daikin152_) {
  Daikin152_->Sum = sumBytes8(Daikin152_->raw, kDaikin152StateLength - 1, 0);
}

void daikin152StateReset(Daikin152Protocol *Daikin152_) {
  for (uint8_t i = 3; i < kDaikin152StateLength; i++) {
      Daikin152_->raw[i] = 0x00;
  }
  Daikin152_->raw[0]  = 0x11;
  Daikin152_->raw[1]  = 0xDA;
  Daikin152_->raw[2]  = 0x27;
  Daikin152_->raw[15] = 0xC5;
}

bool daikin152ValidChecksum(uint8_t state[], const uint16_t length) {
  return _daikin152ValidChecksum(state, length);
}

void daikin152GetRaw(Daikin152Protocol *Daikin152_, uint8_t *output) {
  daikin152Checksum(Daikin152_);
  memcpy(output, Daikin152_->raw, kDaikin152StateLength);
}

void daikin152SetRaw(Daikin152Protocol *Daikin152_, const uint8_t new_code[]) {
  memcpy(Daikin152_->raw, new_code, kDaikin152StateLength);
}

void daikin152Send(ir_send_ctx_t *sctx, Daikin152Protocol *Daikin152_, const uint16_t repeat) {
  uint8_t tmp[kDaikin152StateLength];

  daikin152GetRaw(Daikin152_, tmp);

  sendDaikin152(sctx, tmp, kDaikin152StateLength, repeat);
}

void daikin152On(Daikin152Protocol *Daikin152_)  { daikin152SetPower(Daikin152_, true); }
void daikin152Off(Daikin152Protocol *Daikin152_) { daikin152SetPower(Daikin152_, false); }

void daikin152SetPower(Daikin152Protocol *Daikin152_, const bool on) { Daikin152_->Power = on; }
bool daikin152GetPower(Daikin152Protocol *Daikin152_) { return Daikin152_->Power; }

uint8_t daikin152GetMode(Daikin152Protocol *Daikin152_) { return Daikin152_->Mode; }
void daikin152SetMode(Daikin152Protocol *Daikin152_, const uint8_t mode) {
  switch (mode) {
    case kDaikinFan:
      daikin152SetTemp(Daikin152_, kDaikin152FanTemp);
      break;
    case kDaikinDry:
      daikin152SetTemp(Daikin152_, kDaikin152DryTemp);
      break;
    case kDaikinAuto:
    case kDaikinCool:
    case kDaikinHeat:
      break;
    default:
      Daikin152_->Mode = kDaikinAuto;
      return;
  }
  Daikin152_->Mode = mode;
}

uint8_t daikin152ConvertMode(const opmode_t mode) {
  return daikinESPconvertMode(mode);
}

void daikin152SetTemp(Daikin152Protocol *Daikin152_, const uint8_t temp) {
  uint8_t floor = (Daikin152_->Mode == kDaikinHeat) ? kDaikinMinTemp
                                                  : kDaikin2MinCoolTemp;
  uint8_t degrees = (temp < floor) ? floor : temp;
  if (degrees > kDaikinMaxTemp) {
      degrees = kDaikinMaxTemp;
  }
  if (temp == kDaikin152FanTemp) {
      degrees = temp;
  }
  Daikin152_->Temp = degrees;
}
uint8_t daikin152GetTemp(Daikin152Protocol *Daikin152_) { return Daikin152_->Temp; }

void daikin152SetFan(Daikin152Protocol *Daikin152_, const uint8_t fan) {
  uint8_t fanset;
  if (fan == kDaikinFanQuiet || fan == kDaikinFanAuto) {
    fanset = fan;
  }
  else if (fan < kDaikinFanMin || fan > kDaikinFanMax) {
    fanset = kDaikinFanAuto;
  }
  else {
    fanset = 2 + fan;
  }
  Daikin152_->Fan = fanset;
}
uint8_t daikin152GetFan(Daikin152Protocol *Daikin152_) {
  const uint8_t fan = Daikin152_->Fan;
  switch (fan) {
    case kDaikinFanAuto:
    case kDaikinFanQuiet: return fan;
    default:              return fan - 2;
  }
}

uint8_t daikin152ConvertFan(const fanspeed_t speed) {
  return daikinESPconvertFan(speed);
}

void daikin152SetSwingV(Daikin152Protocol *Daikin152_, const bool on) {
  Daikin152_->SwingV = (on ? kDaikinSwingOn : kDaikinSwingOff);
}
bool daikin152GetSwingV(Daikin152Protocol *Daikin152_) { return Daikin152_->SwingV; }

bool daikin152GetQuiet(Daikin152Protocol *Daikin152_) { return Daikin152_->Quiet; }
void daikin152SetQuiet(Daikin152Protocol *Daikin152_, const bool on) {
  Daikin152_->Quiet = on;
  if (on) {
      daikin152SetPowerful(Daikin152_, false);
  }
}

bool daikin152GetPowerful(Daikin152Protocol *Daikin152_) { return Daikin152_->Powerful; }
void daikin152SetPowerful(Daikin152Protocol *Daikin152_, const bool on) {
  Daikin152_->Powerful = on;
  if (on) {
    daikin152SetQuiet(Daikin152_, false);
    daikin152SetComfort(Daikin152_, false);
    daikin152SetEcono(Daikin152_, false);
  }
}

void daikin152SetSensor(Daikin152Protocol *Daikin152_, const bool on) { Daikin152_->Sensor = on; }
bool daikin152GetSensor(Daikin152Protocol *Daikin152_) { return Daikin152_->Sensor; }

void daikin152SetEcono(Daikin152Protocol *Daikin152_, const bool on) {
  Daikin152_->Econo = on;
  if (on) {
      daikin152SetPowerful(Daikin152_, false);
  }
}
bool daikin152GetEcono(Daikin152Protocol *Daikin152_) { return Daikin152_->Econo; }

void daikin152SetComfort(Daikin152Protocol *Daikin152_, const bool on) {
  Daikin152_->Comfort = on;
  if (on) {
    daikin152SetPowerful(Daikin152_, false);
    daikin152SetFan(Daikin152_, kDaikinFanAuto);
    daikin152SetSwingV(Daikin152_, false);
  }
}
bool daikin152GetComfort(Daikin152Protocol *Daikin152_) { return Daikin152_->Comfort; }

state_t daikin152ToCommon(Daikin152Protocol *Daikin152_) {
  state_t result = state_t_init;
  result.protocol = DAIKIN152;
  result.model    = -1;
  result.power    = Daikin152_->Power;
  result.mode     = daikinESPtoCommonMode(Daikin152_->Mode);
  result.celsius  = true;
  result.degrees  = Daikin152_->Temp;
  result.fanspeed = daikinESPtoCommonFanSpeed(daikin152GetFan(Daikin152_));
  result.swingv   = Daikin152_->SwingV ? kAutoSwingV : kOffSwingV;
  result.quiet    = Daikin152_->Quiet;
  result.turbo    = Daikin152_->Powerful;
  result.econo    = Daikin152_->Econo;
  result.swingh   = kOffSwingH;
  result.clean    = false;
  result.filter   = false;
  result.light    = false;
  result.beep     = false;
  result.sleep    = -1;
  result.clock    = -1;
  return result;
}

void daikin152ToString(Daikin152Protocol *Daikin152_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Daikin152_->Power, kPowerStr, false);
  addModeToString(buf, cap, Daikin152_->Mode, kDaikinAuto, kDaikinCool,
                  kDaikinHeat, kDaikinDry, kDaikinFan);
  addTempToString(buf, cap, Daikin152_->Temp, true, true);
  addFanToString(buf, cap, daikin152GetFan(Daikin152_), kDaikinFanMax, kDaikinFanMin,
                 kDaikinFanAuto, kDaikinFanQuiet, kDaikinFanMed, kDaikinFanMax);
  addBoolToString(buf, cap, Daikin152_->SwingV,   kSwingVStr,   true);
  addBoolToString(buf, cap, Daikin152_->Powerful, kPowerfulStr, true);
  addBoolToString(buf, cap, Daikin152_->Quiet,    kQuietStr,    true);
  addBoolToString(buf, cap, Daikin152_->Econo,    kEconoStr,    true);
  addBoolToString(buf, cap, Daikin152_->Sensor,   kSensorStr,   true);
  addBoolToString(buf, cap, Daikin152_->Comfort,  kComfortStr,  true);
}

void IRDaikin64(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void daikin64Begin(void) {  }

uint8_t daikin64CalcChecksum(const uint64_t state) {
  return _daikin64CalcChecksum(state);
}

bool daikin64ValidChecksum(const uint64_t state) {
  return _daikin64ValidChecksum(state);
}

void daikin64Checksum(Daikin64Protocol *Daikin64_) { Daikin64_->Sum = _daikin64CalcChecksum(Daikin64_->raw); }

void daikin64StateReset(Daikin64Protocol *Daikin64_) { Daikin64_->raw = kDaikin64KnownGoodState; }

uint64_t daikin64GetRaw(Daikin64Protocol *Daikin64_) {
  daikin64Checksum(Daikin64_);
  return Daikin64_->raw;
}

void daikin64SetRaw(Daikin64Protocol *Daikin64_, const uint64_t new_state) { Daikin64_->raw = new_state; }

void daikin64Send(ir_send_ctx_t *sctx, Daikin64Protocol *Daikin64_, const uint16_t repeat) {
  sendDaikin64(sctx, daikin64GetRaw(Daikin64_), kDaikin64Bits, repeat);
}

void daikin64SetPowerToggle(Daikin64Protocol *Daikin64_, const bool on) { Daikin64_->Power = on; }
bool daikin64GetPowerToggle(Daikin64Protocol *Daikin64_) { return Daikin64_->Power; }

void daikin64SetTemp(Daikin64Protocol *Daikin64_, const uint8_t temp) {
  uint8_t degrees = (temp < kDaikin64MinTemp) ? kDaikin64MinTemp : temp;
  if (degrees > kDaikin64MaxTemp) {
      degrees = kDaikin64MaxTemp;
  }
  Daikin64_->Temp = uint8ToBcd(degrees);
}
uint8_t daikin64GetTemp(Daikin64Protocol *Daikin64_) { return bcdToUint8(Daikin64_->Temp); }

uint8_t daikin64GetMode(Daikin64Protocol *Daikin64_) { return Daikin64_->Mode; }
void daikin64SetMode(Daikin64Protocol *Daikin64_, const uint8_t mode) {
  switch (mode) {
    case kDaikin64Fan:
    case kDaikin64Dry:
    case kDaikin64Cool:
    case kDaikin64Heat:
      Daikin64_->Mode = mode;
      break;
    default:
      Daikin64_->Mode = kDaikin64Cool;
  }
}

uint8_t daikin64ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kDryOpMode:  return kDaikin64Dry;
    case kFanOpMode:  return kDaikin64Fan;
    case kHeatOpMode: return kDaikin64Heat;
    default:          return kDaikin64Cool;
  }
}

opmode_t daikin64ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kDaikin64Cool: return kCoolOpMode;
    case kDaikin64Heat: return kHeatOpMode;
    case kDaikin64Dry:  return kDryOpMode;
    case kDaikin64Fan:  return kFanOpMode;
    default:            return kAutoOpMode;
  }
}

uint8_t daikin64GetFan(Daikin64Protocol *Daikin64_) { return Daikin64_->Fan; }
void daikin64SetFan(Daikin64Protocol *Daikin64_, const uint8_t speed) {
  switch (speed) {
    case kDaikin64FanQuiet:
    case kDaikin64FanTurbo:
    case kDaikin64FanAuto:
    case kDaikin64FanHigh:
    case kDaikin64FanMed:
    case kDaikin64FanLow:
      Daikin64_->Fan = speed;
      break;
    default:
      Daikin64_->Fan = kDaikin64FanAuto;
  }
}

uint8_t daikin64ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kDaikin64FanQuiet;
    case kLowFanSpeed:    return kDaikin64FanLow;
    case kMediumFanSpeed: return kDaikin64FanMed;
    case kHighFanSpeed:   return kDaikin64FanHigh;
    case kMaxFanSpeed:    return kDaikin64FanTurbo;
    default:              return kDaikin64FanAuto;
  }
}

fanspeed_t daikin64ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kDaikin64FanTurbo: return kMaxFanSpeed;
    case kDaikin64FanHigh:  return kHighFanSpeed;
    case kDaikin64FanMed:   return kMediumFanSpeed;
    case kDaikin64FanLow:   return kLowFanSpeed;
    case kDaikinFanQuiet:   return kMinFanSpeed;
    default:                return kAutoFanSpeed;
  }
}

bool daikin64GetTurbo(Daikin64Protocol *Daikin64_) { return Daikin64_->Fan == kDaikin64FanTurbo; }
void daikin64SetTurbo(Daikin64Protocol *Daikin64_, const bool on) {
  if (on) {
      daikin64SetFan(Daikin64_, kDaikin64FanTurbo);
  }
  else if (Daikin64_->Fan == kDaikin64FanTurbo) {
      daikin64SetFan(Daikin64_, kDaikin64FanAuto);
  }
}

bool daikin64GetQuiet(Daikin64Protocol *Daikin64_) { return Daikin64_->Fan == kDaikin64FanQuiet; }
void daikin64SetQuiet(Daikin64Protocol *Daikin64_, const bool on) {
  if (on) {
      daikin64SetFan(Daikin64_, kDaikin64FanQuiet);
  }
  else if (Daikin64_->Fan == kDaikin64FanQuiet) {
      daikin64SetFan(Daikin64_, kDaikin64FanAuto);
  }
}

void daikin64SetSwingVertical(Daikin64Protocol *Daikin64_, const bool on) { Daikin64_->SwingV = on; }
bool daikin64GetSwingVertical(Daikin64Protocol *Daikin64_) { return Daikin64_->SwingV; }

void daikin64SetSleep(Daikin64Protocol *Daikin64_, const bool on) { Daikin64_->Sleep = on; }
bool daikin64GetSleep(Daikin64Protocol *Daikin64_) { return Daikin64_->Sleep; }

void daikin64SetClock(Daikin64Protocol *Daikin64_, const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins_since_midnight >= 24 * 60) {
      mins = 0;
  }
  Daikin64_->ClockMins  = uint8ToBcd(mins % 60);
  Daikin64_->ClockHours = uint8ToBcd(mins / 60);
}
uint16_t daikin64GetClock(Daikin64Protocol *Daikin64_) {
  return bcdToUint8(Daikin64_->ClockHours) * 60 +
         bcdToUint8(Daikin64_->ClockMins);
}

void daikin64SetOnTimeEnabled(Daikin64Protocol *Daikin64_, const bool on) { Daikin64_->OnTimer = on; }
bool daikin64GetOnTimeEnabled(Daikin64Protocol *Daikin64_) { return Daikin64_->OnTimer; }

uint16_t daikin64GetOnTime(Daikin64Protocol *Daikin64_) {
  return bcdToUint8(Daikin64_->OnHours) * 60 +
         (Daikin64_->OnHalfHour ? 30 : 0);
}
void daikin64SetOnTime(Daikin64Protocol *Daikin64_, const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins_since_midnight >= 24 * 60) {
      mins = 0;
  }
  Daikin64_->OnHalfHour = (mins % 60) >= 30;
  Daikin64_->OnHours    = uint8ToBcd(mins / 60);
}

void daikin64SetOffTimeEnabled(Daikin64Protocol *Daikin64_, const bool on) { Daikin64_->OffTimer = on; }
bool daikin64GetOffTimeEnabled(Daikin64Protocol *Daikin64_) { return Daikin64_->OffTimer; }

uint16_t daikin64GetOffTime(Daikin64Protocol *Daikin64_) {
  return bcdToUint8(Daikin64_->OffHours) * 60 +
         (Daikin64_->OffHalfHour ? 30 : 0);
}
void daikin64SetOffTime(Daikin64Protocol *Daikin64_, const uint16_t mins_since_midnight) {
  uint16_t mins = mins_since_midnight;
  if (mins_since_midnight >= 24 * 60) {
      mins = 0;
  }
  Daikin64_->OffHalfHour = (mins % 60) >= 30;
  Daikin64_->OffHours    = uint8ToBcd(mins / 60);
}

state_t daikin64ToCommon(Daikin64Protocol *Daikin64_, const state_t *prev) {
  state_t result = state_t_init;
  if (prev != NULL) {
      result = *prev;
  }
  result.protocol = DAIKIN64;
  result.model    = -1;
  result.power    = result.power ^ Daikin64_->Power;
  result.mode     = daikin64ToCommonMode(Daikin64_->Mode);
  result.celsius  = true;
  result.degrees  = daikin64GetTemp(Daikin64_);
  result.fanspeed = daikin64ToCommonFanSpeed(Daikin64_->Fan);
  result.swingv   = Daikin64_->SwingV ? kAutoSwingV : kOffSwingV;
  result.turbo    = daikin64GetTurbo(Daikin64_);
  result.quiet    = daikin64GetQuiet(Daikin64_);
  result.sleep    = Daikin64_->Sleep ? 0 : -1;
  result.clock    = daikin64GetClock(Daikin64_);
  result.swingh   = kOffSwingH;
  result.clean    = false;
  result.filter   = false;
  result.beep     = false;
  result.econo    = false;
  result.light    = false;
  return result;
}

void daikin64ToString(Daikin64Protocol *Daikin64_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Daikin64_->Power, kPowerToggleStr, false);
  addModeToString(buf, cap, Daikin64_->Mode, 0xFF, kDaikin64Cool,
                  kDaikin64Heat, kDaikin64Dry, kDaikin64Fan);
  addTempToString(buf, cap, daikin64GetTemp(Daikin64_), true, true);
  if (!daikin64GetTurbo(Daikin64_)) {
    addFanToString(buf, cap, Daikin64_->Fan, kDaikin64FanHigh, kDaikin64FanLow,
                   kDaikin64FanAuto, kDaikin64FanQuiet, kDaikin64FanMed,
                   kDaikin64FanHigh);
  } else {
    addIntToString(buf, cap, Daikin64_->Fan, kFanStr, true);
  }
  addBoolToString(buf, cap, daikin64GetTurbo(Daikin64_),  kTurboStr,  true);
  addBoolToString(buf, cap, daikin64GetQuiet(Daikin64_),  kQuietStr,  true);
  addBoolToString(buf, cap, Daikin64_->SwingV,    kSwingVStr, true);
  addBoolToString(buf, cap, Daikin64_->Sleep,     kSleepStr,  true);
  addLabeledString(buf, cap, "", kClockStr, true);
  minsToString(buf, cap, daikin64GetClock(Daikin64_));
  if (Daikin64_->OnTimer) {
    addLabeledString(buf, cap, "", kOnTimerStr, true);
    minsToString(buf, cap, daikin64GetOnTime(Daikin64_));
  } else {
    addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
  }
  if (Daikin64_->OffTimer) {
    addLabeledString(buf, cap, "", kOffTimerStr, true);
    minsToString(buf, cap, daikin64GetOffTime(Daikin64_));
  } else {
    addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
  }
}
