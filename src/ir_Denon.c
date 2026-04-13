// Copyright 2016 Massimiliano Pinto
// Copyright 2017 David Conran
#include "ir_Denon.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kDenonTick                  263
#define kDenonHdrMarkTicks          1
#define kDenonHdrMark               (kDenonHdrMarkTicks * kDenonTick)
#define kDenonHdrSpaceTicks         3
#define kDenonHdrSpace              (kDenonHdrSpaceTicks * kDenonTick)
#define kDenonBitMarkTicks          1
#define kDenonBitMark               (kDenonBitMarkTicks * kDenonTick)
#define kDenonOneSpaceTicks         7
#define kDenonOneSpace              (kDenonOneSpaceTicks * kDenonTick)
#define kDenonZeroSpaceTicks        3
#define kDenonZeroSpace             (kDenonZeroSpaceTicks * kDenonTick)
#define kDenonMinCommandLengthTicks 510
#define kDenonMinGapTicks                                             \
  (kDenonMinCommandLengthTicks -                                      \
   (kDenonHdrMarkTicks + kDenonHdrSpaceTicks +                        \
    kDenonBits * (kDenonBitMarkTicks + kDenonOneSpaceTicks) +         \
    kDenonBitMarkTicks))
#define kDenonMinGap                (kDenonMinGapTicks * kDenonTick)
#define kDenonManufacturer          ((uint64_t)0x2A4CULL)

void sendDenon(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (nbits >= kPanasonicBits) {
    sendPanasonic64(sctx, data, nbits, repeat);
  }
  else if (nbits == kDenonLegacyBits) {
    sendSharpRaw(sctx, data & (~0x2000ULL), nbits + 1, repeat);
  }
  else {
    sendSharpRaw(sctx, data, nbits, repeat);
  }
}

bool decodeDenon(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (strict) {
    switch (nbits) {
      case kDenonBits:
      case kDenon48Bits:
      case kDenonLegacyBits:
        break;
      default:
        return false;
    }
  }

  if (!decodeSharp(results, offset, nbits, true, false) &&
      !decodePanasonic(results, offset, nbits, true, kDenonManufacturer)) {
    
    if (strict && nbits != kDenonLegacyBits) {
        return false;
    }

    uint64_t data = 0;
    if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      kDenonHdrMark, kDenonHdrSpace,
                      kDenonBitMark, kDenonOneSpace,
                      kDenonBitMark, kDenonZeroSpace,
                      kDenonBitMark, 0, false,
                      kUseDefTol, kMarkExcess, true)) {
        return false;
    }

    results->bits = nbits;
    results->value = data;
    results->address = 0;
    results->command = 0;
  }

  if (strict && nbits != results->bits) {
      return false;
  }

  results->decode_type = DENON;
  return true;
}
