// Copyright 2020 Christian Nilsson (nikize)
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Zepeal.h"

#define kZepealHdrMark    2330
#define kZepealHdrSpace   3380
#define kZepealOneMark    1300
#define kZepealZeroMark   420
#define kZepealOneSpace   kZepealZeroMark
#define kZepealZeroSpace  kZepealOneMark
#define kZepealFooterMark 420
#define kZepealGap        6750
#define kZepealTolerance  40
#define kZepealSignature  0x6C

void sendZepeal(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kZepealHdrMark, kZepealHdrSpace,
                kZepealOneMark, kZepealOneSpace,
                kZepealZeroMark, kZepealZeroSpace,
                kZepealFooterMark, kZepealGap, 0,
                data, nbits, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeZepeal(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kZepealBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kZepealHdrMark, kZepealHdrSpace,
                    kZepealOneMark, kZepealOneSpace,
                    kZepealZeroMark, kZepealZeroSpace,
                    kZepealFooterMark, kZepealGap, true,
                    kZepealTolerance, kMarkExcess, true)) {
      return false;
  }
  if (strict && (data >> 8) != kZepealSignature) {
      return false;
  }

  results->value = data;
  results->decode_type = ZEPEAL;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}
