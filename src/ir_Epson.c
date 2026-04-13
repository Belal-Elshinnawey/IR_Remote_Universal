// Copyright 2020 David Conran
#include "ir_Epson.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"

#define kEpsonTick               560
#define kEpsonHdrMark            (16 * kEpsonTick)
#define kEpsonHdrSpace           (8 * kEpsonTick)
#define kEpsonBitMark            (1 * kEpsonTick)
#define kEpsonOneSpace           (3 * kEpsonTick)
#define kEpsonZeroSpace          (1 * kEpsonTick)
#define kEpsonMinCommandLength   (193 * kEpsonTick)
#define kEpsonMinGap                                                  \
  (kEpsonMinCommandLength - (kEpsonHdrMark + kEpsonHdrSpace +         \
   kEpsonBits * (kEpsonBitMark + kEpsonOneSpace) + kEpsonBitMark))

void sendEpson(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kEpsonHdrMark, kEpsonHdrSpace,
                kEpsonBitMark, kEpsonOneSpace,
                kEpsonBitMark, kEpsonZeroSpace,
                kEpsonBitMark, kEpsonMinGap, kEpsonMinCommandLength,
                data, nbits, 38, true, 0, 33);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeEpson(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  const uint8_t kEpsonMinMesgsForDecode = 2;

  if (results->rawlen < kEpsonMinMesgsForDecode * (2 * nbits + kHeader +
                                                   kFooter) + offset - 1) {
    return false;
  }
  if (strict && nbits != kEpsonBits) {
      return false;
  }

  uint64_t data = 0;
  uint64_t first_data = 0;
  bool first = true;

  for (uint8_t i = 0; i < kEpsonMinMesgsForDecode; i++) {
    uint16_t delta = matchGeneric64(results->rawbuf + offset, &data,
                                    results->rawlen - offset, nbits,
                                    kEpsonHdrMark, kEpsonHdrSpace,
                                    kEpsonBitMark, kEpsonOneSpace,
                                    kEpsonBitMark, kEpsonZeroSpace,
                                    kEpsonBitMark, kEpsonMinGap, true,
                                    kUseDefTol, kMarkExcess, true);
    if (!delta) {
        return false;
    }
    offset += delta;
    if (first) {
      first_data = data;
    }
    else if (data != first_data) {
        return false;
    }
    first = false;
  }

  uint8_t command = (data & 0xFF00) >> 8;
  if ((command ^ 0xFF) != (data & 0xFF)) {
    if (strict) {
        return false;
    }
    command = 0;
  }

  results->bits = nbits;
  results->value = data;
  results->decode_type = EPSON;
  results->command = reverseBits(command, 8);
  uint8_t address = (data & 0xFF000000) >> 24;
  uint8_t address_inverted = (data & 0x00FF0000) >> 16;
  if (address == (address_inverted ^ 0xFF)) {
    results->address = reverseBits(address, 8);
  }
  else {
    results->address = reverseBits((data >> 16) & 0xFFFF, 16);
  }
  results->repeat = !first;
  return true;
}
