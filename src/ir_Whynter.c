// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Whynter.h"

#define kWhynterTick                  50
#define kWhynterHdrMarkTicks          57
#define kWhynterHdrMark               (kWhynterHdrMarkTicks * kWhynterTick)
#define kWhynterHdrSpaceTicks         57
#define kWhynterHdrSpace              (kWhynterHdrSpaceTicks * kWhynterTick)
#define kWhynterBitMarkTicks          15
#define kWhynterBitMark               (kWhynterBitMarkTicks * kWhynterTick)
#define kWhynterOneSpaceTicks         43
#define kWhynterOneSpace              (kWhynterOneSpaceTicks * kWhynterTick)
#define kWhynterZeroSpaceTicks        15
#define kWhynterZeroSpace             (kWhynterZeroSpaceTicks * kWhynterTick)
#define kWhynterMinCommandLengthTicks 2160u
#define kWhynterMinCommandLength      (kWhynterMinCommandLengthTicks * kWhynterTick)
#define kWhynterMinGapTicks                                              \
  (kWhynterMinCommandLengthTicks -                                       \
   (2 * (kWhynterBitMarkTicks + kWhynterZeroSpaceTicks) +                \
    kWhynterBits * (kWhynterBitMarkTicks + kWhynterOneSpaceTicks)))
#define kWhynterMinGap                (kWhynterMinGapTicks * kWhynterTick)

void sendWhynter(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat) {
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kWhynterBitMark, kWhynterZeroSpace);
  sendGenericMT(sctx,
      kWhynterHdrMark, kWhynterHdrSpace, kWhynterBitMark, kWhynterOneSpace,
      kWhynterBitMark, kWhynterZeroSpace, kWhynterBitMark, kWhynterMinGap,
      kWhynterMinCommandLength - (kWhynterBitMark + kWhynterZeroSpace), data,
      nbits, 38, true, 0, 50);
  for (uint16_t i = 0; i <= repeat; i++) {
    send_ir_burst(sctx);
  }
}

bool decodeWhynter(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (results->rawlen <= 2 * nbits + 2 * kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kWhynterBits) {
      return false;
  }

  uint64_t data = 0;

  if (!matchMark(results->rawbuf[offset++], kWhynterBitMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kWhynterZeroSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kWhynterHdrMark, kWhynterHdrSpace,
                    kWhynterBitMark, kWhynterOneSpace,
                    kWhynterBitMark, kWhynterZeroSpace,
                    kWhynterBitMark, kWhynterMinGap, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->decode_type = WHYNTER;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}
