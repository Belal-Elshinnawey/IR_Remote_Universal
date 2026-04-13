// Copyright 2021 David Conran (crankyoldgit)
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Teknopoint.h"

#define kTeknopointHdrMark    3600
#define kTeknopointBitMark     477
#define kTeknopointHdrSpace   1600
#define kTeknopointOneSpace   1200
#define kTeknopointZeroSpace   530
#define kTeknopointFreq        38
#define kTeknopointExtraTol    10

void sendTeknopoint(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kTeknopointHdrMark, kTeknopointHdrSpace,
               kTeknopointBitMark, kTeknopointOneSpace,
               kTeknopointBitMark, kTeknopointZeroSpace,
               kTeknopointBitMark, kDefaultMessageGap,
               data, nbytes, kTeknopointFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeTeknopoint(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - 1 - offset) {
      return false;
  }
  if (strict && nbits != kTeknopointBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kTeknopointHdrMark, kTeknopointHdrSpace,
                     kTeknopointBitMark, kTeknopointOneSpace,
                     kTeknopointBitMark, kTeknopointZeroSpace,
                     kTeknopointBitMark, kDefaultMessageGap, true,
                     kTolerance + kTeknopointExtraTol, kMarkExcess, false)) {
    return false;
  }

  if (strict) {
    if (sumBytes8(results->state, kTeknopointStateLength - 1, 0) !=
        results->state[kTeknopointStateLength - 1]) {
        return false;
    }
  }

  results->decode_type = TEKNOPOINT;
  results->bits = nbits;
  return true;
}
