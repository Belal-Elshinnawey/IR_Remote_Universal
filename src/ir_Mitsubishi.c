// Copyright 2009 Ken Shirriff
// Copyright 2017-2021 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_Mitsubishi.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kMitsubishiTick                30
#define kMitsubishiBitMark             (10  * kMitsubishiTick)
#define kMitsubishiOneSpace            (70  * kMitsubishiTick)
#define kMitsubishiZeroSpace           (30  * kMitsubishiTick)
#define kMitsubishiMinCommandLength    (1786 * kMitsubishiTick)
#define kMitsubishiMinGap              (936  * kMitsubishiTick)

#define kMitsubishi2HdrMark            8400
#define kMitsubishi2HdrSpace           (kMitsubishi2HdrMark / 2)
#define kMitsubishi2BitMark             560
#define kMitsubishi2ZeroSpace           520
#define kMitsubishi2OneSpace           (kMitsubishi2ZeroSpace * 3)
#define kMitsubishi2MinGap            28500

#define kMitsubishiAcHdrMark           3400
#define kMitsubishiAcHdrSpace          1750
#define kMitsubishiAcBitMark            450
#define kMitsubishiAcOneSpace          1300
#define kMitsubishiAcZeroSpace          420
#define kMitsubishiAcRptMark            440
#define kMitsubishiAcRptSpace         15500
#define kMitsubishiAcExtraTolerance       5

#define kMitsubishi136HdrMark          3324
#define kMitsubishi136HdrSpace         1474
#define kMitsubishi136BitMark           467
#define kMitsubishi136OneSpace         1137
#define kMitsubishi136ZeroSpace         351
#define kMitsubishi136Gap             kDefaultMessageGap

#define kMitsubishi112HdrMark          3450
#define kMitsubishi112HdrSpace         1696
#define kMitsubishi112BitMark           450
#define kMitsubishi112OneSpace         1250
#define kMitsubishi112ZeroSpace         385
#define kMitsubishi112Gap             kDefaultMessageGap
#define kMitsubishi112HdrMarkTolerance    5

#define kTcl112AcHdrMark   3000
#define kTcl112AcHdrSpace  1650
#define kTcl112AcBitMark    500
#define kTcl112AcOneSpace  1050
#define kTcl112AcZeroSpace  325
#define kTcl112AcGap       kDefaultMessageGap
#define kTcl112AcHdrMarkTolerance  6
#define kTcl112AcTolerance        (kTolerance + 5)

void sendMitsubishi(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, 0, 0,
                kMitsubishiBitMark, kMitsubishiOneSpace,
                kMitsubishiBitMark, kMitsubishiZeroSpace,
                kMitsubishiBitMark, kMitsubishiMinGap,
                kMitsubishiMinCommandLength,
                data, nbits, 33, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMitsubishi(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (strict && nbits != kMitsubishiBits) {
      return false;
  }

  uint64_t data = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, nbits,
                      0, 0,
                      kMitsubishiBitMark, kMitsubishiOneSpace,
                      kMitsubishiBitMark, kMitsubishiZeroSpace,
                      kMitsubishiBitMark, kMitsubishiMinGap,
                      true, 30, kMarkExcess, true)) {
      return false;
  }

  results->decode_type = MITSUBISHI;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}

