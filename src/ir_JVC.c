// Copyright 2015 Kristian Lauszus
// Copyright 2017 David Conran

#include "ir_JVC.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kJvcTick           75
#define kJvcHdrMarkTicks   112
#define kJvcHdrMark        (kJvcHdrMarkTicks * kJvcTick)
#define kJvcHdrSpaceTicks  56
#define kJvcHdrSpace       (kJvcHdrSpaceTicks * kJvcTick)
#define kJvcBitMarkTicks   7
#define kJvcBitMark        (kJvcBitMarkTicks * kJvcTick)
#define kJvcOneSpaceTicks  23
#define kJvcOneSpace       (kJvcOneSpaceTicks * kJvcTick)
#define kJvcZeroSpaceTicks 7
#define kJvcZeroSpace      (kJvcZeroSpaceTicks * kJvcTick)
#define kJvcRptLengthTicks 800
#define kJvcRptLength      (kJvcRptLengthTicks * kJvcTick)
#define kJvcMinGapTicks                                                 \
  (kJvcRptLengthTicks -                                                 \
   (kJvcHdrMarkTicks + kJvcHdrSpaceTicks +                              \
    kJvcBits * (kJvcBitMarkTicks + kJvcOneSpaceTicks) + kJvcBitMarkTicks))
#define kJvcMinGap         (kJvcMinGapTicks * kJvcTick)

void sendJVC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kJvcHdrMark, kJvcHdrSpace, kJvcBitMark, kJvcOneSpace,
              kJvcBitMark, kJvcZeroSpace, kJvcBitMark, kJvcMinGap,
              kJvcRptLength, data, nbits, 38, true, 0, 33);
  send_ir_burst(sctx);

  if (repeat == 0) {
      return;
  }

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, 0, 0, kJvcBitMark, kJvcOneSpace, kJvcBitMark, kJvcZeroSpace,
              kJvcBitMark, kJvcMinGap, kJvcRptLength, data, nbits, 38, true,
              0, 33);
  for (uint16_t i = 0; i < repeat; i++) {
    send_ir_burst(sctx);
  }
}

uint16_t encodeJVC(uint8_t address, uint8_t command) {
  return reverseBits((command << 8) | address, 16);
}

bool decodeJVC(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict) {
  if (strict && nbits != kJvcBits) {
    return false;
  }
  if (results->rawlen <= 2 * nbits + kFooter - 1 + offset) {
    return false;
  }

  uint64_t data = 0;
  bool isRepeat = true;

  if (matchMark(results->rawbuf[offset], kJvcHdrMark,
                kUseDefTol, kMarkExcess)) {
    isRepeat = false;
    offset++;
    if (results->rawlen < 2 * nbits + 4) {
      return false;
    }
    if (!matchSpace(results->rawbuf[offset++], kJvcHdrSpace,
                    kUseDefTol, kMarkExcess)) {
        return false;
    }
  }

  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    0, 0,
                    kJvcBitMark, kJvcOneSpace,
                    kJvcBitMark, kJvcZeroSpace,
                    kJvcBitMark, kJvcMinGap, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->decode_type = JVC;
  results->bits = nbits;
  results->value = data;

  results->address = reverseBits(data >> 8, 8);
  results->command = reverseBits(data & 0xFF, 8);
  results->repeat = isRepeat;
  return true;
}
