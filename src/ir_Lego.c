// Copyright 2019 David Conran

#include "ir_Lego.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kLegoPfBitMark           158
#define kLegoPfHdrSpace          1026
#define kLegoPfZeroSpace         263
#define kLegoPfOneSpace          553
#define kLegoPfMinCommandLength  16000u

void sendLegoPf(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat) {
  uint8_t channelid = ((data >> (nbits - 4)) & 0x3) + 1;

  if (repeat) {

    if (channelid < 4) {
      reset_ir_data_burst(sctx);
      add_ir_single_mark(sctx, 0, (uint16_t)((4 - channelid) * kLegoPfMinCommandLength));
      send_ir_burst(sctx);
    }

    uint16_t total = (repeat > 5) ? repeat : 5;
    for (uint16_t r = 0; r < total; r++) {
      uint32_t gap =
          ((r < 2) ? 5 : (6 + 2 * channelid)) * kLegoPfMinCommandLength;
      reset_ir_data_burst(sctx);
      sendGenericMT(sctx, kLegoPfBitMark, kLegoPfHdrSpace,
                    kLegoPfBitMark, kLegoPfOneSpace,
                    kLegoPfBitMark, kLegoPfZeroSpace,
                    kLegoPfBitMark, kLegoPfHdrSpace, gap,
                    data, nbits, 38, true, 0, 50);
      send_ir_burst(sctx);
    }
  } else {

    reset_ir_data_burst(sctx);
    sendGenericMT(sctx, kLegoPfBitMark, kLegoPfHdrSpace,
                  kLegoPfBitMark, kLegoPfOneSpace,
                  kLegoPfBitMark, kLegoPfZeroSpace,
                  kLegoPfBitMark, kLegoPfHdrSpace,
                  kLegoPfMinCommandLength * 5,
                  data, nbits, 38, true, 0, 50);
    send_ir_burst(sctx);
  }
}

bool decodeLegoPf(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (strict && nbits != kLegoPfBits) {
      return false;
  }

  uint64_t data = 0;

  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kLegoPfBitMark, kLegoPfHdrSpace,
                    kLegoPfBitMark, kLegoPfOneSpace,
                    kLegoPfBitMark, kLegoPfZeroSpace,
                    kLegoPfBitMark, kLegoPfMinCommandLength, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  if (strict) {

    uint16_t lrc_data = data;
    uint8_t lrc = 0xF;
    for (uint8_t i = 0; i < 4; i++) {
      lrc ^= (lrc_data & 0xF);
      lrc_data >>= 4;
    }
    if (lrc) {
        return false;
    }
  }

  results->decode_type = LEGOPF;
  results->bits = nbits;
  results->value = data;
  results->address = ((data >> (nbits - 4)) & 0x3) + 1;
  results->command = (data >> 4) & 0xFF;
  return true;
}
