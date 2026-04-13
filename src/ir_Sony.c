// Copyright 2009 Ken Shirriff
// Copyright 2016 marcosamarinho
// Copyright 2017,2020 David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Sony.h"

#define kSonyTick           200
#define kSonyHdrMarkTicks   12
#define kSonyHdrMark        (kSonyHdrMarkTicks * kSonyTick)
#define kSonySpaceTicks     3
#define kSonySpace          (kSonySpaceTicks * kSonyTick)
#define kSonyOneMarkTicks   6
#define kSonyOneMark        (kSonyOneMarkTicks * kSonyTick)
#define kSonyZeroMarkTicks  3
#define kSonyZeroMark       (kSonyZeroMarkTicks * kSonyTick)
#define kSonyRptLengthTicks 225
#define kSonyRptLength      (kSonyRptLengthTicks * kSonyTick)
#define kSonyMinGapTicks    50
#define kSonyMinGap         (kSonyMinGapTicks * kSonyTick)
#define kSonyStdFreq        40000
#define kSonyAltFreq        38000

void _sendSony(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                      const uint16_t repeat, const uint16_t freq) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kSonyHdrMark, kSonySpace, kSonyOneMark, kSonySpace,
              kSonyZeroMark, kSonySpace,
              0,
              kSonyMinGap, kSonyRptLength, data, nbits, freq, true, repeat, 33);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendSony(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
              const uint16_t repeat) {
  _sendSony(sctx, data, nbits, repeat, kSonyStdFreq);
}

void sendSony38(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat) {
  _sendSony(sctx, data, nbits, repeat, kSonyAltFreq);
}

uint32_t encodeSony(const uint16_t nbits, const uint16_t command,
                    const uint16_t address, const uint16_t extended) {
  uint32_t result = 0;
  switch (nbits) {
    case 12:
      result = address & 0x1F;
      break;
    case 15:
      result = address & 0xFF;
      break;
    case 20:
      result = address & 0x1F;
      result |= (extended & 0xFF) << 5;
      break;
    default:
      return 0;
  }
  result = (result << 7) | (command & 0x7F);
  return reverseBits(result, nbits);
}

bool decodeSony(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader - 1 + offset) {
    return false;
  }

  if (strict) {
    switch (nbits) {
      case 12:
      case 15:
      case 20:
        break;
      default:
        return false;
    }
  }

  uint64_t data = 0;
  uint16_t actualBits;

  if (!matchMark(results->rawbuf[offset], kSonyHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }

  uint32_t tick = results->rawbuf[offset++] * kRawTick / kSonyHdrMarkTicks;

  for (actualBits = 0; offset < results->rawlen - 1; actualBits++, offset++) {
    if (matchAtLeast(results->rawbuf[offset], kSonyMinGapTicks * tick,
                     kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
      break;
    }
    if (!matchSpace(results->rawbuf[offset++], kSonySpaceTicks * tick,
                    kUseDefTol, kMarkExcess)) {
      return false;
    }
    if (matchMark(results->rawbuf[offset], kSonyOneMarkTicks * tick,
                  kUseDefTol, kMarkExcess)) {
      data = (data << 1) | 1;
    }
    else if (matchMark(results->rawbuf[offset], kSonyZeroMarkTicks * tick,
                       kUseDefTol, kMarkExcess)) {
      data <<= 1;
    }
    else {
      return false;
    }
  }

  if (strict && actualBits != nbits) {
    return false;
  }

  results->bits = actualBits;
  results->value = data;
  results->decode_type = SONY;

  data = reverseBits(data, actualBits);

  switch (actualBits) {
    case 12:
    case 15:
      results->command = data & 0x7F;
      results->address = data >> 7;
      break;
    case 20:
      results->command = (data & 0x7F) + ((data >> 12) << 7);
      results->address = (data >> 7) & 0x1F;
      break;
    default:
      results->address = 0;
      results->command = 0;
  }
  return true;
}