void sendMitsubishi2(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGenericMT(sctx, kMitsubishi2HdrMark, kMitsubishi2HdrSpace,
                kMitsubishi2BitMark, kMitsubishi2OneSpace,
                kMitsubishi2BitMark, kMitsubishi2ZeroSpace,
                kMitsubishi2BitMark, kMitsubishi2HdrSpace, 0,
                data >> (nbits / 2), nbits / 2, 33, true, 0, 50);
  sendGenericMT(sctx, 0, 0,
                kMitsubishi2BitMark, kMitsubishi2OneSpace,
                kMitsubishi2BitMark, kMitsubishi2ZeroSpace,
                kMitsubishi2BitMark, kMitsubishi2MinGap, 0,
                data & (((uint64_t)1 << (nbits / 2)) - 1), nbits / 2,
                33, true, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMitsubishi2(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict) {
  if (results->rawlen <= 2 * nbits + kHeader + (kFooter * 2) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kMitsubishiBits) {
      return false;
  }

  results->value = 0;
  if (!matchMark(results->rawbuf[offset++], kMitsubishi2HdrMark,
                 kUseDefTol, kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kMitsubishi2HdrSpace,
                  kUseDefTol, kMarkExcess)) {
      return false;
  }

  for (uint8_t i = 0; i < 2; i++) {
    uint64_t data = 0;
    uint16_t used = matchGeneric64(results->rawbuf + offset, &data,
                                   results->rawlen - offset, nbits / 2,
                                   0, 0,
                                   kMitsubishi2BitMark, kMitsubishi2OneSpace,
                                   kMitsubishi2BitMark, kMitsubishi2ZeroSpace,
                                   kMitsubishi2BitMark, kMitsubishi2HdrSpace,
                                   (i % 2) != 0,
                                   kUseDefTol, kMarkExcess, true);
    if (!used) {
        return false;
    }
    offset += used;
    results->value <<= (nbits / 2);
    results->value |= data;
  }

  results->decode_type = MITSUBISHI2;
  results->bits = nbits;
  results->address = GETBITS64(results->value, nbits / 2, nbits / 2);
  results->command = GETBITS64(results->value, 0, nbits / 2);
  return true;
}

void sendMitsubishiAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat) {
  if (nbytes < kMitsubishiACStateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kMitsubishiAcHdrMark, kMitsubishiAcHdrSpace,
               kMitsubishiAcBitMark, kMitsubishiAcOneSpace,
               kMitsubishiAcBitMark, kMitsubishiAcZeroSpace,
               kMitsubishiAcRptMark, kMitsubishiAcRptSpace,
               data, nbytes, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMitsubishiAC(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict) {
  if (strict && nbits != kMitsubishiACBits) {
      return false;
  }

  const uint16_t expected_repeats =
      strict ? kMitsubishiACMinRepeat : kNoRepeat;
  if (results->rawlen <= (nbits * 2 + kHeader + kFooter) *
                         (expected_repeats + 1) + offset - 1) {
      return false;
  }

  uint8_t save[kStateSizeMax];
  for (uint16_t r = 0; r <= expected_repeats; r++) {
    uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                  results->rawlen - offset, nbits,
                                  kMitsubishiAcHdrMark, kMitsubishiAcHdrSpace,
                                  kMitsubishiAcBitMark, kMitsubishiAcOneSpace,
                                  kMitsubishiAcBitMark, kMitsubishiAcZeroSpace,
                                  kMitsubishiAcRptMark, kMitsubishiAcRptSpace,
                                  r < expected_repeats,
                                  kTolerance + kMitsubishiAcExtraTolerance,
                                  0, false);
    if (!used) {
        return false;
    }
    offset += used;
    if (r) {
      if (memcmp(save, results->state, nbits / 8) != 0) {
          return false;
      }
    } else {
      if (strict) {
        static const uint8_t signature[5] = {0x23, 0xCB, 0x26, 0x01, 0x00};
        if (memcmp(results->state, signature, 5) != 0) {
            return false;
        }
        if (sumBytes8(results->state, kMitsubishiACStateLength - 1, 0) !=
            results->state[kMitsubishiACStateLength - 1]) {
            return false;
        }
      }
      memcpy(save, results->state, nbits / 8);
    }
  }

  results->decode_type = MITSUBISHI_AC;
  results->bits = nbits;
  return true;
}

void sendMitsubishi136(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                       const uint16_t repeat) {
  if (nbytes < kMitsubishi136StateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kMitsubishi136HdrMark, kMitsubishi136HdrSpace,
               kMitsubishi136BitMark, kMitsubishi136OneSpace,
               kMitsubishi136BitMark, kMitsubishi136ZeroSpace,
               kMitsubishi136BitMark, kMitsubishi136Gap,
               data, nbytes, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool mitsubishi136ValidChecksum(const uint8_t *data,
                                const uint16_t len) {
  if (len < kMitsubishi136StateLength) {
      return false;
  }
  const uint16_t half = (len - kMitsubishi136PowerByte) / 2;
  for (uint8_t i = 0; i < half; i++) {
    const uint8_t inverted = ~data[kMitsubishi136PowerByte + half + i];
    if (data[kMitsubishi136PowerByte + i] != inverted) {
        return false;
    }
  }
  return true;
}

bool decodeMitsubishi136(decode_results *results, uint16_t offset,
                         const uint16_t nbits, const bool strict) {
  if (nbits % 8 != 0) {
      return false;
  }
  if (strict && nbits != kMitsubishi136Bits) {
      return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, nbits,
                                kMitsubishi136HdrMark, kMitsubishi136HdrSpace,
                                kMitsubishi136BitMark, kMitsubishi136OneSpace,
                                kMitsubishi136BitMark, kMitsubishi136ZeroSpace,
                                kMitsubishi136BitMark, kMitsubishi136Gap,
                                true, kUseDefTol, 0, false);
  if (!used) {
      return false;
  }
  if (strict) {
    if (results->state[0] != 0x23 || results->state[1] != 0xCB ||
        results->state[2] != 0x26) {
        return false;
    }
    if (!mitsubishi136ValidChecksum(results->state, nbits / 8)) {
        return false;
    }
  }

  results->decode_type = MITSUBISHI136;
  results->bits = nbits;
  return true;
}

void sendMitsubishi112(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                       const uint16_t repeat) {
  if (nbytes < kMitsubishi112StateLength) {
      return;
  }
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kMitsubishi112HdrMark, kMitsubishi112HdrSpace,
               kMitsubishi112BitMark, kMitsubishi112OneSpace,
               kMitsubishi112BitMark, kMitsubishi112ZeroSpace,
               kMitsubishi112BitMark, kMitsubishi112Gap,
               data, nbytes, 38, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool tcl112ValidChecksum(const uint8_t *state, const uint16_t length) {
  if (length <= 1) {
      return false;
  }
  uint8_t calc;
  if (length > 4 && state[3] == 0x02) {
    calc = sumBytes8(state, length - 1, 0x0F);
  }
  else {
    calc = sumBytes8(state, length - 1, 0);
  }
  return state[length - 1] == calc;
}

bool decodeMitsubishi112(decode_results *results, uint16_t offset,
                         const uint16_t nbits, const bool strict) {
  if (results->rawlen < (2 * nbits) + kHeader + kFooter - 1 + offset) {
    return false;
  }
  if (nbits % 8 != 0) {
      return false;
  }
  if (strict) {
    if (nbits != kMitsubishi112Bits && nbits != kTcl112AcBits) {
        return false;
    }
  }

  decode_type_t typeguess = UNKNOWN;
  uint16_t hdrspace = 0;
  uint16_t bitmark = 0;
  uint16_t onespace = 0;
  uint16_t zerospace = 0;
  uint32_t gap = 0;
  uint8_t tolerance = kUseDefTol;

  if (matchMark(results->rawbuf[offset], kMitsubishi112HdrMark,
                kMitsubishi112HdrMarkTolerance, 0)) {
    typeguess = MITSUBISHI112;
    hdrspace = kMitsubishi112HdrSpace;
    bitmark = kMitsubishi112BitMark;
    onespace = kMitsubishi112OneSpace;
    zerospace = kMitsubishi112ZeroSpace;
    gap = kMitsubishi112Gap;
  }
  if (typeguess == UNKNOWN &&
      matchMark(results->rawbuf[offset], kTcl112AcHdrMark,
                kTcl112AcHdrMarkTolerance, 0)) {
    typeguess = TCL112AC;
    hdrspace = kTcl112AcHdrSpace;
    bitmark = kTcl112AcBitMark;
    onespace = kTcl112AcOneSpace;
    zerospace = kTcl112AcZeroSpace;
    gap = kTcl112AcGap;
    tolerance = kTcl112AcTolerance;
  }
  if (typeguess == UNKNOWN) {
      return false;
  }
  offset++;

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, nbits,
                                0, hdrspace,
                                bitmark, onespace,
                                bitmark, zerospace,
                                bitmark, gap,
                                true, tolerance, 0, false);
  if (!used) {
      return false;
  }

  if (strict) {
    if (results->state[0] != 0x23 || results->state[1] != 0xCB ||
        results->state[2] != 0x26) {
        return false;
    }
    if (!tcl112ValidChecksum(results->state, nbits / 8)) {
        return false;
    }
  }

  results->decode_type = typeguess;
  results->bits = nbits;
  return true;
}

uint8_t mitsubishiAcCalculateChecksum(const uint8_t *data) {
  return sumBytes8(data, kMitsubishiACStateLength - 1, 0);
}

bool mitsubishiAcValidChecksum(const uint8_t *data) {
  return mitsubishiAcCalculateChecksum(data) ==
         data[kMitsubishiACStateLength - 1];
}

void mitsubishiAcChecksum(MitsubishiProtocol *Mitsubishi_) {
  Mitsubishi_->Sum = mitsubishiAcCalculateChecksum(Mitsubishi_->raw);
}

void mitsubishiAcStateReset(MitsubishiProtocol *Mitsubishi_) {
  static const uint8_t kReset[kMitsubishiACStateLength] = {
      0x23, 0xCB, 0x26, 0x01, 0x00, 0x20, 0x08, 0x06,
      0x30, 0x45, 0x67, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00};
  memcpy(Mitsubishi_->raw, kReset, sizeof(kReset));
  for (uint8_t i = sizeof(kReset); i < kMitsubishiACStateLength; i++) {
    Mitsubishi_->raw[i] = 0;
  }
}

void IRMitsubishiAC(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                    const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void mitsubishiAcBegin(void) {  }

void mitsubishiAcSend(ir_send_ctx_t *sctx, MitsubishiProtocol *Mitsubishi_, const uint16_t repeat) {
  uint8_t tmp[kMitsubishiACStateLength];

  mitsubishiAcGetRaw(Mitsubishi_, tmp);

  sendMitsubishiAC(sctx, tmp, kMitsubishiACStateLength,
                   repeat);
}

void mitsubishiAcGetRaw(MitsubishiProtocol *Mitsubishi_, uint8_t *output) {
  mitsubishiAcChecksum(Mitsubishi_);

  memcpy(output, Mitsubishi_->raw, kMitsubishiACStateLength);
}

void mitsubishiAcSetRaw(MitsubishiProtocol *Mitsubishi_, const uint8_t *data) {
  memcpy(Mitsubishi_->raw, data, kMitsubishiACStateLength);
}

void mitsubishiAcOn(MitsubishiProtocol *Mitsubishi_)  {
  mitsubishiAcSetPower(Mitsubishi_, true);
}
void mitsubishiAcOff(MitsubishiProtocol *Mitsubishi_) {
  mitsubishiAcSetPower(Mitsubishi_, false);
}

void mitsubishiAcSetPower(MitsubishiProtocol *Mitsubishi_, const bool on) {
  Mitsubishi_->Power = on;
}
bool mitsubishiAcGetPower(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Power;
}

void mitsubishiAcSetTemp(MitsubishiProtocol *Mitsubishi_, const float degrees) {
  float celsius = MAX(degrees, kMitsubishiAcMinTemp);
  celsius = MIN(celsius, kMitsubishiAcMaxTemp);
  uint8_t nrHalfDegrees = (uint8_t)(celsius * 2);
  Mitsubishi_->HalfDegree = nrHalfDegrees & 1;
  Mitsubishi_->Temp = (uint8_t)(nrHalfDegrees / 2 - (uint8_t)kMitsubishiAcMinTemp);
  mitsubishiAcSetISave10C(Mitsubishi_, false);
}

float mitsubishiAcGetTemp(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Temp + kMitsubishiAcMinTemp +
         (Mitsubishi_->HalfDegree ? 0.5f : 0.0f);
}

void mitsubishiAcSetFan(MitsubishiProtocol *Mitsubishi_, const uint8_t speed) {
  uint8_t fan = speed;
  if (fan > kMitsubishiAcFanSilent) {
      fan = kMitsubishiAcFanMax;
  }
  Mitsubishi_->FanAuto = (fan == kMitsubishiAcFanAuto);
  if (fan >= kMitsubishiAcFanMax) {
      fan--;
  }
  Mitsubishi_->Fan = fan;
}

uint8_t mitsubishiAcGetFan(MitsubishiProtocol *Mitsubishi_) {
  uint8_t fan = Mitsubishi_->Fan;
  if (fan == kMitsubishiAcFanMax) {
      return kMitsubishiAcFanSilent;
  }
  return fan;
}

uint8_t mitsubishiAcGetMode(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Mode;
}

void mitsubishiAcSetMode(MitsubishiProtocol *Mitsubishi_, const uint8_t mode) {
  switch (mode) {
    case kMitsubishiAcAuto: Mitsubishi_->raw[8] = 0x30; break;
    case kMitsubishiAcCool: Mitsubishi_->raw[8] = 0x36; break;
    case kMitsubishiAcDry:  Mitsubishi_->raw[8] = 0x32; break;
    case kMitsubishiAcHeat: Mitsubishi_->raw[8] = 0x30; break;
    case kMitsubishiAcFan:  Mitsubishi_->raw[8] = 0x37; break;
    default:
      Mitsubishi_->raw[8] = 0x30;
      Mitsubishi_->Mode = kMitsubishiAcAuto;
      return;
  }
  Mitsubishi_->Mode = mode;
  if (mode != kMitsubishiAcHeat) {
      mitsubishiAcSetISave10C(Mitsubishi_, false);
  }
}

void mitsubishiAcSetISave10C(MitsubishiProtocol *Mitsubishi_, const bool state) {
  if (state) {
    mitsubishiAcSetMode(Mitsubishi_, kMitsubishiAcHeat);
    mitsubishiAcSetTemp(Mitsubishi_, kMitsubishiAcMinTemp);
  }
  Mitsubishi_->iSave10C = state;
}

bool mitsubishiAcGetISave10C(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->iSave10C;
}

void mitsubishiAcSetISee(MitsubishiProtocol *Mitsubishi_, const bool state) {
  Mitsubishi_->ISee = state;
}
bool mitsubishiAcGetISee(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->ISee;
}

void mitsubishiAcSetEcocool(MitsubishiProtocol *Mitsubishi_, const bool state) {
  Mitsubishi_->Ecocool = state;
}
bool mitsubishiAcGetEcocool(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Ecocool;
}

void mitsubishiAcSetAbsenseDetect(MitsubishiProtocol *Mitsubishi_, const bool state) {
  Mitsubishi_->AbsenseDetect = state;
}
bool mitsubishiAcGetAbsenseDetect(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->AbsenseDetect;
}

void mitsubishiAcSetDirectIndirect(MitsubishiProtocol *Mitsubishi_, const uint8_t mode) {
  if (Mitsubishi_->ISee) {
    Mitsubishi_->DirectIndirect = MIN(mode, (uint8_t)kMitsubishiAcDirect);
  } else {
    Mitsubishi_->DirectIndirect = 0;
  }
}
uint8_t mitsubishiAcGetDirectIndirect(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->DirectIndirect;
}

void mitsubishiAcSetNaturalFlow(MitsubishiProtocol *Mitsubishi_, const bool state) {
  Mitsubishi_->NaturalFlow = state;
}
bool mitsubishiAcGetNaturalFlow(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->NaturalFlow;
}

void mitsubishiAcSetVane(MitsubishiProtocol *Mitsubishi_, const uint8_t position) {
  uint8_t pos = MIN(position, (uint8_t)kMitsubishiAcVaneAutoMove);
  Mitsubishi_->VaneBit = 1;
  Mitsubishi_->Vane = pos;
}
uint8_t mitsubishiAcGetVane(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Vane;
}

void mitsubishiAcSetVaneLeft(MitsubishiProtocol *Mitsubishi_, const uint8_t position) {
  Mitsubishi_->VaneLeft = MIN(position, (uint8_t)kMitsubishiAcVaneAutoMove);
}
uint8_t mitsubishiAcGetVaneLeft(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->VaneLeft;
}

void mitsubishiAcSetWideVane(MitsubishiProtocol *Mitsubishi_, const uint8_t position) {
  Mitsubishi_->WideVane = MIN(position, (uint8_t)kMitsubishiAcWideVaneAuto);
}
uint8_t mitsubishiAcGetWideVane(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->WideVane;
}

uint8_t mitsubishiAcGetClock(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Clock;
}
void mitsubishiAcSetClock(MitsubishiProtocol *Mitsubishi_, const uint8_t clock) {
  Mitsubishi_->Clock = clock;
}
uint8_t mitsubishiAcGetStartClock(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->StartClock;
}
void mitsubishiAcSetStartClock(MitsubishiProtocol *Mitsubishi_, const uint8_t clock) {
  Mitsubishi_->StartClock = clock;
}
uint8_t mitsubishiAcGetStopClock(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->StopClock;
}
void mitsubishiAcSetStopClock(MitsubishiProtocol *Mitsubishi_, const uint8_t clock) {
  Mitsubishi_->StopClock = clock;
}
uint8_t mitsubishiAcGetTimer(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->Timer;
}
void mitsubishiAcSetTimer(MitsubishiProtocol *Mitsubishi_, const uint8_t timer) {
  Mitsubishi_->Timer = timer;
}

bool mitsubishiAcGetWeeklyTimerEnabled(MitsubishiProtocol *Mitsubishi_) {
  return Mitsubishi_->WeeklyTimer;
}
void mitsubishiAcSetWeeklyTimerEnabled(MitsubishiProtocol *Mitsubishi_, const bool on) {
  Mitsubishi_->WeeklyTimer = on;
}

uint8_t mitsubishiAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kMitsubishiAcCool;
    case kHeatOpMode: return kMitsubishiAcHeat;
    case kDryOpMode:  return kMitsubishiAcDry;
    case kFanOpMode:  return kMitsubishiAcFan;
    default:          return kMitsubishiAcAuto;
  }
}

uint8_t mitsubishiAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kMitsubishiAcFanSilent;
    case kLowFanSpeed:    return kMitsubishiAcFanRealMax - 3;
    case kMediumFanSpeed: return kMitsubishiAcFanRealMax - 2;
    case kHighFanSpeed:   return kMitsubishiAcFanRealMax - 1;
    case kMaxFanSpeed:    return kMitsubishiAcFanRealMax;
    default:              return kMitsubishiAcFanAuto;
  }
}

uint8_t mitsubishiAcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kMitsubishiAcVaneHighest;
    case kHighSwingV:    return kMitsubishiAcVaneHigh;
    case kMiddleSwingV:  return kMitsubishiAcVaneMiddle;
    case kLowSwingV:     return kMitsubishiAcVaneLow;
    case kLowestSwingV:  return kMitsubishiAcVaneLowest;
    case kAutoSwingV:    return kMitsubishiAcVaneSwing;
    default:             return kMitsubishiAcVaneAuto;
  }
}

