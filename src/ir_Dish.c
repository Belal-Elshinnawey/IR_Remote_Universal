// Copyright Todd Treece
// Copyright 2017 David Conran
#include "ir_Dish.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kDishTick           100
#define kDishHdrMarkTicks   4
#define kDishHdrMark        (kDishHdrMarkTicks * kDishTick)
#define kDishHdrSpaceTicks  61
#define kDishHdrSpace       (kDishHdrSpaceTicks * kDishTick)
#define kDishBitMarkTicks   4
#define kDishBitMark        (kDishBitMarkTicks * kDishTick)
#define kDishOneSpaceTicks  17
#define kDishOneSpace       (kDishOneSpaceTicks * kDishTick)
#define kDishZeroSpaceTicks 28
#define kDishZeroSpace      (kDishZeroSpaceTicks * kDishTick)
#define kDishRptSpaceTicks  kDishHdrSpaceTicks
#define kDishRptSpace       (kDishRptSpaceTicks * kDishTick)

void sendDISH(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kDishHdrMark, kDishHdrSpace,
              kDishBitMark, kDishOneSpace, kDishBitMark, kDishZeroSpace,
              kDishBitMark, kDishRptSpace, 0, data, nbits, 57600, true, 0, 50);
  send_ir_burst(sctx);

  if (repeat == 0) {
      return;
  }

  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, 0, 0,
              kDishBitMark, kDishOneSpace, kDishBitMark, kDishZeroSpace,
              kDishBitMark, kDishRptSpace, 0, data, nbits, 57600, true, 0, 50);
  for (uint16_t r = 0; r < repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeDISH(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kDishBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kDishHdrMark, kDishHdrSpace,
                    kDishBitMark, kDishOneSpace,
                    kDishBitMark, kDishZeroSpace,
                    kDishBitMark,
                    strict ? kDishRptSpace : 0, false,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  results->decode_type = DISH;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}
