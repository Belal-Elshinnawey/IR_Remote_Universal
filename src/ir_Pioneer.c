// Copyright 2009 Ken Shirriff
// Copyright 2017, 2018 David Conran
// Copyright 2018 Kamil Palczewski
// Copyright 2019 s-hadinger

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Pioneer.h"

#define kPioneerTick             534
#define kPioneerHdrMark          8506
#define kPioneerHdrSpace         4191
#define kPioneerBitMark          568
#define kPioneerOneSpace         1542
#define kPioneerZeroSpace        487
#define kPioneerMinCommandLength 84906u
#define kPioneerMinGap           25181u

void sendPioneer(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat) {
  if (nbits > sizeof(data) * 8) {
      return;
  }
  reset_ir_data_burst(sctx);
  if (nbits > 32) {
    sendGenericMT(sctx, kPioneerHdrMark, kPioneerHdrSpace,
                kPioneerBitMark, kPioneerOneSpace,
                kPioneerBitMark, kPioneerZeroSpace,
                kPioneerBitMark, kPioneerMinGap,
                kPioneerMinCommandLength,
                data >> 32, nbits - 32, 40, true, 0, 33);
  }
  sendGenericMT(sctx, kPioneerHdrMark, kPioneerHdrSpace,
              kPioneerBitMark, kPioneerOneSpace,
              kPioneerBitMark, kPioneerZeroSpace,
              kPioneerBitMark, kPioneerMinGap,
              kPioneerMinCommandLength,
              data, nbits > 32 ? 32 : nbits, 40, true, 0, 33);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint64_t encodePioneer(const uint16_t address, const uint16_t command) {
  return (((uint64_t)encodeNEC(address >> 8, address & 0xFF)) << 32) |
         encodeNEC(command >> 8, command & 0xFF);
}

bool decodePioneer(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * (nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kPioneerBits) {
    return false;
  }

  uint64_t data = 0;
  results->value = 0;
  for (uint16_t section = 0; section < 2; section++) {
    uint16_t used = matchGeneric64(results->rawbuf + offset, &data,
                        results->rawlen - offset, nbits / 2,
                        kPioneerHdrMark, kPioneerHdrSpace,
                        kPioneerBitMark, kPioneerOneSpace,
                        kPioneerBitMark, kPioneerZeroSpace,
                        kPioneerBitMark, kPioneerMinGap, true,
                        kUseDefTol, kMarkExcess, true);
    if (!used) {
        return false;
    }
    offset += used;
    uint8_t command = data >> 8;
    uint8_t command_inverted = data;
    uint8_t address = data >> 24;
    uint8_t address_inverted = data >> 16;
    if (strict) {
      if (command != (command_inverted ^ 0xFF)) {
          return false;
      }
      if (address != (address_inverted ^ 0xFF)) {
          return false;
      }
    }
    results->value = (results->value << (nbits / 2)) + data;
    uint16_t code = reverseBits((command << 8) + address, 16);
    if (section) {
      results->command = code;
    }
    else {
      results->address = code;
    }
  }

  results->bits = nbits;
  results->decode_type = PIONEER;
  return true;
}