uint8_t mitsubishiAcConvertSwingH(const swingh_t position) {
  switch (position) {
    case kLeftMaxSwingH:  return kMitsubishiAcWideVaneLeftMax;
    case kLeftSwingH:     return kMitsubishiAcWideVaneLeft;
    case kMiddleSwingH:   return kMitsubishiAcWideVaneMiddle;
    case kRightSwingH:    return kMitsubishiAcWideVaneRight;
    case kRightMaxSwingH: return kMitsubishiAcWideVaneRightMax;
    case kWideSwingH:     return kMitsubishiAcWideVaneWide;
    case kAutoSwingH:     return kMitsubishiAcWideVaneAuto;
    default:              return kMitsubishiAcWideVaneMiddle;
  }
}

opmode_t mitsubishiAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kMitsubishiAcCool: return kCoolOpMode;
    case kMitsubishiAcHeat: return kHeatOpMode;
    case kMitsubishiAcDry:  return kDryOpMode;
    case kMitsubishiAcFan:  return kFanOpMode;
    default:                return kAutoOpMode;
  }
}

fanspeed_t mitsubishiAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kMitsubishiAcFanRealMax:     return kMaxFanSpeed;
    case kMitsubishiAcFanRealMax - 1: return kHighFanSpeed;
    case kMitsubishiAcFanRealMax - 2: return kMediumFanSpeed;
    case kMitsubishiAcFanRealMax - 3: return kLowFanSpeed;
    case kMitsubishiAcFanSilent:      return kMinFanSpeed;
    default:                          return kAutoFanSpeed;
  }
}

