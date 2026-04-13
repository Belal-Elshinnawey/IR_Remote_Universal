// Copyright 2017 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_RCMM.h"

#define kRcmmHdrMark        416
#define kRcmmHdrMarkTicks    15
#define kRcmmHdrSpace       277
#define kRcmmHdrSpaceTicks   10
#define kRcmmBitMark        166
#define kRcmmBitMarkTicks     6
#define kRcmmBitSpace0      277
#define kRcmmBitSpace0Ticks  10
#define kRcmmBitSpace1      444
#define kRcmmBitSpace1Ticks  16
#define kRcmmBitSpace2      611
#define kRcmmBitSpace2Ticks  22
#define kRcmmBitSpace3      777
#define kRcmmBitSpace3Ticks  28
#define kRcmmRptLength      27778
#define kRcmmMinGap          3360
#define kRcmmMinGapTicks      120
#define kRcmmTolerance         10
#define kRcmmExcess            50

void sendRCMM(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kRcmmHdrMark, kRcmmHdrSpace);

  uint64_t mask = 0b11ULL << (nbits - 2);
  for (int32_t i = nbits; i > 0; i -= 2) {
    uint16_t bit_space;
    switch ((data & mask) >> (i - 2)) {
      case 0b00: bit_space = kRcmmBitSpace0; break;
      case 0b01: bit_space = kRcmmBitSpace1; break;
      case 0b10: bit_space = kRcmmBitSpace2; break;
      default:   bit_space = kRcmmBitSpace3; break;
    }
    add_ir_single_mark(sctx, kRcmmBitMark, bit_space);
    mask >>= 2;
  }

  add_ir_single_mark(sctx, kRcmmBitMark, kRcmmMinGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeRCMM(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  uint64_t data = 0;

  if (results->rawlen <= 4 + offset - 1) {
      return false;
  }

  int16_t maxBitSize = (uint16_t)results->rawlen - 5;
  if (maxBitSize > (int16_t)(sizeof(data) * 8)) {
    maxBitSize = sizeof(data) * 8;
  }

  if (strict) {
    if (maxBitSize < 12 || maxBitSize > 32) {
        return false;
    }
    if (maxBitSize < (int16_t)nbits) {
        return false;
    }
  }

  if (!matchMark(results->rawbuf[offset], kRcmmHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  uint32_t m_tick = results->rawbuf[offset++] * kRawTick / kRcmmHdrMarkTicks;
  if (!matchSpace(results->rawbuf[offset], kRcmmHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }
  uint32_t s_tick = results->rawbuf[offset++] * kRawTick / kRcmmHdrSpaceTicks;

  uint16_t actualBits;
  for (actualBits = 0; actualBits < maxBitSize; actualBits += 2, offset++) {
    if (!match(results->rawbuf[offset++], kRcmmBitMarkTicks * m_tick,
               kUseDefTol, kMarkExcess)) {
        return false;
    }

    data <<= 2;
    if (match(results->rawbuf[offset], kRcmmBitSpace0Ticks * s_tick,
              kUseDefTol, kMarkExcess)) {
      data += 0;
    }
    else if (match(results->rawbuf[offset], kRcmmBitSpace1Ticks * s_tick,
                   kUseDefTol, kMarkExcess)) {
      data += 1;
    }
    else if (match(results->rawbuf[offset], kRcmmBitSpace2Ticks * s_tick,
                   kRcmmTolerance, kMarkExcess)) {
      data += 2;
    }
    else if (match(results->rawbuf[offset], kRcmmBitSpace3Ticks * s_tick,
                   kRcmmTolerance, kMarkExcess)) {
      data += 3;
    }
    else {
      return false;
    }
  }

  if (!match(results->rawbuf[offset++], kRcmmBitMarkTicks * m_tick,
             kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kRcmmMinGapTicks * s_tick,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  if (strict && actualBits != nbits) {
      return false;
  }

  results->value = data;
  results->decode_type = RCMM;
  results->bits = actualBits;
  results->address = 0;
  results->command = 0;
  return true;
}
