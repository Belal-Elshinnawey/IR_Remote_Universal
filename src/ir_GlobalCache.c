// Copyright 2016 Hisham Khalifa
// Copyright 2017 David Conran
#include "ir_GlobalCache.h"
#include <stdint.h>
#include "ir_Send.h"
#include "ir_Class.h"

#define kGlobalCacheMaxRepeat       50
#define kGlobalCacheMinUsec         80
#define kGlobalCacheFreqIndex        0
#define kGlobalCacheRptIndex         (kGlobalCacheFreqIndex + 1)
#define kGlobalCacheRptStartIndex    (kGlobalCacheRptIndex + 1)
#define kGlobalCacheStartIndex       (kGlobalCacheRptStartIndex + 1)

void sendGC(ir_send_ctx_t *sctx, uint16_t buf[], uint16_t len) {
  if (len <= kGlobalCacheStartIndex) {
      return;
  }

  const uint16_t hz = buf[kGlobalCacheFreqIndex];
  const uint32_t periodic_time = calcUSecPeriod(hz, false);
  uint16_t emits = buf[kGlobalCacheRptIndex];
  if (emits > kGlobalCacheMaxRepeat) {
      emits = kGlobalCacheMaxRepeat;
  }

  reset_ir_data_burst(sctx);

  for (uint16_t offset = kGlobalCacheStartIndex; offset < len; offset++) {
    uint32_t microseconds = (uint32_t)buf[offset] * periodic_time;
    if (microseconds < kGlobalCacheMinUsec) {
        microseconds = kGlobalCacheMinUsec;
    }

    sctx->burst_buf[sctx->burst_idx].duty_cycle_state = (offset & 1) ? 1 : 0;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = (uint16_t)microseconds;
    sctx->burst_idx++;
  }

  if (emits == 0) {
      return;
  }
  send_ir_burst(sctx);

  if (emits > 1) {
    const uint16_t rpt_offset = kGlobalCacheStartIndex +
                                buf[kGlobalCacheRptStartIndex] - 1;
    if (rpt_offset >= len) {
        return;
    }
    reset_ir_data_burst(sctx);
    for (uint16_t offset = rpt_offset; offset < len; offset++) {
      uint32_t microseconds = (uint32_t)buf[offset] * periodic_time;
      if (microseconds < kGlobalCacheMinUsec) {
          microseconds = kGlobalCacheMinUsec;
      }
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state =
          (offset & 1) ? 1 : 0;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us = (uint16_t)microseconds;
      sctx->burst_idx++;
    }
    for (uint16_t r = 1; r < emits; r++) {
      send_ir_burst(sctx);
    }
  }
}