swingv_t mitsubishiAcToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kMitsubishiAcVaneHighest: return kHighestSwingV;
    case kMitsubishiAcVaneHigh:    return kHighSwingV;
    case kMitsubishiAcVaneMiddle:  return kMiddleSwingV;
    case kMitsubishiAcVaneLow:     return kLowSwingV;
    case kMitsubishiAcVaneLowest:  return kLowestSwingV;
    case kMitsubishiAcVaneAuto:    return kOffSwingV;
    default:                       return kAutoSwingV;
  }
}

swingh_t mitsubishiAcToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kMitsubishiAcWideVaneLeftMax:  return kLeftMaxSwingH;
    case kMitsubishiAcWideVaneLeft:     return kLeftSwingH;
    case kMitsubishiAcWideVaneMiddle:   return kMiddleSwingH;
    case kMitsubishiAcWideVaneRight:    return kRightSwingH;
    case kMitsubishiAcWideVaneRightMax: return kRightMaxSwingH;
    case kMitsubishiAcWideVaneWide:     return kWideSwingH;
    default:                            return kAutoSwingH;
  }
}

state_t mitsubishiAcToCommon(MitsubishiProtocol *Mitsubishi_) {
  state_t result = state_t_init;
  result.protocol = MITSUBISHI_AC;
  result.model = -1;
  result.power = Mitsubishi_->Power;
  result.mode = mitsubishiAcToCommonMode(Mitsubishi_->Mode);
  result.celsius = true;
  result.degrees = mitsubishiAcGetTemp(Mitsubishi_);
  result.fanspeed = mitsubishiAcToCommonFanSpeed(mitsubishiAcGetFan(Mitsubishi_));
  result.swingv = mitsubishiAcToCommonSwingV(Mitsubishi_->Vane);
  result.swingh = mitsubishiAcToCommonSwingH(Mitsubishi_->WideVane);
  result.quiet = mitsubishiAcGetFan(Mitsubishi_) == kMitsubishiAcFanSilent;
  result.turbo = false;
  result.clean = false;
  result.econo = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void mitsubishiAcToString(MitsubishiProtocol *Mitsubishi_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Mitsubishi_->Power, kPowerStr, false);
  addModeToString(buf, cap, Mitsubishi_->Mode, kMitsubishiAcAuto, kMitsubishiAcCool,
                  kMitsubishiAcHeat, kMitsubishiAcDry, kMitsubishiAcFan);
  addTempToString(buf, cap, (uint8_t)mitsubishiAcGetTemp(Mitsubishi_), true, true);
  addFanToString(buf, cap, mitsubishiAcGetFan(Mitsubishi_), kMitsubishiAcFanRealMax,
                 kMitsubishiAcFanRealMax - 3, kMitsubishiAcFanAuto,
                 kMitsubishiAcFanQuiet, kMitsubishiAcFanRealMax - 2,
                 kMitsubishiAcFanRealMax);
  addSwingVToString(buf, cap, Mitsubishi_->Vane, kMitsubishiAcVaneAuto,
                    kMitsubishiAcVaneHighest, kMitsubishiAcVaneHigh,
                    kMitsubishiAcVaneAuto, kMitsubishiAcVaneMiddle,
                    kMitsubishiAcVaneAuto, kMitsubishiAcVaneLow,
                    kMitsubishiAcVaneLowest, kMitsubishiAcVaneAuto,
                    kMitsubishiAcVaneSwing, kMitsubishiAcVaneAuto,
                    kMitsubishiAcVaneAuto);
  addSwingHToString(buf, cap, Mitsubishi_->WideVane, kMitsubishiAcWideVaneAuto,
                    kMitsubishiAcWideVaneLeftMax, kMitsubishiAcWideVaneLeft,
                    kMitsubishiAcWideVaneMiddle, kMitsubishiAcWideVaneRight,
                    kMitsubishiAcWideVaneRightMax, kMitsubishiAcWideVaneAuto,
                    kMitsubishiAcWideVaneAuto, kMitsubishiAcWideVaneAuto,
                    kMitsubishiAcWideVaneAuto, kMitsubishiAcWideVaneWide);
  addLabeledString(buf, cap, "", kClockStr, true);
  minsToString(buf, cap, Mitsubishi_->Clock * 10);
  addLabeledString(buf, cap, "", kOnTimerStr, true);
  minsToString(buf, cap, Mitsubishi_->StartClock * 10);
  addLabeledString(buf, cap, "", kOffTimerStr, true);
  minsToString(buf, cap, Mitsubishi_->StopClock * 10);
  addIntToString(buf, cap, Mitsubishi_->Timer, kTimerStr, true);
  addBoolToString(buf, cap, Mitsubishi_->WeeklyTimer, kWeeklyTimerStr, true);
  addBoolToString(buf, cap, Mitsubishi_->iSave10C, k10CHeatStr, true);
  addBoolToString(buf, cap, Mitsubishi_->ISee, kISeeStr, true);
  addBoolToString(buf, cap, Mitsubishi_->Ecocool, kEconoStr, true);
  addBoolToString(buf, cap, Mitsubishi_->AbsenseDetect, kAbsenseDetectStr, true);
  addIntToString(buf, cap, Mitsubishi_->DirectIndirect, kDirectIndirectModeStr, true);
  addBoolToString(buf, cap, Mitsubishi_->NaturalFlow, kFreshStr, true);
}

