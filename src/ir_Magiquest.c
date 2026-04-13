// Copyright 2013 mpflaga
// Copyright 2015 kitlaan
// Copyright 2017 Jason kendall, David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_Magiquest.h"

#define kMagiQuestTotalUsec  1150
#define kMagiQuestZeroRatio  30
#define kMagiQuestOneRatio   38
#define kMagiQuestMarkOne    (kMagiQuestTotalUsec * 50 / 100)
#define kMagiQuestSpaceOne   (kMagiQuestTotalUsec * 50 / 100)
#define kMagiQuestMarkZero   (kMagiQuestTotalUsec * 25 / 100)
#define kMagiQuestSpaceZero  (kMagiQuestTotalUsec * 75 / 100)
#define kMagiQuestGap        kDefaultMessageGap

#define IS_ZERO(m, s) (((m) * 100 / ((m) + (s))) <= kMagiQuestZeroRatio)
#define IS_ONE(m, s)  (((m) * 100 / ((m) + (s))) >= kMagiQuestOneRatio)

void sendMagiQuest(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, 0, 0,
                kMagiQuestMarkOne, kMagiQuestSpaceOne,
                kMagiQuestMarkZero, kMagiQuestSpaceZero,
                0,
                kMagiQuestGap, 0, data, nbits, 36, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint64_t encodeMagiQuest(const uint32_t wand_id, const uint16_t magnitude) {
  uint64_t result = 0;
  result = wand_id;
  result <<= 16;
  result |= magnitude;
  result &= 0xFFFFFFFFFFFFULL;
  return result;
}

bool decodeMagiQuest(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  uint16_t bits = 0;
  uint64_t data = 0;

  if (results->rawlen < (2 * kMagiquestBits) + offset - 1) {
      return false;
  }
  if (strict && nbits != kMagiquestBits) {
      return false;
  }

  while (offset + 1 < results->rawlen && bits < nbits - 1) {
    uint16_t mark = results->rawbuf[offset];
    uint16_t space = results->rawbuf[offset + 1];
    if (!matchMark(mark + space, kMagiQuestTotalUsec,
                   kUseDefTol, kMarkExcess)) {
        return false;
    }

    if (IS_ZERO(mark, space)) {
      data = (data << 1) | 0;
    }
    else if (IS_ONE(mark, space)) {
      data = (data << 1) | 1;
    }
    else {
      return false;
    }

    bits++;
    offset += 2;

    if (strict && bits == 8 && data != 0) {
        return false;
    }
  }

  if (offset < results->rawlen) {
    uint16_t mark = results->rawbuf[offset];
    uint16_t space = (kMagiQuestTotalUsec / kRawTick) - mark;

    if (IS_ZERO(mark, space)) {
      data = (data << 1) | 0;
    }
    else if (IS_ONE(mark, space)) {
      data = (data << 1) | 1;
    }
    else {
      return false;
    }

    bits++;
  }

  if (bits != nbits) {
      return false;
  }

  if (strict) {

    if ((data >> (nbits - 8)) != 0) {
        return false;
    }
  }

  results->decode_type = MAGIQUEST;
  results->bits = bits;
  results->value = data;
  results->address = data >> 16;
  results->command = data & 0xFFFF;
  return true;
}
