// Copyright 2022 benjy3gg
// Copyright 2022 David Conran (crankyoldgit)
#include "ir_ClimaButler.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kClimaButlerBitMark    511
#define kClimaButlerHdrMark    kClimaButlerBitMark
#define kClimaButlerHdrSpace   3492
#define kClimaButlerOneSpace   1540
#define kClimaButlerZeroSpace  548
#define kClimaButlerGap        kDefaultMessageGap
#define kClimaButlerFreq       38

void sendClimaButler(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kClimaButlerHdrMark, kClimaButlerHdrSpace,
                kClimaButlerBitMark, kClimaButlerOneSpace,
                kClimaButlerBitMark, kClimaButlerZeroSpace,
                kClimaButlerBitMark, kClimaButlerHdrSpace, 0,
                data, nbits, kClimaButlerFreq, true, 0, 50);
  add_ir_single_mark(sctx, kClimaButlerBitMark, kClimaButlerGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeClimaButler(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + 2 * kFooter - offset) {
      return false;
  }
  if (strict && nbits != kClimaButlerBits) {
      return false;
  }

  uint16_t used = matchGeneric64(results->rawbuf + offset, &(results->value),
                               results->rawlen - offset, nbits,
                               kClimaButlerHdrMark, kClimaButlerHdrSpace,
                               kClimaButlerBitMark, kClimaButlerOneSpace,
                               kClimaButlerBitMark, kClimaButlerZeroSpace,
                               kClimaButlerBitMark, kClimaButlerHdrSpace, false,
                               kUseDefTol, kMarkExcess, true);
  if (!used) {
      return false;
  }
  offset += used;
  if (!matchMark(results->rawbuf[offset++], kClimaButlerBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (results->rawlen <= offset &&
      !matchAtLeast(results->rawbuf[offset], kClimaButlerGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      return false;
  }

  results->decode_type = CLIMABUTLER;
  results->bits = nbits;
  results->command = 0;
  results->address = 0;
  return true;
}
