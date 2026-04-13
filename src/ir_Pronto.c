// Copyright 2017 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_Class.h"
#include "ir_Pronto.h"

#define kProntoFreqDivisorN  241246UL
#define kProntoTypeOffset      0
#define kProntoFreqOffset      1
#define kProntoSeq1LenOffset   2
#define kProntoSeq2LenOffset   3
#define kProntoDataOffset      4

void sendPronto(ir_send_ctx_t *sctx, uint16_t data[], uint16_t len, uint16_t repeat) {
  if (len < kProntoMinLength) {
      return;
  }

  if (data[kProntoTypeOffset] != 0) {
      return;
  }

  const uint32_t hz = (uint32_t)(1000000000000ULL /
                                 ((uint64_t)data[kProntoFreqOffset] *
                                  kProntoFreqDivisorN));

  const uint16_t seq_1_len = data[kProntoSeq1LenOffset] * 2;
  const uint16_t seq_2_len = data[kProntoSeq2LenOffset] * 2;
  const uint16_t seq_1_start = kProntoDataOffset;
  const uint16_t seq_2_start = kProntoDataOffset + seq_1_len;

  const uint32_t periodic_time_x10 = calcUSecPeriod(hz / 10, false);

  uint16_t local_repeat = repeat;

  if (seq_1_len > 0) {
    if (seq_1_len + seq_1_start > len) {
        return;
    }
    reset_ir_data_burst(sctx);
    for (uint16_t i = seq_1_start; i < seq_1_start + seq_1_len; i += 2) {
      const uint16_t mark_us  = (uint16_t)((data[i]     * periodic_time_x10) / 10);
      const uint16_t space_us = (uint16_t)((data[i + 1] * periodic_time_x10) / 10);
      add_ir_single_mark(sctx, mark_us, space_us);
    }
    send_ir_burst(sctx);
  } else {

    local_repeat++;
  }

  if (seq_2_len > 0) {
    if (seq_2_len + seq_2_start > len) {
        return;
    }
    reset_ir_data_burst(sctx);
    for (uint16_t i = seq_2_start; i < seq_2_start + seq_2_len; i += 2) {
      const uint16_t mark_us  = (uint16_t)((data[i]     * periodic_time_x10) / 10);
      const uint16_t space_us = (uint16_t)((data[i + 1] * periodic_time_x10) / 10);
      add_ir_single_mark(sctx, mark_us, space_us);
    }
    for (uint16_t r = 0; r < local_repeat; r++) {
      send_ir_burst(sctx);
    }
  }
}
