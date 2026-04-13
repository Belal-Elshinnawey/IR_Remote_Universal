// Copyright 2021 David Conran
#include <stdint.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "ir_Xmp.h"

#define kXmpMark            210
#define kXmpBaseSpace       760
#define kXmpSpaceStep       135
#define kXmpFooterSpace   13000
#define kXmpMessageGap    80400
#define kXmpWordSize      kNibbleSize
#define kXmpMaxWordValue  ((1 << kXmpWordSize) - 1)
#define kXmpSections          2
#define kXmpRepeatCode      0x8
#define kXmpRepeatCodeAlt   0x9

uint8_t getXmpSectionChecksum(const uint32_t data, const uint16_t nbits) {
  return (nbits < 2 * kNibbleSize) ? 0
      : GETBITS32(data, nbits - (2 * kNibbleSize), kNibbleSize);
}

uint8_t calcXmpSectionChecksum(const uint32_t data,
                                      const uint16_t nbits) {
  return (0xF & ~(sumNibbles64(data, nbits / kNibbleSize, 0xF, false) -
                  getXmpSectionChecksum(data, nbits)));
}

uint64_t updateXmpChecksums(const uint64_t data, const uint16_t nbits) {
  const uint16_t sectionbits = nbits / kXmpSections;
  uint64_t result = data;
  for (uint16_t sectionOffset = 0; sectionOffset < nbits;
       sectionOffset += sectionbits) {
    const uint16_t checksumOffset = sectionOffset + sectionbits -
                                    (2 * kNibbleSize);
    setBits64(&result, checksumOffset, kNibbleSize,
              calcXmpSectionChecksum(GETBITS64(data, sectionOffset,
                                               sectionbits),
                                     sectionbits));
  }
  return result;
}

uint16_t calcXmpRepeatOffset(const uint16_t nbits) {
  return (nbits < 3 * kNibbleSize) ? 0
      : (nbits / kXmpSections) - (3 * kNibbleSize);
}

bool isXmpRepeat(const uint64_t data, const uint16_t nbits) {
  switch (GETBITS64(data, calcXmpRepeatOffset(nbits), kNibbleSize)) {
    case kXmpRepeatCode:
    case kXmpRepeatCodeAlt:
      return true;
    default:
      return false;
  }
}

uint64_t adjustXmpRepeat(const uint64_t data, const uint16_t nbits,
                                const uint8_t repeat_code) {
  uint64_t result = data;
  setBits64(&result, calcXmpRepeatOffset(nbits), kNibbleSize, repeat_code);
  return updateXmpChecksums(result, nbits);
}

void sendXmp(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat) {
  if (nbits < 2 * kXmpWordSize) {
      return;
  }

  uint64_t send_data = data;
  for (uint16_t r = 0; r <= repeat; r++) {
    reset_ir_data_burst(sctx);
    uint16_t bits_so_far = kXmpWordSize;
    for (uint64_t mask = ((uint64_t)kXmpMaxWordValue) << (nbits - kXmpWordSize);
         mask;
         mask >>= kXmpWordSize) {
      uint8_t word = (send_data & mask) >> (nbits - bits_so_far);
      add_ir_single_mark(sctx, kXmpMark,
                         (uint16_t)(kXmpBaseSpace + word * kXmpSpaceStep));
      bits_so_far += kXmpWordSize;
      if ((bits_so_far - kXmpWordSize) % (nbits / kXmpSections) == 0) {
        add_ir_single_mark(sctx, kXmpMark, kXmpFooterSpace);
      }
    }

    sctx->burst_buf[sctx->burst_idx - 1].duty_cycle_us =
        kXmpMessageGap - kXmpFooterSpace;

    send_ir_burst(sctx);

    if (!isXmpRepeat(send_data, nbits)) {
      send_data = adjustXmpRepeat(send_data, nbits, kXmpRepeatCode);
    }
  }
}

bool decodeXmp(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict) {
  uint64_t data = 0;

  if (results->rawlen < 2 * (nbits / kXmpWordSize) +
      (kXmpSections * kFooter) + offset - 1) {
      return false;
  }
  if (strict && nbits != kXmpBits) {
      return false;
  }

  for (uint8_t section = 1; section <= kXmpSections; section++) {
    for (uint16_t bits_so_far = 0; bits_so_far < nbits / kXmpSections;
         bits_so_far += kXmpWordSize) {
      if (!matchMarkRange(results->rawbuf[offset++], kXmpMark, 100,
                          kMarkExcess)) {
          return false;
      }
      uint8_t value = 0;
      bool found = false;
      for (; value <= kXmpMaxWordValue; value++) {
        if (matchSpaceRange(results->rawbuf[offset],
                            kXmpBaseSpace + value * kXmpSpaceStep,
                            kXmpSpaceStep / 2, 0)) {
          found = true;
          break;
        }
      }
      if (!found) {
          return false;
      }
      data <<= kXmpWordSize;
      data += value;
      offset++;
    }
    if (!matchMarkRange(results->rawbuf[offset++], kXmpMark, 100,
                        kMarkExcess)) {
        return false;
    }
    if (section < kXmpSections) {
      if (!matchSpace(results->rawbuf[offset++], kXmpFooterSpace,
                      kUseDefTol, kMarkExcess)) {
          return false;
      }
    } else {
      if (offset < results->rawlen &&
          !matchAtLeast(results->rawbuf[offset++], kXmpFooterSpace,
                        kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
          return false;
      }
    }
  }

  if (strict) {
    uint64_t checksum_data = data;
    const uint16_t section_size = nbits / kXmpSections;
    for (uint16_t section = 0; section < kXmpSections; section++) {
      if (getXmpSectionChecksum(checksum_data, section_size) !=
          calcXmpSectionChecksum(checksum_data, section_size)) {
          return false;
      }
      checksum_data >>= section_size;
    }
  }

  results->value = data;
  results->decode_type = XMP;
  results->bits = nbits;
  results->address = 0;
  results->command = 0;
  results->repeat = isXmpRepeat(data, nbits);
  return true;
}
