// Copyright 2009 Ken Shirriff
// Copyright 2017, 2019 David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Sharp.h"

#define kSharpTick           26
#define kSharpBitMarkTicks   10
#define kSharpBitMark        (kSharpBitMarkTicks * kSharpTick)
#define kSharpOneSpaceTicks  70
#define kSharpOneSpace       (kSharpOneSpaceTicks * kSharpTick)
#define kSharpZeroSpaceTicks 30
#define kSharpZeroSpace      (kSharpZeroSpaceTicks * kSharpTick)
#define kSharpGapTicks       1677
#define kSharpGap            (kSharpGapTicks * kSharpTick)

#define kSharpToggleMask                                              \
  (((uint64_t)1 << (kSharpBits - kSharpAddressBits)) - 1)
#define kSharpAddressMask    (((uint64_t)1 << kSharpAddressBits) - 1)
#define kSharpCommandMask    (((uint64_t)1 << kSharpCommandBits) - 1)

void sendSharpRaw(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  uint64_t tempdata = data;

  for (uint8_t n = 0; n < 2; n++) {
    sendGenericMT(sctx, 0, 0,
                kSharpBitMark, kSharpOneSpace, kSharpBitMark, kSharpZeroSpace,
                kSharpBitMark, kSharpGap, 0, tempdata, nbits, 38, true,
                0, 33);
    tempdata ^= kSharpToggleMask;
  }
  for (uint16_t i = 0; i <= repeat; i++) {
    send_ir_burst(sctx);
  }
}

uint32_t encodeSharp(const uint16_t address, const uint16_t command,
                     const uint16_t expansion, const uint16_t check,
                     const bool MSBfirst) {
  uint16_t tempaddress = GETBITS16(address, 0, kSharpAddressBits);
  uint16_t tempcommand = GETBITS16(command, 0, kSharpCommandBits);
  uint16_t tempexpansion = GETBITS16(expansion, 0, 1);
  uint16_t tempcheck = GETBITS16(check, 0, 1);

  if (!MSBfirst) {
    tempaddress = reverseBits(tempaddress, kSharpAddressBits);
    tempcommand = reverseBits(tempcommand, kSharpCommandBits);
  }
  return (tempaddress << (kSharpCommandBits + 2)) | (tempcommand << 2) |
         (tempexpansion << 1) | tempcheck;
}

void sendSharp(ir_send_ctx_t *sctx, const uint16_t address, const uint16_t command,
               const uint16_t nbits, const uint16_t repeat) {
  sendSharpRaw(sctx, encodeSharp(address, command, 1, 0, true), nbits, repeat);
}

bool decodeSharp(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict,
                 const bool expansion) {
  (void)expansion;
  if (results->rawlen <= 2 * nbits + kFooter - 1 + offset) {
    return false;
  }
  if (strict) {
    if (nbits != kSharpBits) {
        return false;
    }
  }

  uint64_t data = 0;

  uint16_t used = matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      0, 0,
                      kSharpBitMark, kSharpOneSpace,
                      kSharpBitMark, kSharpZeroSpace,
                      kSharpBitMark, kSharpGap, true, 35, kMarkExcess, true);
  if (!used) {
      return false;
  }

  if (strict) {
    if ((data & 0b10) >> 1 != expansion) {
        return false;
    }
    if (data & 0b1) {
        return false;
    }
  }

  results->decode_type = SHARP;
  results->bits = nbits;
  results->value = data;

  results->address = reverseBits(data, nbits) & kSharpAddressMask;
  results->command =
      reverseBits((data >> 2) & kSharpCommandMask, kSharpCommandBits);
  return true;
}
