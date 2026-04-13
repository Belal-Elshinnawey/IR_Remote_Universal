// Copyright 2018 David Conran

#include "ir_GICable.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kGicableHdrMark            9000
#define kGicableHdrSpace           4400
#define kGicableBitMark            550
#define kGicableOneSpace           4400
#define kGicableZeroSpace          2200
#define kGicableRptSpace           2200
#define kGicableMinCommandLength   99600u
#define kGicableMinGap                                                    \
  (kGicableMinCommandLength -                                             \
   (kGicableHdrMark + kGicableHdrSpace +                                  \
    kGicableBits * (kGicableBitMark + kGicableOneSpace) + kGicableBitMark))

void sendGICable(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kGicableHdrMark, kGicableHdrSpace,
              kGicableBitMark, kGicableOneSpace,
              kGicableBitMark, kGicableZeroSpace,
              kGicableBitMark, kGicableMinGap, kGicableMinCommandLength,
              data, nbits, 39, true, 0, 50);
  send_ir_burst(sctx);

  if (repeat == 0) {
      return;
  }

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kGicableHdrMark, kGicableRptSpace,
              0, 0, 0, 0,
              kGicableBitMark, kGicableMinGap, kGicableMinCommandLength,
              0, 0, 39, true, 0, 50);
  for (uint16_t r = 0; r < repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeGICable(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (strict && nbits != kGicableBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kGicableHdrMark, kGicableHdrSpace,
                    kGicableBitMark, kGicableOneSpace,
                    kGicableBitMark, kGicableZeroSpace,
                    kGicableBitMark, kGicableMinGap, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->bits = nbits;
  results->value = data;
  results->decode_type = GICABLE;
  results->command = 0;
  results->address = 0;
  return true;
}
