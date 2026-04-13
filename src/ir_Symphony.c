// Copyright 2020 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Symphony.h"

#define kSymphonyZeroMark   400
#define kSymphonyZeroSpace  1250
#define kSymphonyOneMark    kSymphonyZeroSpace
#define kSymphonyOneSpace   kSymphonyZeroMark
#define kSymphonyFooterGap  (4 * (kSymphonyZeroMark + kSymphonyZeroSpace))

void sendSymphony(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, 0, 0,
                kSymphonyOneMark, kSymphonyOneSpace,
                kSymphonyZeroMark, kSymphonyZeroSpace,
                0, kSymphonyFooterGap, 0,
                data, nbits, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeSymphony(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  uint64_t data = 0;

  if (results->rawlen < 2 * nbits + offset - 1) {
      return false;
  }
  if (strict && nbits != kSymphonyBits) {
      return false;
  }

  if (!matchGenericConstBitTime(results->rawbuf + offset, &data,
                                results->rawlen - offset, nbits,
                                0, 0,
                                kSymphonyOneMark, kSymphonyZeroMark,
                                0, kSymphonyFooterGap, true,
                                kUseDefTol, 0, true)) {
      return false;
  }

  results->value = data;
  results->decode_type = SYMPHONY;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}
