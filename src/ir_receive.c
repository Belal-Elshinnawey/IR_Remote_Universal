// Copyright 2009 Ken Shirriff
// Copyright 2015 Mark Szabo
// Copyright 2015 Sebastien Warin
// Copyright 2017, 2019 David Conran
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "stdbool.h"
#include "ir_Send.h"
#include "ir_LG.h"
#include "ir_Samsung.h"
#include "ir_Daikin.h"
#include <stddef.h>
#include <stdio.h>



#define ONCE 0

void ir_set_recv_hal(ir_recv_ctx_t *rctx, ir_recv_hal_fn fn, void *user_ctx) {
  rctx->recv_hal = fn;
  rctx->hal_ctx = user_ctx;
}

bool ir_recv_pull(ir_recv_ctx_t *rctx, uint16_t *raw_buffer,
                  uint16_t buffer_size, uint16_t *out_length,
                  uint32_t timeout_ms) {
  if (rctx->recv_hal == NULL || raw_buffer == NULL || out_length == NULL) {
    return false;
  }
  return rctx->recv_hal(raw_buffer, buffer_size, out_length,
                        timeout_ms, rctx->hal_ctx) == 0;
}

void  IRrecv(ir_recv_ctx_t *rctx, const uint16_t recvpin, uint16_t *rawbuf,
               const uint16_t bufsize, const uint8_t timeout) {
  rctx->params.recvpin = recvpin;
  rctx->params.bufsize = bufsize;
  rctx->params.timeout = MIN(timeout, (uint8_t)kMaxTimeoutMs);
  rctx->params.rawbuf = rawbuf;
  rctx->params_save = NULL;
  rctx->recv_hal = NULL;
  rctx->hal_ctx = NULL;
#if DECODE_HASH
  rctx->unknown_threshold = kUnknownThreshold;
#endif
  rctx->tolerance = kTolerance;
}

void resume(ir_recv_ctx_t *rctx) {
  rctx->params.rcvstate = kIdleState;
  rctx->params.rawlen = 0;
  rctx->params.overflow = false;
}

void copyIrParams(volatile irparams_t *src, irparams_t *dst) {

  char *csrc = (char *)src;
  char *cdst = (char *)dst;

  uint16_t *dst_rawbuf_ptr;
  dst_rawbuf_ptr = dst->rawbuf;

  for (uint16_t i = 0; i < sizeof(irparams_t); i++) {
      cdst[i] = csrc[i];
  }

  dst->rawbuf = dst_rawbuf_ptr;

  for (uint16_t i = 0; i < dst->bufsize; i++) {
      dst->rawbuf[i] = src->rawbuf[i];
  }
}

uint16_t getBufSize(const ir_recv_ctx_t *rctx) { return rctx->params.bufsize; }

#if DECODE_HASH

void setUnknownThreshold(ir_recv_ctx_t *rctx, const uint16_t length) {
  rctx->unknown_threshold = length;
}
#endif

void setTolerance(ir_recv_ctx_t *rctx, const uint8_t percent) {
  rctx->tolerance = MIN(percent, (uint8_t)100);
}

uint8_t getTolerance(const ir_recv_ctx_t *rctx) { return rctx->tolerance; }

#if ENABLE_NOISE_FILTER_OPTION

void crudeNoiseFilter(const ir_recv_ctx_t *rctx, decode_results *results,
                      const uint16_t floor) {
  if (floor == 0) {
      return;
  }
  const uint16_t kTickFloor = floor / kRawTick;
  const uint16_t kBufSize = getBufSize(rctx);
  uint16_t offset = kStartOffset;
  while (offset < results->rawlen && offset + 2 < kBufSize) {
    uint16_t curr = results->rawbuf[offset];
    uint16_t next = results->rawbuf[offset + 1];
    uint16_t addition = curr + next;
    if (curr < kTickFloor) {

      for (uint16_t i = offset + 2; i <= results->rawlen && i < kBufSize; i++) {
        results->rawbuf[i - 2] = results->rawbuf[i];
      }
      if (offset > 1) {

        results->rawbuf[offset - 1] += addition;
      }
      results->rawlen -= 2;
    } else {
      offset++;
    }
  }
}
#endif

