// Copyright 2021 David Conran
#include "ir_Arris.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"

#define kArrisOverhead          2
#define kArrisHalfClockPeriod   320
#define kArrisHdrMark           (8 * kArrisHalfClockPeriod)
#define kArrisHdrSpace          (6 * kArrisHalfClockPeriod)
#define kArrisGapSpace          (102144 - ((8 + 6 + kArrisBits * 2) * \
                                           kArrisHalfClockPeriod))
#define kArrisReleaseToggle     0x800008
#define kArrisChecksumSize      4
#define kArrisCommandSize       19
#define kArrisReleaseBit        (kArrisChecksumSize + kArrisCommandSize)

void sendArris(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
               const uint16_t repeat) {
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kArrisHdrMark, kArrisHdrSpace);

  sendManchester(sctx, kArrisHalfClockPeriod * 2, 0, kArrisHalfClockPeriod,
                 0, kArrisGapSpace, data, nbits, 38, true, 0, 50, true);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint32_t toggleArrisRelease(const uint32_t data) {
  return data ^ kArrisReleaseToggle;
}

uint32_t encodeArris(const uint32_t command, const bool release) {
  uint32_t result = 0x10000000;
  setBits32(&result, kArrisChecksumSize, kArrisCommandSize, command);
  setBit32PTR(&result, kArrisReleaseBit, release);
  return result + sumNibbles64(result, 8, 0, false);
}

bool decodeArris(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  if (results->rawlen < nbits + kArrisOverhead - offset) {
      return false;
  }
  if (strict && nbits != kArrisBits) {
      return false;
  }

  if (!matchMark(results->rawbuf[offset++], kArrisHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kArrisHdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  uint64_t data = 0;
  if (!matchManchester(results->rawbuf + offset, &data,
                       results->rawlen - offset, nbits,
                       kArrisHalfClockPeriod * 2, 0,
                       kArrisHalfClockPeriod, 0, 0,
                       false, kUseDefTol, kMarkExcess, true, true)) {
    return false;
  }

  if (strict) {
    if (GETBITS64(data, 0, kArrisChecksumSize) !=
        sumNibbles64(data >> kArrisChecksumSize, 8, 0, false)) {
  }
      return false;
    }

  results->decode_type = ARRIS;
  results->bits = nbits;
  results->value = data;
  results->address = (bool)GETBIT64(data, kArrisReleaseBit);
  results->command = GETBITS64(data, kArrisChecksumSize, kArrisCommandSize);
  return true;
}
