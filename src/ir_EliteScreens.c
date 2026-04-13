// Copyright 2020 David Conran
#include "ir_EliteScreens.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kEliteScreensOne   470
#define kEliteScreensZero  1214
#define kEliteScreensGap   29200

void sendElitescreens(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, 0, 0,
                kEliteScreensOne, kEliteScreensZero,
                kEliteScreensZero, kEliteScreensOne,
                0, kEliteScreensGap, 0,
                data, nbits, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeElitescreens(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict) {
  if (strict && nbits != kEliteScreensBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGenericConstBitTime(results->rawbuf + offset, &data,
                                results->rawlen - offset, nbits,
                                0, 0,
                                kEliteScreensOne, kEliteScreensZero,
                                0, kEliteScreensGap, true,
                                kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->decode_type = ELITESCREENS;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  results->repeat = false;
  return true;
}
