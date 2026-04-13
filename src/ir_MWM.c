// Copyright 2018 Brett T. Warden
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_MWM.h"

#define kMWMMinSamples  6
#define kMWMTick        417
#define kMWMMinGap      30000
#define kMWMTolerance   0
#define kMWMExcess      0
#define kMWMDelta       150
#define kMWMMaxWidth    9
#define kMwmSpace       1
#define kMwmMark        0

void sendMWM(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
             const uint16_t repeat) {
  if (nbytes < 3) {
      return;
  }
  reset_ir_data_burst(sctx);

  for (uint16_t i = 0; i < nbytes; i++) {
    uint8_t byte = data[i];

    sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kMWMTick;
    sctx->burst_idx++;

    for (uint8_t mask = 0x1; mask; mask <<= 1) {
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state =
          (byte & mask) ? 0 : 1;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us = kMWMTick;
      sctx->burst_idx++;
    }

    sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kMWMTick;
    sctx->burst_idx++;
  }

  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kMWMMinGap;
  sctx->burst_idx++;

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMWM(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict) {
  if (results->rawlen <= kMWMMinSamples + offset) {
      return false;
  }

  uint16_t used = 0;
  uint64_t data = 0;
  uint16_t frame_bits = 0;
  uint16_t data_bits = 0;
  const uint8_t bits_per_frame = 10;

  for (; offset < results->rawlen && results->bits < 8 * kStateSizeMax;
       frame_bits++) {
    int16_t level = getRClevel(results, &offset, &used, kMWMTick,
                               kMWMTolerance, kMWMExcess, kMWMDelta,
                               kMWMMaxWidth);
    if (level < 0) {
        break;
    }
    switch (frame_bits % bits_per_frame) {
      case 0:

        if (level != kMwmMark) {
            goto done;
        }
        break;
      case 9:

        if (level != kMwmSpace) {
            return false;
        }
        results->state[data_bits / 8 - 1] = data & 0xFF;
        results->bits = data_bits;
        data = 0;
        break;
      default:

        data |= ((uint64_t)(level == kMwmSpace)) << 8;
        data >>= 1;
        data_bits++;
        break;
    }
  }

done:
  if (data_bits < nbits) {
      return false;
  }

  uint16_t payload_length = 0;
  switch (results->state[0] & 0xf0) {
    case 0x90:
    case 0xf0:
      payload_length = results->state[0] & 0x0f;
      break;
    default:
      if (strict) {
        if (results->state[0] != 0x55 && results->state[1] != 0xAA) {
          return false;
        }
      }
      break;
  }
  if (data_bits < (uint16_t)((payload_length + 3) * 8)) {
      return false;
  }
  if (strict && payload_length &&
      data_bits > (uint16_t)((payload_length + 3) * 8)) {
      return false;
  }

  results->decode_type = MWM;
  results->repeat = false;
  return true;
}
