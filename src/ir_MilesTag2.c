// Copyright 2021 Victor Mukayev (vitos1k)
// Copyright 2021 David Conran (crankyoldgit)
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_MilesTag2.h"

#define kMilesTag2ShotMask     (1U << (kMilesTag2ShotBits - 1))
#define kMilesTag2MsgMask      (1UL << (kMilesTag2MsgBits - 1))
#define kMilesTag2MsgTerminator 0xE8
#define kMilesTag2HdrMark      2400
#define kMilesTag2Space        600
#define kMilesTag2OneMark      1200
#define kMilesTag2ZeroMark     600
#define kMilesTag2RptLength    32000
#define kMilesTag2StdFreq      38
#define kMilesTag2StdDuty      25

void sendMilestag2(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kMilesTag2HdrMark, kMilesTag2Space,
                kMilesTag2OneMark, kMilesTag2Space,
                kMilesTag2ZeroMark, kMilesTag2Space,
                0, kMilesTag2RptLength, 0,
                data, nbits, kMilesTag2StdFreq, true, 0, kMilesTag2StdDuty);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMilestag2(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kMilesTag2HdrMark, kMilesTag2Space,
                    kMilesTag2OneMark, kMilesTag2Space,
                    kMilesTag2ZeroMark, kMilesTag2Space,
                    0, kMilesTag2RptLength, true,
                    kUseDefTol, kMarkExcess, true)) {
      return false;
  }

  if (strict) {
    switch (nbits) {
      case kMilesTag2ShotBits:
        if (data & kMilesTag2ShotMask) {
            return false;
        }
        break;
      case kMilesTag2MsgBits:
        if (!(data & kMilesTag2MsgMask) ||
            ((data & 0xFF) != kMilesTag2MsgTerminator)) {
          return false;
        }
        break;
      default:
        return false;
    }
  }

  results->bits = nbits;
  results->value = data;
  results->decode_type = MILESTAG2;
  switch (nbits) {
    case kMilesTag2ShotBits:
      results->command = data & 0x3F;
      results->address = data >> 6;
      break;
    case kMilesTag2MsgBits:
      results->command = (data >> 8) & 0xFF;
      results->address = (data >> 16) & 0x7F;
      break;
    default:
      results->command = 0;
      results->address = 0;
  }
  return true;
}
