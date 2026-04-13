// Copyright 2018 David Conran
#include "ir_Lutron.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kLutronTick   2288
#define kLutronGap    150000
#define kLutronDelta  400

void sendLutron(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {

  reset_ir_data_burst(sctx);

  uint32_t accum_mark = kLutronTick;
  uint32_t accum_space = 0;
  bool in_mark = true;

  for (int16_t i = nbits - 1; i >= 0; i--) {
    bool bit = (data >> i) & 1ULL;
    if (bit) {
      if (in_mark) {
        accum_mark += kLutronTick;
      } else {

        add_ir_single_mark(sctx, 0, (uint16_t)accum_space);
        accum_space = 0;
        accum_mark = kLutronTick;
        in_mark = true;
      }
    } else {
      if (!in_mark) {
        accum_space += kLutronTick;
      } else {

        add_ir_single_mark(sctx, (uint16_t)accum_mark, 0);
        accum_mark = 0;
        accum_space = kLutronTick;
        in_mark = false;
      }
    }
  }

  if (in_mark) {
    add_ir_single_mark(sctx, (uint16_t)accum_mark, 0);
  } else {
    add_ir_single_mark(sctx, 0, (uint16_t)accum_space);
  }
  add_ir_single_mark(sctx, 0, kLutronGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeLutron(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (strict && nbits != kLutronBits) {
      return false;
  }

  uint64_t data = 0;
  int16_t bitsSoFar = -1;

  if (nbits > sizeof(data) * 8) {
      return false;
  }
  for (; bitsSoFar < (int16_t)nbits && offset < results->rawlen; offset++) {
    uint16_t entry = results->rawbuf[offset];
    if (!matchAtLeast(entry, kLutronTick, 0, kLutronDelta, kDefaultTimeoutUs)) {
        return false;
    }
    while (entry != 0 && matchAtLeast(entry, kLutronTick, 0, kLutronDelta, kDefaultTimeoutUs)) {
      bitsSoFar++;
      if (offset % 2) {
        data = (data << 1) + 1;
      } else {
        data <<= 1;
        if (bitsSoFar == (int16_t)nbits &&
            matchAtLeast(entry, kLutronGap, kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
          break;
        }
      }
      uint16_t bit_ticks = (uint16_t)(kLutronTick / kRawTick);
      if (entry > bit_ticks) {
          entry = entry - bit_ticks;
      }
      else {
          entry = 0;
      }
    }
    if ((offset % 2) &&
        !match(entry, kLutronDelta, 0, kLutronDelta)) {
      return false;
    }
    if ((offset % 2) == 0 && offset <= (uint16_t)(results->rawlen - 1) &&
        !matchAtLeast(entry, kLutronDelta, 0, kLutronDelta, kDefaultTimeoutUs)) {
      return false;
    }
  }

  if (bitsSoFar > (int16_t)nbits || bitsSoFar < 0) {
      return false;
  }
  if (bitsSoFar < (int16_t)nbits) {
      data <<= (nbits - bitsSoFar);
  }

  results->decode_type = LUTRON;
  results->bits = bitsSoFar;
  results->value = data ^ (1ULL << nbits);
  results->address = 0;
  results->command = 0;
  return true;
}