void mitsubishi136Checksum(Mitsubishi136Protocol *Mitsubishi136_) {
  for (uint8_t i = 0; i < 6; i++) {
    Mitsubishi136_->raw[kMitsubishi136PowerByte + 6 + i] =
        ~Mitsubishi136_->raw[kMitsubishi136PowerByte + i];
  }
}

void mitsubishi136StateReset(Mitsubishi136Protocol *Mitsubishi136_) {
  static const uint8_t kReset[kMitsubishi136StateLength] = {
      0x23, 0xCB, 0x26, 0x21, 0x00, 0x40, 0xC2, 0xC7, 0x04};
  memcpy(Mitsubishi136_->raw, kReset, kMitsubishi136StateLength);
}

void IRMitsubishi136(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                     const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void mitsubishi136Begin(void) {  }

void mitsubishi136Send(ir_send_ctx_t *sctx, Mitsubishi136Protocol *Mitsubishi136_,
                       const uint16_t repeat) {
  uint8_t tmp[kMitsubishi136StateLength];

  mitsubishi136GetRaw(Mitsubishi136_, tmp);

  sendMitsubishi136(sctx, tmp,
                    kMitsubishi136StateLength, repeat);
}

void mitsubishi136GetRaw(Mitsubishi136Protocol *Mitsubishi136_, uint8_t *output) {
  mitsubishi136Checksum(Mitsubishi136_);

  memcpy(output, Mitsubishi136_->raw, kMitsubishi136StateLength);
}

void mitsubishi136SetRaw(Mitsubishi136Protocol *Mitsubishi136_,
                         const uint8_t *data) {
  memcpy(Mitsubishi136_->raw, data, kMitsubishi136StateLength);
}

void mitsubishi136On(Mitsubishi136Protocol *Mitsubishi136_)  {
  mitsubishi136SetPower(Mitsubishi136_, true);
}
void mitsubishi136Off(Mitsubishi136Protocol *Mitsubishi136_) {
  mitsubishi136SetPower(Mitsubishi136_, false);
}

void mitsubishi136SetPower(Mitsubishi136Protocol *Mitsubishi136_,
                           const bool on) {
  Mitsubishi136_->Power = on;
}
bool mitsubishi136GetPower(Mitsubishi136Protocol *Mitsubishi136_) {
  return Mitsubishi136_->Power;
}

void mitsubishi136SetTemp(Mitsubishi136Protocol *Mitsubishi136_,
                          const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kMitsubishi136MinTemp, degrees);
  temp = MIN((uint8_t)kMitsubishi136MaxTemp, temp);
  Mitsubishi136_->Temp = temp - (uint8_t)kMitsubishiAcMinTemp;
}

