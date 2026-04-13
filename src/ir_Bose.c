// Copyright 2021 parsnip42
// Copyright 2021 David Conran
#include "ir_Bose.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kBoseHdrMark    1100
#define kBoseHdrSpace   1350
#define kBoseBitMark    555
#define kBoseOneSpace   1435
#define kBoseZeroSpace  500
#define kBoseGap        kDefaultMessageGap
#define kBoseFreq       38

void sendBose(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kBoseHdrMark, kBoseHdrSpace,
                kBoseBitMark, kBoseOneSpace,
                kBoseBitMark, kBoseZeroSpace,
                kBoseBitMark, kBoseGap, 0,
                data, nbits, kBoseFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeBose(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kBoseBits) {
      return false;
  }
  if (!matchGeneric64(results->rawbuf + offset, &(results->value),
                    results->rawlen - offset, nbits,
                    kBoseHdrMark, kBoseHdrSpace,
                    kBoseBitMark, kBoseOneSpace,
                    kBoseBitMark, kBoseZeroSpace,
                    kBoseBitMark, kBoseGap, true,
                    kUseDefTol, 0, false)) {
      return false;
  }
  results->decode_type = BOSE;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  return true;
}
