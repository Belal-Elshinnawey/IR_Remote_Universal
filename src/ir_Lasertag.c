// Copyright 2017 David Conran

#include "ir_Lasertag.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"

#define kLasertagMinSamples  13
#define kLasertagTick        333
#define kLasertagMinGap      kDefaultMessageGap
#define kLasertagTolerance   0
#define kLasertagExcess      0
#define kLasertagDelta       165
#define kLtSpace             1
#define kLtMark              0

void sendLasertag(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (nbits > sizeof(data) * 8) {
      return;
  }
  enableIROut(sctx, 36, 25);
  reset_ir_data_burst(sctx);

  for (uint64_t mask = 1ULL << (nbits - 1); mask; mask >>= 1) {
    if (data & mask) {

      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kLasertagTick;
      sctx->burst_idx++;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kLasertagTick;
      sctx->burst_idx++;
    } else {

      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kLasertagTick;
      sctx->burst_idx++;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kLasertagTick;
      sctx->burst_idx++;
    }
  }

  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kLasertagMinGap;
  sctx->burst_idx++;

  for (uint16_t i = 0; i <= repeat; i++) {
    send_ir_burst(sctx);
  }
}

bool decodeLasertag(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (results->rawlen <= kLasertagMinSamples + offset) {
      return false;
  }
  if (strict && nbits != kLasertagBits) {
      return false;
  }

  uint16_t used = 0;
  uint64_t data = 0;
  uint16_t actual_bits = 0;

  for (; offset <= results->rawlen; actual_bits++) {
    int16_t levelA = getRClevel(results, &offset, &used, kLasertagTick,
                                kLasertagTolerance, kLasertagExcess,
                                kLasertagDelta, 3);
    int16_t levelB = getRClevel(results, &offset, &used, kLasertagTick,
                                kLasertagTolerance, kLasertagExcess,
                                kLasertagDelta, 3);
    if (levelA == kLtSpace && levelB == kLtMark) {
      data = (data << 1) | 1;
    } else if (levelA == kLtMark && levelB == kLtSpace) {
      data <<= 1;
    } else {
      break;
    }
  }

  if (actual_bits < nbits) {
      return false;
  }
  if (strict && actual_bits != kLasertagBits) {
      return false;
  }

  results->decode_type = LASERTAG;
  results->value = data;
  results->address = data & 0xF;
  results->command = data >> 4;
  results->repeat = false;
  results->bits = actual_bits;
  return true;
}
