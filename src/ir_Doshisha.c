// Copyright 2020 Christian (nikize)
#include "ir_Doshisha.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kDoshishaHdrMark    3412
#define kDoshishaHdrSpace   1722
#define kDoshishaBitMark    420
#define kDoshishaOneSpace   1310
#define kDoshishaZeroSpace  452

#define kRcz01SignatureMask 0xffffffff00ULL
#define kRcz01Signature     0x800B304800ULL
#define kRcz01CommandMask   0xFE
#define kRcz01ChannelMask   0x01

void sendDoshisha(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kDoshishaHdrMark, kDoshishaHdrSpace,
                kDoshishaBitMark, kDoshishaOneSpace,
                kDoshishaBitMark, kDoshishaZeroSpace,
                kDoshishaBitMark, kDefaultMessageGap, 0,
                data, nbits, 38, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint64_t encodeDoshisha(const uint8_t command, const uint8_t channel) {
  return kRcz01Signature |
         (command & kRcz01CommandMask) |
         (channel & kRcz01ChannelMask);
}

bool decodeDoshisha(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (strict && nbits != kDoshishaBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kDoshishaHdrMark, kDoshishaHdrSpace,
                    kDoshishaBitMark, kDoshishaOneSpace,
                    kDoshishaBitMark, kDoshishaZeroSpace,
                    kDoshishaBitMark, 0, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  if ((data & kRcz01SignatureMask) != kRcz01Signature) {
      return false;
  }

  results->decode_type = DOSHISHA;
  results->bits = nbits;
  results->value = data;
  results->command = data & kRcz01CommandMask;
  results->address = data & kRcz01ChannelMask;
  return true;
}