uint8_t mitsubishi136GetTemp(Mitsubishi136Protocol *Mitsubishi136_) {
  return Mitsubishi136_->Temp + (uint8_t)kMitsubishiAcMinTemp;
}

void mitsubishi136SetFan(Mitsubishi136Protocol *Mitsubishi136_,
                         const uint8_t speed) {
  Mitsubishi136_->Fan = MIN(speed, (uint8_t)kMitsubishi136FanMax);
}

uint8_t mitsubishi136GetFan(Mitsubishi136Protocol *Mitsubishi136_) {
  return Mitsubishi136_->Fan;
}
uint8_t mitsubishi136GetMode(Mitsubishi136Protocol *Mitsubishi136_) {
  return Mitsubishi136_->Mode;
}

void mitsubishi136SetMode(Mitsubishi136Protocol *Mitsubishi136_,
                          const uint8_t mode) {
  switch (mode) {
    case kMitsubishi136Fan:
    case kMitsubishi136Cool:
    case kMitsubishi136Heat:
    case kMitsubishi136Auto:
    case kMitsubishi136Dry:
      Mitsubishi136_->Mode = mode;
      break;
    default:
      Mitsubishi136_->Mode = kMitsubishi136Auto;
  }
}

void mitsubishi136SetSwingV(Mitsubishi136Protocol *Mitsubishi136_,
                            const uint8_t position) {
  switch (position) {
    case kMitsubishi136SwingVLowest:
    case kMitsubishi136SwingVLow:
    case kMitsubishi136SwingVHigh:
    case kMitsubishi136SwingVHighest:
    case kMitsubishi136SwingVAuto:
      Mitsubishi136_->SwingV = position;
      break;
    default:
      Mitsubishi136_->SwingV = kMitsubishi136SwingVAuto;
  }
}

uint8_t mitsubishi136GetSwingV(Mitsubishi136Protocol *Mitsubishi136_) {
  return Mitsubishi136_->SwingV;
}

bool mitsubishi136GetQuiet(Mitsubishi136Protocol *Mitsubishi136_) {
  return Mitsubishi136_->Fan == kMitsubishi136FanQuiet;
}

void mitsubishi136SetQuiet(Mitsubishi136Protocol *Mitsubishi136_,
                           const bool on) {
  if (on) {
      mitsubishi136SetFan(Mitsubishi136_, kMitsubishi136FanQuiet);
  }
  else if (mitsubishi136GetQuiet(Mitsubishi136_)) {
    mitsubishi136SetFan(Mitsubishi136_, kMitsubishi136FanLow);
  }
}

uint8_t mitsubishi136ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kMitsubishi136Cool;
    case kHeatOpMode: return kMitsubishi136Heat;
    case kDryOpMode:  return kMitsubishi136Dry;
    case kFanOpMode:  return kMitsubishi136Fan;
    default:          return kMitsubishi136Auto;
  }
}

uint8_t mitsubishi136ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed: return kMitsubishi136FanMin;
    case kLowFanSpeed: return kMitsubishi136FanLow;
    case kHighFanSpeed:
    case kMaxFanSpeed: return kMitsubishi136FanMax;
    default:           return kMitsubishi136FanMed;
  }
}

uint8_t mitsubishi136ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kMitsubishi136SwingVHighest;
    case kHighSwingV:
    case kMiddleSwingV:  return kMitsubishi136SwingVHigh;
    case kLowSwingV:     return kMitsubishi136SwingVLow;
    case kLowestSwingV:  return kMitsubishi136SwingVLowest;
    default:             return kMitsubishi136SwingVAuto;
  }
}

opmode_t mitsubishi136ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kMitsubishi136Cool: return kCoolOpMode;
    case kMitsubishi136Heat: return kHeatOpMode;
    case kMitsubishi136Dry:  return kDryOpMode;
    case kMitsubishi136Fan:  return kFanOpMode;
    default:                 return kAutoOpMode;
  }
}

fanspeed_t mitsubishi136ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kMitsubishi136FanMax: return kMaxFanSpeed;
    case kMitsubishi136FanMed: return kMediumFanSpeed;
    case kMitsubishi136FanLow: return kLowFanSpeed;
    case kMitsubishi136FanMin: return kMinFanSpeed;
    default:                   return kMediumFanSpeed;
  }
}

swingv_t mitsubishi136ToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kMitsubishi136SwingVHighest: return kHighestSwingV;
    case kMitsubishi136SwingVHigh:    return kHighSwingV;
    case kMitsubishi136SwingVLow:     return kLowSwingV;
    case kMitsubishi136SwingVLowest:  return kLowestSwingV;
    default:                          return kAutoSwingV;
  }
}