bool decode(ir_recv_ctx_t *rctx, decode_results *results, irparams_t *save,
                    uint8_t max_skip, uint16_t noise_floor) {

  if (rctx->params.rcvstate != kStopState) {
      return false;
  }

  if (!rctx->params.overflow) {
      rctx->params.rawbuf[rctx->params.rawlen] = 0;
  }

  bool resumed = false;

  if (save == NULL) {
      save = rctx->params_save;
  }

  if (save == NULL) {

#ifndef UNIT_TEST
    results->rawbuf = rctx->params.rawbuf;
    results->rawlen = rctx->params.rawlen;
    results->overflow = rctx->params.overflow;
#endif
  } else {
    copyIrParams(&rctx->params, save);
    resume(rctx);
    resumed = true;

    results->rawbuf = save->rawbuf;
    results->rawlen = save->rawlen;
    results->overflow = save->overflow;
  }

  results->decode_type = UNKNOWN;
  results->bits = 0;
  results->value = 0;
  results->address = 0;
  results->command = 0;
  results->repeat = false;

#if ENABLE_NOISE_FILTER_OPTION
  crudeNoiseFilter(rctx, results, noise_floor);
#endif

  for (uint16_t offset = kStartOffset;
       offset <= (max_skip * 2) + kStartOffset;
       offset += 2) {
#if DECODE_AIWA_RC_T501

    if (decodeAiwaRCT501(results, offset, kAiwaRcT501Bits, true)) {
        return true;
    }
#endif
#if DECODE_SANYO

    if (decodeSanyoLC7461(results, offset, kSanyoLC7461Bits, true)) {
        return true;
    }
#endif
#if DECODE_CARRIER_AC

    if (decodeCarrierAC(results, offset, kCarrierAcBits, true)) {
        return true;
    }
#endif
#if DECODE_PIONEER

    if (decodePioneer(results, offset, kPioneerBits, true)) {
        return true;
    }
#endif
#if DECODE_EPSON

  if (decodeEpson(results, offset, kEpsonBits, true)) {
      return true;
  }
#endif
#if DECODE_NEC

    if (decodeNEC(results, offset, kNECBits, true)) {
        return true;
    }
#endif
#if DECODE_MILESTAG2

    if (decodeMilestag2(results, offset, kMilesTag2MsgBits, true) ||
        decodeMilestag2(results, offset, kMilesTag2ShotBits, true)) {
        return true;
    }
#endif
#if DECODE_SONY

    if (decodeSony(results, offset, kSonyMinBits, false)) {
        return true;
    }
#endif
#if DECODE_MITSUBISHI

    if (decodeMitsubishi(results, offset, kMitsubishiBits, true)) {
        return true;
    }
#endif
#if DECODE_MITSUBISHI_AC

    if (decodeMitsubishiAC(results, offset, kMitsubishiACBits, false)) {
        return true;
    }
#endif
#if DECODE_MITSUBISHI2

    if (decodeMitsubishi2(results, offset, kMitsubishiBits, true)) {
        return true;
    }
#endif
#if DECODE_RC5

    if (decodeRC5(results, offset, kRC5XBits, true)) {
        return true;
    }
#endif
#if DECODE_RC6

    if (decodeRC6(results, offset, kRC6Mode0Bits, false)) {
        return true;
    }
#endif
#if DECODE_RCMM

    if (decodeRCMM(results, offset, kRCMMBits, false)) {
        return true;
    }
#endif
#if DECODE_FUJITSU_AC

    if (decodeFujitsuAC(results, offset, kFujitsuAcBits, false)) {
        return true;
    }
#endif
#if DECODE_DENON

    if (decodeDenon(results, offset, kDenon48Bits,true) ||
        decodeDenon(results, offset, kDenonBits,true) ||
        decodeDenon(results, offset, kDenonLegacyBits, true)) {
      return true;
    }
#endif
#if DECODE_PANASONIC

    if (decodePanasonic(results, offset, kPanasonicAc32Bits, false, kPanasonicManufacturer)) {
        return true;
    }
#endif
#if DECODE_LG

    if (decodeLG(results, offset, kLgBits, false)){
      return true;
    }

    if (decodeLG(results, offset, kLg32Bits, false)){
      return true;
    }
#endif
#if DECODE_GICABLE

    if (decodeGICable(results, offset, kGicableBits, true)) {
        return true;
    }
#endif
#if DECODE_JVC

    if (decodeJVC(results, offset, kJvcBits, true)) {
        return true;
    }
#endif
#if DECODE_SAMSUNG

    if (decodeSAMSUNG(results, offset, kSamsungBits, true)) {
        return true;
    }
#endif
#if DECODE_SAMSUNG36

    if (decodeSamsung36(results, offset, kSamsung36Bits, true)) {
        return true;
    }
#endif
#if DECODE_WHYNTER

    if (decodeWhynter(results, offset, kWhynterBits, true)) {
        return true;
    }
#endif
#if DECODE_DISH

    if (decodeDISH(results, offset, kDishBits, true)) {
        return true;
    }
#endif
#if DECODE_SHARP

    if (decodeSharp(results, offset,kSharpBits, true, true)) {
        return true;
    }
#endif
#if DECODE_BOSCH144

    if (decodeBosch144(results, offset, kBosch144Bits, true)) {
        return true;
    }
#endif
#if DECODE_COOLIX

    if (decodeCOOLIX(results, offset, kCoolixBits, true)) {
        return true;
    }
#endif
#if DECODE_NIKAI

    if (decodeNikai(results, offset, kNikaiBits, true)) {
        return true;
    }
#endif
#if DECODE_KELVINATOR

    if (decodeKelvinator(results, offset, kKelvinatorBits, true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN

    if (decodeDaikin(results, offset, kDaikinBits, true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN2

    if (decodeDaikin2(results, offset,kDaikin2Bits,true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN216

    if (decodeDaikin216(results, offset,kDaikin216Bits,true)) {
        return true;
    }
#endif
#if DECODE_TOSHIBA_AC

    if (decodeToshibaAC(results, offset,kToshibaACBits,true)) {
        return true;
    }

    if (decodeToshibaAC(results, offset, kToshibaACBitsLong,true)) {
        return true;
    }

    if (decodeToshibaAC(results, offset, kToshibaACBitsShort,true)) {
        return true;
    }
#endif
#if DECODE_MIDEA

    if (decodeMidea(results, offset,kMideaBits,true)) {
        return true;
    }
#endif
#if DECODE_MAGIQUEST

    if (decodeMagiQuest(results, offset,kMagiquestBits,true)) {
        return true;
    }
#endif

#if DECODE_NEC

    if (decodeNEC(results, offset, kNECBits, false)) {
      results->decode_type = NEC_LIKE;
      return true;
    }
#endif
#if DECODE_LASERTAG

    if (decodeLasertag(results, offset,kLasertagBits,true)) {
        return true;
    }
#endif
#if DECODE_GREE

    if (decodeGree(results, offset,kGreeBits,true)) {
        return true;
    }
#endif
#if DECODE_HAIER_AC

    if (decodeHaierAC(results, offset,kHaierACBits,true)) {
        return true;
    }
#endif
#if DECODE_HAIER_AC_YRW02

    if (decodeHaierACYRW02(results, offset, kHaierACYRW02Bits, true)) {
        return true;
    }
#endif
#if DECODE_HAIER_AC176

    if (decodeHaierAC176(results, offset,kHaierAC176Bits,true)) {
        return true;
    }
#endif
#if DECODE_HITACHI_AC424

    if (decodeHitachiAc424(results, offset, kHitachiAc424Bits,true)) {
        return true;
    }
#endif
#if DECODE_MITSUBISHI136

    if (decodeMitsubishi136(results, offset,kMitsubishi136Bits,true)) {
        return true;
    }
#endif
#if DECODE_HITACHI_AC3

    if (decodeHitachiAc3(results, offset, kHitachiAc3Bits,true) ||
        decodeHitachiAc3(results, offset, kHitachiAc3Bits - 4 * 8,true) ||
        decodeHitachiAc3(results, offset, kHitachiAc3Bits - 6 * 8,true) ||
        decodeHitachiAc3(results, offset, kHitachiAc3MinBits + 2 * 8,true) ||
        decodeHitachiAc3(results, offset, kHitachiAc3MinBits,true)) {
      return true;
    }
#endif
#if DECODE_HITACHI_AC344

    if (decodeHitachiAC(results, offset, kHitachiAc344Bits, true, false)) {
      return true;
    }
#endif
#if DECODE_HITACHI_AC264

    if (decodeHitachiAC(results, offset, kHitachiAc264Bits, true, false)) {
      return true;
    }
#endif
#if DECODE_HITACHI_AC296

    if (decodeHitachiAc296(results, offset, kHitachiAc296Bits, true)) {
      return true;
    }
#endif
#if DECODE_HITACHI_AC2

    if (decodeHitachiAC(results, offset, kHitachiAc2Bits,true,true)) {
        return true;
    }
#endif
#if DECODE_HITACHI_AC

    if (decodeHitachiAC(results, offset, kHitachiAcBits,true,true)) {
        return true;
    }
#endif
#if DECODE_HITACHI_AC1

    if (decodeHitachiAC(results, offset, kHitachiAc1Bits,true,true)) {
        return true;
    }
#endif
#if DECODE_WHIRLPOOL_AC

    if (decodeWhirlpoolAC(results, offset,kWhirlpoolAcBits,true)) {
        return true;
    }
#endif
#if DECODE_SAMSUNG_AC

    if (decodeSamsungAC(results, offset, kSamsungAcExtendedBits,true)){
      return true;
    }

    if (decodeSamsungAC(results, offset, kSamsungAcBits,true)){
      return true;
    }
#endif
#if DECODE_ELECTRA_AC

    if (decodeElectraAC(results, offset,kElectraAcBits,true)) {
        return true;
    }
#endif
#if DECODE_PANASONIC_AC

    if (decodePanasonicAC(results, offset,kPanasonicAcBits,true)) {
        return true;
    }

    if (decodePanasonicAC(results, offset, kPanasonicAcShortBits,true)) {
        return true;
    }
#endif
#if DECODE_LUTRON

    if (decodeLutron(results, offset,kLutronBits,true)) {
        return true;
    }
#endif
#if DECODE_MWM

    if (decodeMWM(results, offset,24,true)) {
        return true;
    }
#endif
#if DECODE_VESTEL_AC

    if (decodeVestelAc(results, offset,kVestelAcBits,true)) {
        return true;
    }
#endif
#if DECODE_MITSUBISHI112 || DECODE_TCL112AC

    if (decodeMitsubishi112(results, offset,kMitsubishi112Bits,true)) {
        return true;
    }
#endif
#if DECODE_TECO

    if (decodeTeco(results, offset,kTecoBits, false)) {
        return true;
    }
#endif
#if DECODE_LEGOPF

    if (decodeLegoPf(results, offset,kLegoPfBits,true)) {
        return true;
    }
#endif
#if DECODE_MITSUBISHIHEAVY

    if (decodeMitsubishiHeavy(results, offset, kMitsubishiHeavy152Bits,true)) {
      return true;
    }

    if (decodeMitsubishiHeavy(results, offset, kMitsubishiHeavy88Bits,true)) {
      return true;
    }
#endif
#if DECODE_ARGO

    if (decodeArgo(results, offset, kArgoBits, true)) {
        return true;
    }
#endif
#if DECODE_SHARP_AC

    if (decodeSharpAc(results, offset, kSharpAcBits, true)) {
        return true;
    }
#endif
#if DECODE_GOODWEATHER

    if (decodeGoodweather(results, offset, kGoodweatherBits, true)) {
        return true;
    }
#endif
#if DECODE_INAX

    if (decodeInax(results, offset,kInaxBits,true)) {
        return true;
    }
#endif
#if DECODE_TROTEC

    if (decodeTrotec(results, offset, kTrotecBits, true)) {
        return true;
    }
#endif
#if DECODE_TROTEC_3550

    if (decodeTrotec3550(results, offset, kTrotecBits, true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN160

    if (decodeDaikin160(results, offset, kDaikin160Bits, true)) {
        return true;
    }
#endif
#if DECODE_NEOCLIMA

    if (decodeNeoclima(results, offset, kNeoclimaBits,true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN176

    if (decodeDaikin176(results, offset,kDaikin176Bits,true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN128

    if (decodeDaikin128(results, offset,kDaikin128Bits,true)) {
        return true;
    }
#endif
#if DECODE_AMCOR

    if (decodeAmcor(results, offset,kAmcorBits,true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN152

    if (decodeDaikin152(results, offset,kDaikin152Bits,true)) {
        return true;
    }
#endif
#if DECODE_SYMPHONY

    if (decodeSymphony(results, offset,kSymphonyBits,true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN64

    if (decodeDaikin64(results, offset,kDaikin64Bits,true)) {
        return true;
    }
#endif
#if DECODE_AIRWELL

    if (decodeAirwell(results, offset,kAirwellBits,true)) {
        return true;
    }
#endif
#if DECODE_DELONGHI_AC

    if (decodeDelonghiAc(results, offset,kDelonghiAcBits,true)) {
        return true;
    }
#endif
#if DECODE_DOSHISHA

    if (decodeDoshisha(results, offset,kDoshishaBits,true)) {
        return true;
    }
#endif
#if DECODE_TRUMA

    if (decodeTruma(results, offset,kTrumaBits,true)) {
        return true;
    }
#endif
#if DECODE_MULTIBRACKETS

    if (decodeMultibrackets(results, offset,kMultibracketsBits,true)) {
        return true;
    }
#endif
#if DECODE_CARRIER_AC40

    if (decodeCarrierAC40(results, offset,kCarrierAc40Bits,true)) {
        return true;
    }
#endif
#if DECODE_CARRIER_AC64

    if (decodeCarrierAC64(results, offset,kCarrierAc64Bits,true)) {
        return true;
    }
#endif
#if DECODE_TECHNIBEL_AC

    if (decodeTechnibelAc(results, offset,kTechnibelAcBits,true)) {
        return true;
    }
#endif
#if DECODE_CORONA_AC

    if (decodeCoronaAc(results, offset,kCoronaAcBitsShort,true)) {
        return true;
    }
#endif
#if DECODE_MIDEA24

    if (decodeMidea24(results, offset,kMidea24Bits,true)) {
        return true;
    }
#endif
#if DECODE_ZEPEAL

    if (decodeZepeal(results, offset,kZepealBits, true)) {
        return true;
    }
#endif
#if DECODE_SANYO_AC

    if (decodeSanyoAc(results, offset,kSanyoAcBits,true)) {
        return true;
    }
#endif
#if DECODE_VOLTAS

  if (decodeVoltas(results,kStartOffset,kVoltasBits,true)) {
      return true;
  }
#endif
#if DECODE_METZ

    if (decodeMetz(results, offset,kMetzBits ,true)) {
        return true;
    }
#endif
#if DECODE_TRANSCOLD

    if (decodeTranscold(results, offset,kTranscoldBits,true)) {
        return true;
    }
#endif
#if DECODE_MIRAGE

    if (decodeMirage(results, offset,kMirageBits,true)) {
        return true;
    }
#endif
#if DECODE_ELITESCREENS

    if (decodeElitescreens(results, offset, kEliteScreensBits, true)) {
        return true;
    }
#endif
#if DECODE_PANASONIC_AC32

    if (decodePanasonicAC32(results, offset, kPanasonicAc32Bits,true)) {
        return true;
    }

    if (decodePanasonicAC32(results, offset, kPanasonicAc32Bits / 2,true)) {
      return true;
    }
#endif
#if DECODE_ECOCLIM

    if (decodeEcoclim(results, offset, kEcoclimBits, true) ||
        decodeEcoclim(results, offset, kEcoclimShortBits, true)) {
        return true;
    }
#endif
#if DECODE_XMP

    if (decodeXmp(results, offset, kXmpBits,true)) {
        return true;
    }
#endif
#if DECODE_TEKNOPOINT

    if (decodeTeknopoint(results, offset, kTeknopointBits, true)) {
        return true;
    }
#endif
#if DECODE_KELON168

    if (decodeKelon168(results, offset, kKelon168Bits, true)) {
        return true;
    }
#endif
#if DECODE_KELON

    if (decodeKelon(results, offset, kKelonBits, true)) {
        return true;
    }
#endif
#if DECODE_SANYO_AC88

    if (decodeSanyoAc88(results, offset,kSanyoAc88Bits, true)) {
        return true;
    }
#endif
#if DECODE_BOSE

    if (decodeBose(results, offset, kBoseBits, true)) {
        return true;
    }
#endif
#if DECODE_ARRIS

    if (decodeArris(results, offset, kArrisBits, true)) {
        return true;
    }
#endif
#if DECODE_RHOSS

    if (decodeRhoss(results, offset, kRhossBits, true)) {
        return true;
    }
#endif
#if DECODE_AIRTON

    if (decodeAirton(results, offset, kAirtonBits, true)) {
        return true;
    }
#endif
#if DECODE_COOLIX48

    if (decodeCoolix48(results, offset, kCoolix48Bits, true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN200

    if (decodeDaikin200(results, offset, kDaikin200Bits, true)) {
        return true;
    }
#endif
#if DECODE_HAIER_AC160

    if (decodeHaierAC160(results, offset, kHaierAC160Bits, true)) {
        return true;
    }
#endif
#if DECODE_CARRIER_AC128

    if (decodeCarrierAC128(results, offset, kCarrierAc128Bits, true)) {
        return true;
    }
#endif
#if DECODE_TOTO

    if (decodeToto(results, offset, kTotoLongBits, true) ||
        decodeToto(results, offset, kTotoShortBits,true)) {
        return true;
    }
#endif
#if DECODE_CLIMABUTLER

    if (decodeClimaButler(results, kStartOffset, kClimaButlerBits, true)) {
        return true;
    }
#endif
#if DECODE_TCL96AC

    if (decodeTcl96Ac(results, offset, kTcl96AcBits, true)) {
        return true;
    }
#endif
#if DECODE_SANYO_AC152

    if (decodeSanyoAc152(results, offset, kSanyoAc152Bits, true)) {
        return true;
    }
#endif
#if DECODE_DAIKIN312

    if (decodeDaikin312(results, offset, kDaikin312Bits, true)) {
        return true;
    }
#endif

  }
#if DECODE_HASH

  if (decodeHash(rctx, results)) {
    return true;
  }
#endif

  if (!resumed) {
    resume(rctx);
  }
  return false;
}

uint8_t _validTolerance(const uint8_t percentage,
                        const uint8_t default_tolerance) {
    return (percentage > 100) ? default_tolerance : percentage;
}

uint32_t ticksLow(const uint32_t usecs, const uint8_t tolerance,
                          const uint16_t delta) {

  return ((uint32_t)MAX(
      (int32_t)(usecs * (1.0 - _validTolerance(tolerance, kTolerance) / 100.0) - delta),
      (int32_t)0));
}

uint32_t ticksHigh(const uint32_t usecs, const uint8_t tolerance,
                           const uint16_t delta) {
  return ((uint32_t)(usecs * (1.0 + _validTolerance(tolerance, kTolerance) / 100.0)) + 1 +
          delta);
}

bool match(uint32_t measured, uint32_t desired, uint8_t tolerance,
                   uint16_t delta) {
  measured *= kRawTick;

  bool match_result = measured >= ticksLow(desired, tolerance, delta) && measured <= ticksHigh(desired, tolerance, delta);

  return match_result;
}

bool matchAtLeast(uint32_t measured, uint32_t desired,
                          uint8_t tolerance, uint16_t delta,
                          uint32_t timeout_us) {
  measured *= kRawTick;

  if (measured == 0) {
      return true;
  }
  return measured >= ticksLow(MIN(desired, timeout_us),
                              tolerance, delta);
}

bool matchMark(uint32_t measured, uint32_t desired, uint8_t tolerance,
                       int16_t excess) {

  bool match_result = match(measured, desired + excess, tolerance,0);

  return match_result;
}

bool matchMarkRange(const uint32_t measured, const uint32_t desired,
                            const uint16_t range, const int16_t excess) {

  return match(measured, desired + excess, 0, range);
}

bool matchSpace(uint32_t measured, uint32_t desired, uint8_t tolerance,
                        int16_t excess) {

  bool match_result = match(measured, desired - excess, tolerance,0);

  return match_result;
}

bool matchSpaceRange(const uint32_t measured, const uint32_t desired,
                             const uint16_t range, const int16_t excess) {

  return match(measured, desired - excess, 0, range);
}

#if DECODE_HASH

uint16_t compare(const uint16_t oldval, const uint16_t newval) {
  if (newval < oldval * 0.8) {
    return 0;
  }
  else if (oldval < newval * 0.8) {
    return 2;
  }
  else {
    return 1;
  }
}

bool decodeHash(const ir_recv_ctx_t *rctx, decode_results *results) {

  if (results->rawlen < rctx->unknown_threshold) {
      return false;
  }
  int32_t hash = kFnvBasis32;

  for (uint16_t i = 1; i < results->rawlen - 2; i++) {
    uint16_t value = compare(results->rawbuf[i], results->rawbuf[i + 2]);

    hash = (hash * kFnvPrime32) ^ value;
  }
  results->value = hash & 0xFFFFFFFF;
  results->bits = results->rawlen / 2;
  results->address = 0;
  results->command = 0;
  results->decode_type = UNKNOWN;
  return true;
}
#endif

match_result_t matchData(
    volatile uint16_t *data_ptr, const uint16_t nbits, const uint16_t onemark,
    const uint32_t onespace, const uint16_t zeromark, const uint32_t zerospace,
    const uint8_t tolerance, const int16_t excess, const bool MSBfirst,
    const bool expectlastspace) {
  match_result_t result;
  result.success = false;
  result.data = 0;
  if (expectlastspace) {
    for (result.used = 0; result.used < nbits * 2;
         result.used += 2, data_ptr += 2) {

      if (matchMark(*data_ptr, onemark, tolerance, excess) &&
          matchSpace(*(data_ptr + 1), onespace, tolerance, excess)) {
        result.data = (result.data << 1) | 1;
      } else if (matchMark(*data_ptr, zeromark, tolerance, excess) &&
                 matchSpace(*(data_ptr + 1), zerospace, tolerance, excess)) {
        result.data <<= 1;
      } else {
        if (!MSBfirst) {
            result.data = reverseBits(result.data, result.used / 2);
        }
        return result;
      }
    }
    result.success = true;
  } else {

    result = matchData(data_ptr, nbits ? nbits - 1 : 0, onemark, onespace,
                       zeromark, zerospace, tolerance, excess, true, true);
    if (result.success) {

      if (matchMark(*(data_ptr + result.used), onemark, tolerance, excess)) {
        result.data = (result.data << 1) | 1;
      }
      else if (matchMark(*(data_ptr + result.used), zeromark, tolerance,
               excess)) {
        result.data <<= 1;
      }
      else {
        result.success = false;
      }
      if (result.success) {
          result.used++;
      }
    }
  }
  if (!MSBfirst) {
      result.data = reverseBits(result.data, nbits);
  }
  return result;
}

uint16_t matchBytes(volatile uint16_t *data_ptr, uint8_t *result_ptr,
                            const uint16_t remaining, const uint16_t nbytes,
                            const uint16_t onemark, const uint32_t onespace,
                            const uint16_t zeromark, const uint32_t zerospace,
                            const uint8_t tolerance, const int16_t excess,
                            const bool MSBfirst, const bool expectlastspace) {

  if (remaining + expectlastspace < (nbytes * 8 * 2) + 1) {
    return 0;
  }
  uint16_t offset = 0;
  for (uint16_t byte_pos = 0; byte_pos < nbytes; byte_pos++) {
    bool lastspace = (byte_pos + 1 == nbytes) ? expectlastspace : true;
    match_result_t result = matchData(data_ptr + offset, 8, onemark, onespace,
                                      zeromark, zerospace, tolerance, excess,
                                      MSBfirst, lastspace);
    if (result.success == false) {
        return 0;
    }
    result_ptr[byte_pos] = (uint8_t)result.data;
    offset += result.used;
  }
  return offset;
}

uint16_t _matchGeneric(volatile uint16_t *data_ptr,
                              uint64_t *result_bits_ptr,
                              uint8_t *result_bytes_ptr,
                              const bool use_bits,
                              const uint16_t remaining,
                              const uint16_t nbits,
                              const uint16_t hdrmark,
                              const uint32_t hdrspace,
                              const uint16_t onemark,
                              const uint32_t onespace,
                              const uint16_t zeromark,
                              const uint32_t zerospace,
                              const uint16_t footermark,
                              const uint32_t footerspace,
                              const bool atleast,
                              const uint8_t tolerance,
                              const int16_t excess,
                              const bool MSBfirst) {
  if (!use_bits && nbits % 8 != 0) {
      return 0;
  }

  const bool kexpectspace = footermark || (onespace != zerospace);

  uint16_t min_remaining = nbits * 2 - (kexpectspace ? 0 : 1);

  if (hdrmark) {
      min_remaining++;
  }
  if (hdrspace) {
      min_remaining++;
  }
  if (footermark) {
      min_remaining++;
  }

  if (remaining < min_remaining) {
      return 0;
  }
  uint16_t offset = 0;

  if (hdrmark && !matchMark(*(data_ptr + offset++), hdrmark, tolerance, excess)) {
    return 0;
  }
  if (hdrspace && !matchSpace(*(data_ptr + offset++), hdrspace, tolerance,
                              excess)) {
    return 0;
  }

  if (use_bits) {
    match_result_t result = matchData(data_ptr + offset, nbits,
                                              onemark, onespace,
                                              zeromark, zerospace, tolerance,
                                              excess, MSBfirst, kexpectspace);
    if (!result.success) {
        return 0;
    }
    *result_bits_ptr = result.data;
    offset += result.used;
  } else {
    uint16_t data_used = matchBytes(data_ptr + offset, result_bytes_ptr,
                                            remaining - offset, nbits / 8,
                                            onemark, onespace,
                                            zeromark, zerospace, tolerance,
                                            excess, MSBfirst, kexpectspace);
    if (!data_used) {
        return 0;
    }
    offset += data_used;
  }

  if (footermark && !matchMark(*(data_ptr + offset++), footermark, tolerance,
                               excess)) {
    return 0;
  }

  if (footerspace && offset < remaining) {
      if (atleast) {
        if (!matchAtLeast(*(data_ptr + offset), footerspace, tolerance, excess,
                         kDefaultTimeoutUs)) {
          return 0;
        }
      } else {
        if (!matchSpace(*(data_ptr + offset), footerspace, tolerance, excess)) {
          return 0;
        }
      }
      offset++;
  }
  return offset;
}

uint16_t matchGeneric64(volatile uint16_t *data_ptr,
                              uint64_t *result_ptr,
                              const uint16_t remaining,
                              const uint16_t nbits,
                              const uint16_t hdrmark,
                              const uint32_t hdrspace,
                              const uint16_t onemark,
                              const uint32_t onespace,
                              const uint16_t zeromark,
                              const uint32_t zerospace,
                              const uint16_t footermark,
                              const uint32_t footerspace,
                              const bool atleast,
                              const uint8_t tolerance,
                              const int16_t excess,
                              const bool MSBfirst) {
  return _matchGeneric(data_ptr, result_ptr, NULL, true, remaining, nbits,
                       hdrmark, hdrspace, onemark, onespace,
                       zeromark, zerospace, footermark, footerspace, atleast,
                       tolerance, excess, MSBfirst);
}

uint16_t matchGeneric8(volatile uint16_t *data_ptr,
                              uint8_t *result_ptr,
                              const uint16_t remaining,
                              const uint16_t nbits,
                              const uint16_t hdrmark,
                              const uint32_t hdrspace,
                              const uint16_t onemark,
                              const uint32_t onespace,
                              const uint16_t zeromark,
                              const uint32_t zerospace,
                              const uint16_t footermark,
                              const uint32_t footerspace,
                              const bool atleast,
                              const uint8_t tolerance,
                              const int16_t excess,
                              const bool MSBfirst) {
  return _matchGeneric(data_ptr, NULL, result_ptr, false, remaining, nbits,
                       hdrmark, hdrspace, onemark, onespace,
                       zeromark, zerospace, footermark, footerspace, atleast,
                       tolerance, excess, MSBfirst);
}

uint16_t matchGenericConstBitTime(volatile uint16_t *data_ptr,
                                          uint64_t *result_ptr,
                                          const uint16_t remaining,
                                          const uint16_t nbits,
                                          const uint16_t hdrmark,
                                          const uint32_t hdrspace,
                                          const uint16_t one,
                                          const uint32_t zero,
                                          const uint16_t footermark,
                                          const uint32_t footerspace,
                                          const bool atleast,
                                          const uint8_t tolerance,
                                          const int16_t excess,
                                          const bool MSBfirst) {
  uint16_t offset = 0;
  uint64_t result = 0;

  if (footermark) {
    return _matchGeneric(data_ptr, result_ptr, NULL, true, remaining, nbits,
                         hdrmark, hdrspace, one, zero, zero, one,
                         footermark, footerspace, atleast,
                         tolerance, excess, MSBfirst);
  }

  uint16_t bits = (nbits > 0) ? nbits - 1 : 0;
  offset = _matchGeneric(data_ptr, &result, NULL, true, remaining, bits,
                         hdrmark, hdrspace, one, zero, zero, one, 0, 0, false,
                         tolerance, excess, true);
  if (!offset) {
      return 0;
  }

  if (remaining <= offset) {
      return 0;
  }
  result <<= 1;
  bool last_bit = 0;

  if (matchMark(*(data_ptr + offset), one, tolerance, excess)) {
    last_bit = 1;
    result |= 1;
  } else if (matchMark(*(data_ptr + offset), zero, tolerance, excess)) {
    last_bit = 0;
  } else {
    return 0;
  }
  offset++;
  uint32_t expected_space = (last_bit ? zero : one) + footerspace;

  if (remaining > offset) {
    if (atleast) {
      if (!matchAtLeast(*(data_ptr + offset), expected_space, tolerance,
                        excess, kDefaultTimeoutUs)) {
        return false;
      }
    } else {
      if (!matchSpace(*(data_ptr + offset), expected_space, tolerance,kMarkExcess)) {
        return false;
      }
    }
    offset++;
  }
  if (!MSBfirst) {
      result = reverseBits(result, nbits);
  }
  *result_ptr = result;
  return offset;
}

uint16_t matchManchester(volatile const uint16_t *data_ptr,
                                 uint64_t *result_ptr,
                                 const uint16_t remaining,
                                 const uint16_t nbits,
                                 const uint16_t hdrmark,
                                 const uint32_t hdrspace,
                                 const uint16_t half_period,
                                 const uint16_t footermark,
                                 const uint32_t footerspace,
                                 const bool atleast,
                                 const uint8_t tolerance,
                                 const int16_t excess,
                                 const bool MSBfirst,
                                 const bool GEThomas) {
  uint16_t offset = 0;
  uint16_t bank = 0;
  uint16_t entry = 0;

  uint16_t min_remaining = nbits;

  if (hdrmark) {
      min_remaining++;
  }
  if (hdrspace) {
      min_remaining++;
  }
  if (footermark) {
      min_remaining++;
  }

  if (remaining < min_remaining) {
      return 0;
  }

  if (hdrmark) {
    entry = *(data_ptr + offset++);
    if (!hdrspace) {

      if (matchMark(entry, hdrmark + half_period,
                    tolerance, excess)) {

        bank = entry * kRawTick - hdrmark;
      } else if (!matchMark(entry, hdrmark, tolerance, excess)) {
        return 0;
      }
    } else if (!matchMark(entry, hdrmark, tolerance, excess)) {
      return 0;
    }
  }
  if (hdrspace) {
    entry = *(data_ptr + offset++);

    if (matchSpace(entry, hdrspace + half_period, tolerance, excess)) {

      bank = entry * kRawTick - hdrspace;
    } else if (!matchSpace(entry, hdrspace, tolerance, excess)) {
      return 0;
    }
  }

  if (!match(bank / kRawTick, half_period, tolerance, excess)) {
      bank = 0;
  }

  uint16_t used = matchManchesterData(data_ptr + offset, result_ptr,
                                      remaining - offset, nbits, half_period,
                                      bank, tolerance, excess, MSBfirst,
                                      GEThomas);
  if (!used) {
      return 0;
  }
  offset += used;

  if (footermark &&
      !(matchMark(*(data_ptr + offset), footermark + half_period,
                  tolerance, excess) ||
        matchMark(*(data_ptr + offset), footermark, tolerance, excess))) {
    return 0;
  }
  offset++;

  if (footerspace && offset < remaining) {
    if (atleast) {
      if (!matchAtLeast(*(data_ptr + offset), footerspace, tolerance, excess,
                       kDefaultTimeoutUs)) {
        return 0;
      }
    } else {
      if (!matchSpace(*(data_ptr + offset), footerspace, tolerance, excess) &&
          !matchSpace(*(data_ptr + offset), footerspace + half_period,
                      tolerance, excess)) {
        return 0;
      }
    }
    offset++;
  }
  return offset;
}

uint16_t matchManchesterData(volatile const uint16_t *data_ptr,
                                     uint64_t *result_ptr,
                                     const uint16_t remaining,
                                     const uint16_t nbits,
                                     const uint16_t half_period,
                                     const uint16_t starting_balance,
                                     const uint8_t tolerance,
                                     const int16_t excess,
                                     const bool MSBfirst,
                                     const bool GEThomas) {
  uint16_t offset = 0;
  uint64_t data = 0;
  uint16_t nr_half_periods = 0;
  const uint16_t expected_half_periods = nbits * 2;

  bool currentBit = starting_balance ? !GEThomas : GEThomas;
  const uint16_t raw_half_period = half_period / kRawTick;

  uint16_t min_remaining = nbits;

  if (remaining < min_remaining) {
    return 0;
  }

  uint16_t bank = starting_balance / kRawTick;

  while ((offset < remaining || bank) &&
         nr_half_periods < expected_half_periods) {

    if (!bank) {
        bank = *(data_ptr + offset++);
    }

    if (!match(bank, half_period, tolerance, excess)) {
      return 0;
    }

    nr_half_periods++;

    if (offset < remaining) {
      bank = *(data_ptr + offset++);
    } else if (offset == remaining) {
      bank = raw_half_period;
    } else {
      return 0;
    }

    data <<= 1;
    data |= currentBit;

    if (match(bank, half_period * 2, tolerance, excess)) {

      currentBit = !currentBit;
      bank -= raw_half_period;
    } else if (match(bank, half_period, tolerance, excess)) {

      bank = 0;
    } else if (nr_half_periods == expected_half_periods - 1 &&
               matchAtLeast(bank, half_period, tolerance, excess,
                            kDefaultTimeoutUs)) {

      bank = 0;

      offset--;
    } else {

      return 0;
    }
    nr_half_periods++;
  }

  if (!MSBfirst) {
      data = reverseBits(data, nbits);
  }

  *result_ptr = GETBITS64(data, 0, nbits);
  return offset;
}
