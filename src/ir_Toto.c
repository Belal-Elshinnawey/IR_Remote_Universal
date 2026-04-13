// Copyright 2022 David Conran (crankyoldgit)
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Toto.h"

#define kTotoHdrMark      6197
#define kTotoHdrSpace     2754
#define kTotoBitMark       600
#define kTotoOneSpace     1634
#define kTotoZeroSpace     516
#define kTotoGap          38000
#define kTotoSpecialGap   42482
#define kTotoPrefix       0x0802
#define kTotoPrefixBits   15

void sendToto(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
              const uint16_t repeat) {
  if (nbits <= kTotoShortBits) {
    const uint64_t payload = (data << kTotoPrefixBits) | kTotoPrefix;
    const uint16_t total_bits = nbits + kTotoPrefixBits;
    reset_ir_data_burst(sctx);
    sendGenericMT(sctx, kTotoHdrMark, kTotoHdrSpace,
                  kTotoBitMark, kTotoOneSpace,
                  kTotoBitMark, kTotoZeroSpace,
                  kTotoBitMark, kTotoGap, 0,
                  payload, total_bits, 38, false, 0, 50);
    for (uint16_t r = 0; r <= repeat; r++) {
      send_ir_burst(sctx);
    }
  } else {

    sendToto(sctx, data >> kTotoShortBits, nbits - kTotoShortBits, repeat + 1);
    sendToto(sctx, GETBITS64(data, 0, kTotoShortBits), kTotoShortBits, repeat + 1);
  }
}

bool decodeToto(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kTotoShortBits && nbits != kTotoLongBits) {
      return false;
  }

  const uint16_t repeats = (nbits > kTotoShortBits) ? kTotoDefaultRepeat + 1
                                                    : kTotoDefaultRepeat;
  const uint16_t ksections = (nbits > kTotoShortBits) ? 2 : 1;
  const uint16_t ksection_bits = nbits / ksections;

  if (results->rawlen < (2 * (nbits + kTotoPrefixBits) + kHeader + kFooter) *
                        (repeats + 1) - 1 + offset) {
    return false;
  }

  uint16_t used = 0;

  for (uint16_t section = 1; section <= ksections; section++) {
    results->value <<= ksection_bits;
    uint64_t data = 0;
    uint64_t repeat_data = 0;
    for (uint16_t r = 0; r <= repeats; r++) {
      uint64_t prefix = 0;

      used = matchGeneric64(results->rawbuf + offset, &prefix,
                            results->rawlen - offset, kTotoPrefixBits,
                            kTotoHdrMark, kTotoHdrSpace,
                            kTotoBitMark, kTotoOneSpace,
                            kTotoBitMark, kTotoZeroSpace,
                            0, 0, false,
                            kUseDefTol, kMarkExcess, false);
      if (!used) {
          return false;
      }
      offset += used;
      if (strict && (prefix != kTotoPrefix)) {
          return false;
      }

      used = matchGeneric64(results->rawbuf + offset, &data,
                            results->rawlen - offset, ksection_bits,
                            0, 0,
                            kTotoBitMark, kTotoOneSpace,
                            kTotoBitMark, kTotoZeroSpace,
                            kTotoBitMark, kTotoGap, true,
                            kUseDefTol, kMarkExcess, false);
      if (!used) {
          return false;
      }
      offset += used;
      if (strict) {
        if (r && data != repeat_data) {
            return false;
        }
        uint8_t result = 0;
        uint64_t check = data;
        uint16_t bits = 0;
        while (bits < ksection_bits) {
          result ^= (check & 0xFF);
          bits += 8;
          check >>= 8;
        }
        if (result) {
            return false;
        }
      }
      repeat_data = data;
    }
    results->value |= data;
  }

  results->bits = nbits;
  results->decode_type = TOTO;
  results->command = GETBITS64(results->value, 0, ksection_bits - 8);
  results->address = GETBITS64(results->value, ksection_bits,
                               ksection_bits - 8);
  return true;
}