state_t mitsubishi136ToCommon(Mitsubishi136Protocol *Mitsubishi136_) {
  state_t result = state_t_init;
  result.protocol = MITSUBISHI136;
  result.model = -1;
  result.power = Mitsubishi136_->Power;
  result.mode = mitsubishi136ToCommonMode(Mitsubishi136_->Mode);
  result.celsius = true;
  result.degrees = mitsubishi136GetTemp(Mitsubishi136_);
  result.fanspeed = mitsubishi136ToCommonFanSpeed(Mitsubishi136_->Fan);
  result.swingv = mitsubishi136ToCommonSwingV(Mitsubishi136_->SwingV);
  result.quiet = mitsubishi136GetQuiet(Mitsubishi136_);
  result.swingh = kOffSwingH;
  result.turbo = false;
  result.clean = false;
  result.econo = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void mitsubishi136ToString(Mitsubishi136Protocol *Mitsubishi136_,
                           char *buf, size_t cap) {
  addBoolToString(buf, cap, Mitsubishi136_->Power, kPowerStr, false);
  addModeToString(buf, cap, Mitsubishi136_->Mode, kMitsubishi136Auto,
                  kMitsubishi136Cool, kMitsubishi136Heat, kMitsubishi136Dry,
                  kMitsubishi136Fan);
  addTempToString(buf, cap, mitsubishi136GetTemp(Mitsubishi136_), true, true);
  addFanToString(buf, cap, Mitsubishi136_->Fan, kMitsubishi136FanMax,
                 kMitsubishi136FanLow, kMitsubishi136FanMax,
                 kMitsubishi136FanQuiet, kMitsubishi136FanMed,
                 kMitsubishi136FanMax);
  addSwingVToString(buf, cap, Mitsubishi136_->SwingV, kMitsubishi136SwingVAuto,
                    kMitsubishi136SwingVHighest, kMitsubishi136SwingVHigh,
                    kMitsubishi136SwingVAuto, kMitsubishi136SwingVAuto,
                    kMitsubishi136SwingVAuto, kMitsubishi136SwingVLow,
                    kMitsubishi136SwingVLow, kMitsubishi136SwingVAuto,
                    kMitsubishi136SwingVAuto, kMitsubishi136SwingVAuto,
                    kMitsubishi136SwingVAuto);
  addBoolToString(buf, cap, mitsubishi136GetQuiet(Mitsubishi136_), kQuietStr,
                  true);
}

void mitsubishi112Checksum(Mitsubishi112Protocol *Mitsubishi112_) {
  Mitsubishi112_->Sum = sumBytes8(Mitsubishi112_->raw,
                                  kMitsubishi112StateLength - 1, 0);
}

void mitsubishi112StateReset(Mitsubishi112Protocol *Mitsubishi112_) {
  static const uint8_t kReset[kMitsubishi112StateLength] = {
      0x23, 0xCB, 0x26, 0x01, 0x00, 0x24, 0x03, 0x0B,
      0x10, 0x00, 0x00, 0x00, 0x30};
  memcpy(Mitsubishi112_->raw, kReset, kMitsubishi112StateLength);
}

void IRMitsubishi112(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                     const bool use_modulation) {
  (void)pin; (void)inverted; (void)use_modulation;
}

void mitsubishi112Begin(void) {  }

void mitsubishi112Send(ir_send_ctx_t *sctx, Mitsubishi112Protocol *Mitsubishi112_,
                       const uint16_t repeat) {
  uint8_t tmp[kMitsubishi112StateLength];

  mitsubishi112GetRaw(Mitsubishi112_, tmp);

  sendMitsubishi112(sctx, tmp,
                    kMitsubishi112StateLength, repeat);
}

void mitsubishi112GetRaw(Mitsubishi112Protocol *Mitsubishi112_, uint8_t *output) {
  mitsubishi112Checksum(Mitsubishi112_);

  memcpy(output, Mitsubishi112_->raw, kMitsubishi112StateLength);
}

void mitsubishi112SetRaw(Mitsubishi112Protocol *Mitsubishi112_,
                         const uint8_t *data) {
  memcpy(Mitsubishi112_->raw, data, kMitsubishi112StateLength);
}

void mitsubishi112On(Mitsubishi112Protocol *Mitsubishi112_)  {
  mitsubishi112SetPower(Mitsubishi112_, true);
}
void mitsubishi112Off(Mitsubishi112Protocol *Mitsubishi112_) {
  mitsubishi112SetPower(Mitsubishi112_, false);
}

void mitsubishi112SetPower(Mitsubishi112Protocol *Mitsubishi112_,
                           const bool on) {
  Mitsubishi112_->Power = on;
}
bool mitsubishi112GetPower(Mitsubishi112Protocol *Mitsubishi112_) {
  return Mitsubishi112_->Power;
}

void mitsubishi112SetTemp(Mitsubishi112Protocol *Mitsubishi112_,
                          const uint8_t degrees) {
  uint8_t temp = MAX((uint8_t)kMitsubishi112MinTemp, degrees);
  temp = MIN((uint8_t)kMitsubishi112MaxTemp, temp);
  Mitsubishi112_->Temp = (uint8_t)kMitsubishiAcMaxTemp - temp;
}

uint8_t mitsubishi112GetTemp(Mitsubishi112Protocol *Mitsubishi112_) {
  return (uint8_t)kMitsubishiAcMaxTemp - Mitsubishi112_->Temp;
}

void mitsubishi112SetFan(Mitsubishi112Protocol *Mitsubishi112_,
                         const uint8_t speed) {
  switch (speed) {
    case kMitsubishi112FanMin:
    case kMitsubishi112FanLow:
    case kMitsubishi112FanMed:
    case kMitsubishi112FanMax:
      Mitsubishi112_->Fan = speed;
      break;
    default:
      Mitsubishi112_->Fan = kMitsubishi112FanMax;
  }
}

uint8_t mitsubishi112GetFan(Mitsubishi112Protocol *Mitsubishi112_) {
  return Mitsubishi112_->Fan;
}
uint8_t mitsubishi112GetMode(Mitsubishi112Protocol *Mitsubishi112_) {
  return Mitsubishi112_->Mode;
}

void mitsubishi112SetMode(Mitsubishi112Protocol *Mitsubishi112_,
                          const uint8_t mode) {
  switch (mode) {
    case kMitsubishi112Cool:
    case kMitsubishi112Heat:
    case kMitsubishi112Auto:
    case kMitsubishi112Dry:
      Mitsubishi112_->Mode = mode;
      break;
    default:
      Mitsubishi112_->Mode = kMitsubishi112Auto;
  }
}

void mitsubishi112SetSwingV(Mitsubishi112Protocol *Mitsubishi112_,
                            const uint8_t position) {
  switch (position) {
    case kMitsubishi112SwingVLowest:
    case kMitsubishi112SwingVLow:
    case kMitsubishi112SwingVMiddle:
    case kMitsubishi112SwingVHigh:
    case kMitsubishi112SwingVHighest:
    case kMitsubishi112SwingVAuto:
      Mitsubishi112_->SwingV = position;
      break;
    default:
      Mitsubishi112_->SwingV = kMitsubishi112SwingVAuto;
  }
}

uint8_t mitsubishi112GetSwingV(Mitsubishi112Protocol *Mitsubishi112_) {
  return Mitsubishi112_->SwingV;
}

void mitsubishi112SetSwingH(Mitsubishi112Protocol *Mitsubishi112_,
                            const uint8_t position) {
  switch (position) {
    case kMitsubishi112SwingHLeftMax:
    case kMitsubishi112SwingHLeft:
    case kMitsubishi112SwingHMiddle:
    case kMitsubishi112SwingHRight:
    case kMitsubishi112SwingHRightMax:
    case kMitsubishi112SwingHWide:
    case kMitsubishi112SwingHAuto:
      Mitsubishi112_->SwingH = position;
      break;
    default:
      Mitsubishi112_->SwingH = kMitsubishi112SwingHAuto;
  }
}

uint8_t mitsubishi112GetSwingH(Mitsubishi112Protocol *Mitsubishi112_) {
  return Mitsubishi112_->SwingH;
}

bool mitsubishi112GetQuiet(Mitsubishi112Protocol *Mitsubishi112_) {
  return Mitsubishi112_->Fan == kMitsubishi112FanQuiet;
}

void mitsubishi112SetQuiet(Mitsubishi112Protocol *Mitsubishi112_,
                           const bool on) {
  if (on) {
      mitsubishi112SetFan(Mitsubishi112_, kMitsubishi112FanQuiet);
  }
  else if (mitsubishi112GetQuiet(Mitsubishi112_)) {
    mitsubishi112SetFan(Mitsubishi112_, kMitsubishi112FanLow);
  }
}

uint8_t mitsubishi112ConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kMitsubishi112Cool;
    case kHeatOpMode: return kMitsubishi112Heat;
    case kDryOpMode:  return kMitsubishi112Dry;
    default:          return kMitsubishi112Auto;
  }
}

