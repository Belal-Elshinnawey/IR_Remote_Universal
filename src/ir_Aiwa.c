// Copyright 2017 David Conran

#include "ir_Aiwa.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_NEC.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kAiwaRcT501PreBits   26
#define kAiwaRcT501PostBits  1

#define kAiwaRcT501PreData   ((uint64_t)0x1D8113FULL)
#define kAiwaRcT501PostData  ((uint64_t)1ULL)

void sendAiwaRCT501(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  uint64_t new_data = ((kAiwaRcT501PreData << (nbits + kAiwaRcT501PostBits)) |
                       (data << kAiwaRcT501PostBits) | kAiwaRcT501PostData);
  nbits += kAiwaRcT501PreBits + kAiwaRcT501PostBits;
  if (nbits > sizeof(new_data) * 8) {
      return;
  }
  sendNEC(sctx, new_data, nbits, repeat);
}

bool decodeAiwaRCT501(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  if (strict && nbits != kAiwaRcT501Bits) {
      return false;
  }

  uint16_t expected_nbits = nbits + kAiwaRcT501PreBits + kAiwaRcT501PostBits;
  uint64_t new_data;
  if (expected_nbits > sizeof(new_data) * 8) {
      return false;
  }
  if (!decodeNEC(results, offset, expected_nbits, false)) {
      return false;
  }
  uint16_t actual_bits = results->bits;
  new_data = results->value;
  if (actual_bits < expected_nbits) {
      return false;
  }
  if ((new_data & 0x1ULL) != kAiwaRcT501PostData) {
      return false;
  }
  new_data >>= kAiwaRcT501PostBits;
  actual_bits -= kAiwaRcT501PostBits;

  actual_bits -= kAiwaRcT501PreBits;
  results->value = new_data & ((1ULL << actual_bits) - 1);

  new_data >>= actual_bits;
  if (new_data != kAiwaRcT501PreData) {
      return false;
  }

  if (strict && results->bits != expected_nbits) {
      return false;
  }

  results->decode_type = AIWA_RC_T501;
  results->bits = actual_bits;
  results->address = 0;
  results->command = 0;
  return true;
}
