// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_NEC.h"

#define kNecTick                560
#define kNecHdrMarkTicks        16
#define kNecHdrMark             (kNecHdrMarkTicks * kNecTick)
#define kNecHdrSpaceTicks       8
#define kNecHdrSpace            (kNecHdrSpaceTicks * kNecTick)
#define kNecBitMarkTicks        1
#define kNecBitMark             (kNecBitMarkTicks * kNecTick)
#define kNecOneSpaceTicks       3
#define kNecOneSpace            (kNecOneSpaceTicks * kNecTick)
#define kNecZeroSpaceTicks      1
#define kNecZeroSpace           (kNecZeroSpaceTicks * kNecTick)
#define kNecRptSpaceTicks       4
#define kNecRptSpace            (kNecRptSpaceTicks * kNecTick)
#define kNecRptLength           4
#define kNecMinCommandLengthTicks 193
#define kNecMinCommandLength    (kNecMinCommandLengthTicks * kNecTick)
#define kNecMinGap                                                          \
  (kNecMinCommandLength -                                                   \
   (kNecHdrMark + kNecHdrSpace +                                            \
    kNECBits * (kNecBitMark + kNecOneSpace) + kNecBitMark))

void sendNEC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kNecHdrMark, kNecHdrSpace, kNecBitMark, kNecOneSpace,
              kNecBitMark, kNecZeroSpace, kNecBitMark, kNecMinGap,
              kNecMinCommandLength, data, nbits, 38, true, 0,
              33);

  if (repeat) {
    sendGenericMT(sctx, kNecHdrMark, kNecRptSpace, 0, 0, 0, 0,
                kNecBitMark, kNecMinGap, kNecMinCommandLength, 0,
                0,
                38, true, repeat - 1,
                33);
  }

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint32_t encodeNEC(uint16_t address, uint16_t command) {
  command &= 0xFF;

  command = reverseBits(command, 8);
  command = (command << 8) + (command ^ 0xFF);
  if (address > 0xFF) {
    address = reverseBits(address, 16);
    return ((address << 16) + command);
  } else {
    address = reverseBits(address, 8);
    return (address << 24) + ((address ^ 0xFF) << 16) + command;
  }
}

bool decodeNEC(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict) {
  if (results->rawlen < kNecRptLength + offset - 1) {
    return false;
  }
  if (strict && nbits != kNECBits) {
    return false;
  }

  uint64_t data = 0;

  if (!matchMark(results->rawbuf[offset++], kNecHdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }

  if (matchSpace(results->rawbuf[offset], kNecRptSpace,
                 kUseDefTol, kMarkExcess) &&
      matchMark(results->rawbuf[offset + 1], kNecBitMark,
                kUseDefTol, kMarkExcess) &&
      (offset + 2 <= results->rawlen ||
       matchAtLeast(results->rawbuf[offset + 2], kNecMinGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs))) {
    results->value = kRepeat;
    results->decode_type = NEC;
    results->bits = 0;
    results->address = 0;
    results->command = 0;
    results->repeat = true;
    return true;
  }

  if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      0, kNecHdrSpace,
                      kNecBitMark, kNecOneSpace,
                      kNecBitMark, kNecZeroSpace,
                      kNecBitMark, kNecMinGap, true,
                      kUseDefTol, kMarkExcess, true)) {
      return false;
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
  results->decode_type = NEC;

  results->command = reverseBits(command, 8);

  uint8_t address = (data & 0xFF000000) >> 24;
  uint8_t address_inverted = (data & 0x00FF0000) >> 16;
  if (address == (address_inverted ^ 0xFF)) {
    results->address = reverseBits(address, 8);
  } else {
    results->address = reverseBits((data >> 16) & UINT16_MAX, 16);
  }
  return true;
}
