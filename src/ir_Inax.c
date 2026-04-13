// Copyright 2019 David Conran (crankyoldgit)
#include "ir_Inax.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kInaxHdrMark    9000
#define kInaxHdrSpace   4500
#define kInaxBitMark    560
#define kInaxOneSpace   1675
#define kInaxZeroSpace  kInaxBitMark
#define kInaxMinGap     40000

void sendInax(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kInaxHdrMark, kInaxHdrSpace,
                kInaxBitMark, kInaxOneSpace,
                kInaxBitMark, kInaxZeroSpace,
                kInaxBitMark, kInaxMinGap, 0,
                data, nbits, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeInax(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kInaxBits) {
      return false;
  }
  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kInaxHdrMark, kInaxHdrSpace,
                    kInaxBitMark, kInaxOneSpace,
                    kInaxBitMark, kInaxZeroSpace,
                    kInaxBitMark, kInaxMinGap, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }
  results->bits = nbits;
  results->value = data;
  results->decode_type = INAX;
  results->command = 0;
  results->address = 0;
  return true;
}
