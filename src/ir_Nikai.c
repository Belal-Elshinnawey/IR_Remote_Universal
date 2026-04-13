// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Nikai.h"

#define kNikaiTick           500
#define kNikaiHdrMarkTicks   8
#define kNikaiHdrMark        (kNikaiHdrMarkTicks * kNikaiTick)
#define kNikaiHdrSpaceTicks  8
#define kNikaiHdrSpace       (kNikaiHdrSpaceTicks * kNikaiTick)
#define kNikaiBitMarkTicks   1
#define kNikaiBitMark        (kNikaiBitMarkTicks * kNikaiTick)
#define kNikaiOneSpaceTicks  2
#define kNikaiOneSpace       (kNikaiOneSpaceTicks * kNikaiTick)
#define kNikaiZeroSpaceTicks 4
#define kNikaiZeroSpace      (kNikaiZeroSpaceTicks * kNikaiTick)
#define kNikaiMinGapTicks    17
#define kNikaiMinGap         (kNikaiMinGapTicks * kNikaiTick)

void sendNikai(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kNikaiHdrMark, kNikaiHdrSpace,
                kNikaiBitMark, kNikaiOneSpace,
                kNikaiBitMark, kNikaiZeroSpace,
                kNikaiBitMark, kNikaiMinGap, 0,
                data, nbits, 38, true, 0, 33);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeNikai(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (strict && nbits != kNikaiBits) {
      return false;
  }
  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kNikaiHdrMark, kNikaiHdrSpace,
                    kNikaiBitMark, kNikaiOneSpace,
                    kNikaiBitMark, kNikaiZeroSpace,
                    kNikaiBitMark, kNikaiMinGap, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }
  results->bits = nbits;
  results->value = data;
  results->decode_type = NIKAI;
  results->command = 0;
  results->address = 0;
  return true;
}
