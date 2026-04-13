// Copyright 2020 David Conran (crankyoldgit)
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Metz.h"

#define kMetzHdrMark       880
#define kMetzHdrSpace      2336
#define kMetzBitMark       473
#define kMetzOneSpace      1640
#define kMetzZeroSpace     940
#define kMetzFreq          38
#define kMetzAddressBits   3
#define kMetzCommandBits   6

void sendMetz(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
              const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kMetzHdrMark, kMetzHdrSpace,
                kMetzBitMark, kMetzOneSpace,
                kMetzBitMark, kMetzZeroSpace,
                kMetzBitMark, kDefaultMessageGap, 0,
                data, nbits, kMetzFreq, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint32_t encodeMetz(const uint8_t address, const uint8_t command,
                    const bool toggle) {
  return ((uint32_t)toggle) << (2 * (kMetzAddressBits + kMetzCommandBits)) |
      ((uint32_t)(address & 0x7)) << (2 * kMetzCommandBits + kMetzAddressBits) |
      ((uint32_t)(~address & 0x7)) << (2 * kMetzCommandBits) |
      ((uint32_t)(command & 0x3F)) << kMetzCommandBits |
      ((uint32_t)(~command & 0x3F));
}

bool decodeMetz(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (strict && nbits != kMetzBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kMetzHdrMark, kMetzHdrSpace,
                    kMetzBitMark, kMetzOneSpace,
                    kMetzBitMark, kMetzZeroSpace,
                    kMetzBitMark, kDefaultMessageGap, true,
                    kUseDefTol, 0, true)) {
      return false;
  }

  uint16_t command = GETBITS64(data, kMetzCommandBits, kMetzCommandBits);
  uint16_t address = GETBITS64(data, 2 * kMetzCommandBits + kMetzAddressBits,
                               kMetzAddressBits);
  if (strict) {
    if (command != invertBits(GETBITS64(data, 0, kMetzCommandBits),
                              kMetzCommandBits) ||
        address != invertBits(GETBITS64(data, 2 * kMetzCommandBits,
                                        kMetzAddressBits),
                              kMetzAddressBits)) {
        return false;
    }
  }
  results->decode_type = METZ;
  results->bits = nbits;
  results->value = data;
  results->address = address;
  results->command = command;
  return true;
}
