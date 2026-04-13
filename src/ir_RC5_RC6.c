// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_RC5_RC6.h"

#define kRc5T1                 889
#define kRc5MinCommandLength   113778u
#define kRc5MinGap             (kRc5MinCommandLength - kRC5RawBits * (2 * kRc5T1))
#define kRc5ToggleMask         0x800u
#define kRc5SamplesMin         11

#define kRc6Tick               444
#define kRc6HdrMarkTicks       6
#define kRc6HdrMark            (kRc6HdrMarkTicks * kRc6Tick)
#define kRc6HdrSpaceTicks      2
#define kRc6HdrSpace           (kRc6HdrSpaceTicks * kRc6Tick)
#define kRc6RptLengthTicks     187
#define kRc6RptLength          ((uint32_t)kRc6RptLengthTicks * kRc6Tick)
#define kRc6ToggleMask         0x10000UL
#define kRc6_36ToggleMask      0x8000u

#define kMark   0
#define kSpace  1

void sendRC5(ir_send_ctx_t *sctx, const uint64_t data, uint16_t nbits, const uint16_t repeat) {
  if (nbits > sizeof(data) * 8) {
      return;
  }
  uint64_t actual = data;
  bool field_bit = true;

  if (nbits >= kRC5XBits) {
    field_bit = ((data >> (nbits - 1)) ^ 1) & 1;
    nbits--;
  }

  uint64_t framed = (uint64_t)1 << (nbits + 1);
  framed |= ((uint64_t)(field_bit ? 1 : 0)) << nbits;
  framed |= actual & (((uint64_t)1 << nbits) - 1);
  uint16_t total_bits = nbits + 2;

  reset_ir_data_burst(sctx);
  sendManchester(sctx, 0, 0, kRc5T1, 0, kRc5MinGap, framed, total_bits, 36, true,
                 0, 25, true);
  for (uint16_t i = 0; i <= repeat; i++) {
    send_ir_burst(sctx);
  }
}

uint16_t encodeRC5(const uint8_t address, const uint8_t command,
                   const bool key_released) {
  return (key_released << (kRC5Bits - 1)) | ((address & 0x1f) << 6) |
         (command & 0x3F);
}

uint16_t encodeRC5X(const uint8_t address, const uint8_t command,
                    const bool key_released) {
  bool s2 = (command >> 6) & 1;
  return ((uint16_t)s2 << (kRC5XBits - 1)) |
         encodeRC5(address, command, key_released);
}

uint64_t toggleRC5(const uint64_t data) {
  return data ^ kRc5ToggleMask;
}

uint64_t toggleRC6(const uint64_t data, const uint16_t nbits) {
  if (nbits == kRC6_36Bits) {
      return data ^ kRc6_36ToggleMask;
  }
  return data ^ kRc6ToggleMask;
}

uint64_t encodeRC6(const uint32_t address, const uint8_t command,
                   const uint16_t mode) {
  switch (mode) {
    case kRC6Mode0Bits:
      return ((address & 0xFFF) << 8) | (command & 0xFF);
    case kRC6_36Bits:
      return ((uint64_t)(address & 0xFFFFFFF) << 8) | (command & 0xFF);
    default:
      return 0;
  }
}

