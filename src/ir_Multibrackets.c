// Copyright 2020 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Multibrackets.h"

#define kMultibracketsTick         5000
#define kMultibracketsHdrMark      (3 * kMultibracketsTick)
#define kMultibracketsFooterSpace  (6 * kMultibracketsTick)
#define kMultibracketsTolerance    5
#define kMultibracketsFreq         38

void sendMultibrackets(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);

  uint16_t bits = nbits;

  uint32_t accum_mark = kMultibracketsHdrMark;
  uint32_t accum_space = 0;
  bool in_mark = true;

  while (bits > sizeof(data) * 8) {
    if (in_mark) {
      add_ir_single_mark(sctx, (uint16_t)accum_mark, 0);
      accum_mark = 0;
      accum_space = kMultibracketsTick;
      in_mark = false;
    } else {
      accum_space += kMultibracketsTick;
    }
    bits--;
  }

  for (int16_t i = bits - 1; i >= 0; i--) {
    bool bit = (data >> i) & 1ULL;
    if (bit) {
      if (in_mark) {
        accum_mark += kMultibracketsTick;
      } else {
        add_ir_single_mark(sctx, 0, (uint16_t)accum_space);
        accum_space = 0;
        accum_mark = kMultibracketsTick;
        in_mark = true;
      }
    } else {
      if (!in_mark) {
        accum_space += kMultibracketsTick;
      } else {
        add_ir_single_mark(sctx, (uint16_t)accum_mark, 0);
        accum_mark = 0;
        accum_space = kMultibracketsTick;
        in_mark = false;
      }
    }
  }

  if (in_mark) {
    add_ir_single_mark(sctx, (uint16_t)accum_mark, kMultibracketsFooterSpace);
  } else {
    accum_space += kMultibracketsFooterSpace;
    add_ir_single_mark(sctx, 0, (uint16_t)accum_space);
  }

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMultibrackets(decode_results *results, uint16_t offset,
                         const uint16_t nbits, const bool strict) {
  if (strict && nbits != kMultibracketsBits) {
      return false;
  }
  if (results->rawlen < offset) {
      return false;
  }

  int32_t remaining = *(results->rawbuf + offset);
  if (!matchAtLeast(remaining, kMultibracketsHdrMark,
                    kMultibracketsTolerance, 0, kDefaultTimeoutUs)) {
    return false;
  }
  remaining -= (kMultibracketsHdrMark / kRawTick);

  bool bit = true;
  uint16_t bitsSoFar = 0;
  uint64_t data = 0;
  while (offset <= results->rawlen && bitsSoFar < nbits) {
    if (remaining <= 0) {
      bit = !bit;
      offset++;
      if (offset <= results->rawlen) {
          remaining = *(results->rawbuf + offset);
      }
    } else {
      if (matchAtLeast(remaining, kMultibracketsTick,
                       kMultibracketsTolerance, 0, kDefaultTimeoutUs)) {
        data <<= 1;
        data += bit;
        bitsSoFar++;
      }
      remaining -= (kMultibracketsTick / kRawTick);
    }
  }

  if (bitsSoFar != nbits) {
      return false;
  }

  if (results->rawlen <= offset && !matchAtLeast(*(results->rawbuf + offset),
                                                 kMultibracketsFooterSpace,
                                                 kMultibracketsTolerance, 0,
                                                 kDefaultTimeoutUs)) {
    return false;
  }

  results->decode_type = MULTIBRACKETS;
  results->value = data;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}