uint8_t mitsubishi112ConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kMitsubishi112FanMin;
    case kLowFanSpeed:    return kMitsubishi112FanLow;
    case kMediumFanSpeed: return kMitsubishi112FanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kMitsubishi112FanMax;
    default:              return kMitsubishi112FanMed;
  }
}

uint8_t mitsubishi112ConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kMitsubishi112SwingVHighest;
    case kHighSwingV:    return kMitsubishi112SwingVHigh;
    case kMiddleSwingV:  return kMitsubishi112SwingVMiddle;
    case kLowSwingV:     return kMitsubishi112SwingVLow;
    case kLowestSwingV:  return kMitsubishi112SwingVLowest;
    default:             return kMitsubishi112SwingVAuto;
  }
}

uint8_t mitsubishi112ConvertSwingH(const swingh_t position) {
  switch (position) {
    case kLeftMaxSwingH:  return kMitsubishi112SwingHLeftMax;
    case kLeftSwingH:     return kMitsubishi112SwingHLeft;
    case kMiddleSwingH:   return kMitsubishi112SwingHMiddle;
    case kRightSwingH:    return kMitsubishi112SwingHRight;
    case kRightMaxSwingH: return kMitsubishi112SwingHRightMax;
    case kWideSwingH:     return kMitsubishi112SwingHWide;
    default:              return kMitsubishi112SwingHAuto;
  }
}

opmode_t mitsubishi112ToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kMitsubishi112Cool: return kCoolOpMode;
    case kMitsubishi112Heat: return kHeatOpMode;
    case kMitsubishi112Dry:  return kDryOpMode;
    default:                 return kAutoOpMode;
  }
}

fanspeed_t mitsubishi112ToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kMitsubishi112FanMax: return kMaxFanSpeed;
    case kMitsubishi112FanMed: return kMediumFanSpeed;
    case kMitsubishi112FanLow: return kLowFanSpeed;
    case kMitsubishi112FanMin: return kMinFanSpeed;
    default:                   return kMediumFanSpeed;
  }
}

swingv_t mitsubishi112ToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kMitsubishi112SwingVHighest: return kHighestSwingV;
    case kMitsubishi112SwingVHigh:    return kHighSwingV;
    case kMitsubishi112SwingVMiddle:  return kMiddleSwingV;
    case kMitsubishi112SwingVLow:     return kLowSwingV;
    case kMitsubishi112SwingVLowest:  return kLowestSwingV;
    default:                          return kAutoSwingV;
  }
}

swingh_t mitsubishi112ToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kMitsubishi112SwingHLeftMax:  return kLeftMaxSwingH;
    case kMitsubishi112SwingHLeft:     return kLeftSwingH;
    case kMitsubishi112SwingHMiddle:   return kMiddleSwingH;
    case kMitsubishi112SwingHRight:    return kRightSwingH;
    case kMitsubishi112SwingHRightMax: return kRightMaxSwingH;
    case kMitsubishi112SwingHWide:     return kWideSwingH;
    default:                           return kAutoSwingH;
  }
}

state_t mitsubishi112ToCommon(Mitsubishi112Protocol *Mitsubishi112_) {
  state_t result = state_t_init;
  result.protocol = MITSUBISHI112;
  result.model = -1;
  result.power = Mitsubishi112_->Power;
  result.mode = mitsubishi112ToCommonMode(Mitsubishi112_->Mode);
  result.celsius = true;
  result.degrees = mitsubishi112GetTemp(Mitsubishi112_);
  result.fanspeed = mitsubishi112ToCommonFanSpeed(Mitsubishi112_->Fan);
  result.swingv = mitsubishi112ToCommonSwingV(Mitsubishi112_->SwingV);
  result.swingh = mitsubishi112ToCommonSwingH(Mitsubishi112_->SwingH);
  result.quiet = mitsubishi112GetQuiet(Mitsubishi112_);
  result.econo = false;
  result.clock = -1;
  result.sleep = -1;
  result.turbo = false;
  result.clean = false;
  result.filter = false;
  result.light = false;
  result.beep = false;
  return result;
}

void mitsubishi112ToString(Mitsubishi112Protocol *Mitsubishi112_,
                           char *buf, size_t cap) {
  addBoolToString(buf, cap, Mitsubishi112_->Power, kPowerStr, false);
  addModeToString(buf, cap, Mitsubishi112_->Mode, kMitsubishi112Auto,
                  kMitsubishi112Cool, kMitsubishi112Heat, kMitsubishi112Dry,
                  kMitsubishi112Auto);
  addTempToString(buf, cap, mitsubishi112GetTemp(Mitsubishi112_), true, true);
  addFanToString(buf, cap, Mitsubishi112_->Fan, kMitsubishi112FanMax,
                 kMitsubishi112FanLow, kMitsubishi112FanMax,
                 kMitsubishi112FanQuiet, kMitsubishi112FanMed,
                 kMitsubishi112FanMax);
  addSwingVToString(buf, cap, Mitsubishi112_->SwingV, kMitsubishi112SwingVAuto,
                    kMitsubishi112SwingVHighest, kMitsubishi112SwingVHigh,
                    kMitsubishi112SwingVAuto, kMitsubishi112SwingVMiddle,
                    kMitsubishi112SwingVAuto, kMitsubishi112SwingVLow,
                    kMitsubishi112SwingVLowest, kMitsubishi112SwingVAuto,
                    kMitsubishi112SwingVAuto, kMitsubishi112SwingVAuto,
                    kMitsubishi112SwingVAuto);
  addSwingHToString(buf, cap, Mitsubishi112_->SwingH, kMitsubishi112SwingHAuto,
                    kMitsubishi112SwingHLeftMax, kMitsubishi112SwingHLeft,
                    kMitsubishi112SwingHMiddle, kMitsubishi112SwingHRight,
                    kMitsubishi112SwingHRightMax, kMitsubishi112SwingHAuto,
                    kMitsubishi112SwingHAuto, kMitsubishi112SwingHAuto,
                    kMitsubishi112SwingHAuto, kMitsubishi112SwingHWide);
  addBoolToString(buf, cap, mitsubishi112GetQuiet(Mitsubishi112_), kQuietStr,
                  true);
}