void sendRC6(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat) {
  if (nbits > sizeof(data) * 8) {
      return;
  }
  enableIROut(sctx, 36, 33);
  reset_ir_data_burst(sctx);

  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kRc6HdrMark;
  sctx->burst_idx++;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kRc6HdrSpace;
  sctx->burst_idx++;

  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kRc6Tick;
  sctx->burst_idx++;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kRc6Tick;
  sctx->burst_idx++;

  uint16_t bitTime;
  for (uint64_t i = 1, mask = (uint64_t)1 << (nbits - 1); mask;
       i++, mask >>= 1) {
    bitTime = (i == 4) ? (2 * kRc6Tick) : kRc6Tick;
    if (data & mask) {
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = bitTime;
      sctx->burst_idx++;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = bitTime;
      sctx->burst_idx++;
    } else {
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = bitTime;
      sctx->burst_idx++;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 1;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = bitTime;
      sctx->burst_idx++;
    }
  }

  sctx->burst_buf[sctx->burst_idx].duty_cycle_state = 0;
  sctx->burst_buf[sctx->burst_idx].duty_cycle_us    = kRc6RptLength;
  sctx->burst_idx++;

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

int16_t getRClevel(decode_results *results, uint16_t *offset,
                   uint16_t *used, const uint16_t bitTime,
                   const uint8_t tolerance, const int16_t excess,
                   const uint16_t delta, const uint8_t maxwidth) {
  if (*offset >= results->rawlen) {
    return kSpace;
  }
  uint16_t width = results->rawbuf[*offset];
  uint16_t val = ((*offset) % 2) ? kMark : kSpace;
  if (val == kSpace &&
      (width > 20000 - delta || width > maxwidth * bitTime + delta)) {
    return kSpace;
  }
  int16_t correction = (val == kMark) ? excess : -excess;

  uint16_t avail;
  for (avail = maxwidth; avail > 0; avail--) {
    if (match(width, avail * bitTime + correction, tolerance, delta)) {
      break;
    }
  }
  if (!avail) {
    return -1;
  }

  (*used)++;
  if (*used >= avail) {
    *used = 0;
    (*offset)++;
  }
  return val;
}

bool decodeRC5(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict) {
  if (results->rawlen <= kRc5SamplesMin + kHeader - 1 + offset) {
      return false;
  }

  if (strict && nbits != kRC5Bits && nbits != kRC5XBits) {
    return false;
  }

  uint16_t used = 0;
  bool is_rc5x = false;
  uint64_t data = 0;

  if (getRClevel(results, &offset, &used, kRc5T1,
                 kUseDefTol, kMarkExcess, 50, 3) != kMark) {
      return false;
  }
  uint16_t actual_bits = 1;
  int16_t levelA = getRClevel(results, &offset, &used, kRc5T1,
                              kUseDefTol, kMarkExcess, 50, 3);
  int16_t levelB = getRClevel(results, &offset, &used, kRc5T1,
                              kUseDefTol, kMarkExcess, 50, 3);
  if (levelA == kSpace && levelB == kMark) {
    is_rc5x = false;
  } else if (levelA == kMark && levelB == kSpace) {
    if (nbits <= kRC5Bits) {
        return false;
    }
    is_rc5x = true;
    data = 1;
  } else {
    return false;
  }

  for (; offset < results->rawlen; actual_bits++) {
    int16_t a = getRClevel(results, &offset, &used, kRc5T1,
                           kUseDefTol, kMarkExcess, 50, 3);
    int16_t b = getRClevel(results, &offset, &used, kRc5T1,
                           kUseDefTol, kMarkExcess, 50, 3);
    if (a == kSpace && b == kMark) {
      data = (data << 1) | 1;
    }
    else if (a == kMark && b == kSpace) {
      data <<= 1;
    }
    else {
      break;
    }
  }

  if (actual_bits < nbits) {
      return false;
  }
  if (strict && actual_bits != kRC5Bits && actual_bits != kRC5XBits) {
    return false;
  }

  results->value = data;
  results->address = (data >> 6) & 0x1F;
  results->command = data & 0x3F;
  results->repeat = false;
  if (is_rc5x) {
    results->decode_type = RC5X;
    results->command |= ((uint32_t)is_rc5x) << 6;
  } else {
    results->decode_type = RC5;
    actual_bits--;
  }
  results->bits = actual_bits;
  return true;
}

bool decodeRC6(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict) {
  if (results->rawlen <= kHeader + 2 + 4 + offset) {
    return false;
  }

  if (strict) {
    if (results->rawlen <= nbits + kHeader + 1 + offset) {
        return false;
    }
    switch (nbits) {
      case kRC6Mode0Bits:
      case kRC6_36Bits:
        break;
      default:
        return false;
    }
  }

  if (!matchMark(results->rawbuf[offset], kRc6HdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  uint32_t tick = results->rawbuf[offset++] * kRawTick / kRc6HdrMarkTicks;
  if (!matchSpace(results->rawbuf[offset++], kRc6HdrSpaceTicks * tick,
                  kUseDefTol, kMarkExcess)) {
    return false;
  }

  uint16_t used = 0;

  if (getRClevel(results, &offset, &used, tick,
                 kUseDefTol, kMarkExcess, 50, 3) != kMark) {
      return false;
  }
  if (getRClevel(results, &offset, &used, tick,
                 kUseDefTol, kMarkExcess, 50, 3) != kSpace) {
      return false;
  }

  uint16_t actual_bits;
  uint64_t data = 0;

  for (actual_bits = 0; offset < results->rawlen; actual_bits++) {
    int16_t levelA, levelB;
    levelA = getRClevel(results, &offset, &used, tick,
                        kUseDefTol, kMarkExcess, 50, 3);
    if (actual_bits == 3 && levelA != getRClevel(results, &offset, &used, tick,
                                                 kUseDefTol, kMarkExcess, 50, 3)) {
      return false;
    }
    levelB = getRClevel(results, &offset, &used, tick,
                        kUseDefTol, kMarkExcess, 50, 3);
    if (actual_bits == 3 && levelB != getRClevel(results, &offset, &used, tick,
                                                 kUseDefTol, kMarkExcess, 50, 3)) {
      return false;
    }
    if (levelA == kMark && levelB == kSpace) {
      data = (data << 1) | 1;
    }
    else if (levelA == kSpace && levelB == kMark) {
      data <<= 1;
    }
    else {
      break;
    }
  }

  if (strict && actual_bits != nbits) {
      return false;
  }

  results->decode_type = RC6;
  results->bits = actual_bits;
  results->value = data;
  results->address = data >> 8;
  results->command = data & 0xFF;
  return true;
}
