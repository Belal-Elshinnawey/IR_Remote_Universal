// Copyright 2009 Ken Shirriff
// Copyright 2015 Mark Szabo
// Copyright 2017,2019 David Conran

#include "ir_Send.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include <stdint.h>
#include <stdbool.h>

void ir_set_send_hal(ir_send_ctx_t *sctx, ir_send_hal_fn fn, void *user_ctx) {
  sctx->send_hal = fn;
  sctx->hal_ctx = user_ctx;
}
state_t state_t_init ={
  .protocol = UNKNOWN ,
  .model = -1 ,
  .power = false ,
  .mode = kOffOpMode ,
  .degrees = 25 ,
  .celsius = true ,
  .fanspeed = kAutoFanSpeed ,
  .swingv = kOffSwingV ,
  .swingh = kOffSwingH ,
  .quiet = false ,
  .turbo = false ,
  .econo = false ,
  .light = false ,
  .filter = false ,
  .clean = false ,
  .beep = false ,
 .sleep = -1 ,
 .clock = -1
};

void IRsend(ir_send_ctx_t *sctx, uint16_t IRsendPin, bool inverted, bool use_modulation) {
    sctx->periodOffset = kPeriodOffset;
    sctx->pin = IRsendPin;
  if (inverted) {
    sctx->outputOn = 0;
    sctx->outputOff = 1;
  } else {
    sctx->outputOn = 1;
    sctx->outputOff = 0;
  }
  sctx->modulation = use_modulation;
  if (sctx->modulation) {
    sctx->dutycycle = kDutyDefault;
  }
  else {
    sctx->dutycycle = kDutyMax;
  }
  sctx->carrier_hz = 38000;

}

uint32_t  calcUSecPeriod(uint32_t hz, bool use_offset) {
  if (hz == 0) {
      hz = 1;
  }
  uint32_t period =(1000000UL + hz / 2) / hz;

  if (use_offset) {
    return  MAX((uint32_t)1, period + kPeriodOffset);
  }
  else {
    return  MAX((uint32_t)1, period);
  }
}

void  enableIROut(ir_send_ctx_t *sctx, uint32_t freq, uint8_t duty) {

  if (sctx->modulation) {
    sctx->dutycycle =  MIN(duty, kDutyMax);
  } else {
    sctx->dutycycle = kDutyMax;
  }
  if (freq < 1000) {
    freq *= 1000;
  }
  sctx->carrier_hz = freq;
  uint32_t period = calcUSecPeriod(freq,true);

  sctx->onTimePeriod = (period * sctx->dutycycle) / kDutyMax;

  sctx->offTimePeriod = period - sctx->onTimePeriod;
}

void reset_ir_data_burst(ir_send_ctx_t *sctx) {
  if (sctx->burst_buf == NULL) {
      return;
  }
  sctx->burst_idx = 0;
}

bool send_ir_burst(ir_send_ctx_t *sctx) {
  if (sctx->send_hal == NULL || sctx->burst_buf == NULL) {
    return false;
  }
  return sctx->send_hal(sctx->burst_buf, sctx->burst_idx,
                        sctx->carrier_hz, sctx->dutycycle, sctx->hal_ctx) == 0;
}

void add_ir_single_mark(ir_send_ctx_t *sctx, uint32_t mark_value, uint32_t space_value){
  if(mark_value){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= mark_value;
    sctx->burst_idx++;
  }
  if(space_value){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= space_value;
    sctx->burst_idx++;
  }

}

void  sendData(ir_send_ctx_t *sctx, uint16_t onemark, uint32_t onespace, uint16_t zeromark,
                      uint32_t zerospace, uint64_t data, uint16_t nbits,
                      bool MSBfirst) {

  if (nbits == 0) {
    return;
  }
  if (MSBfirst) {

    while (nbits > sizeof(data) * 8) {
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us= zeromark;
      sctx->burst_idx++;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us= zerospace;
      sctx->burst_idx++;
      nbits--;
    }

    for (uint64_t mask = 1ULL << (nbits - 1); mask; mask >>= 1) {
      if (data & mask) {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= onemark;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= onespace;
        sctx->burst_idx++;
      } else {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= zeromark;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= zerospace;
        sctx->burst_idx++;
      }
    }
  } else {
    for (uint16_t bit = 0; bit < nbits; bit++, data >>= 1) {
      if (data & 1) {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= onemark;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= onespace;
        sctx->burst_idx++;
      } else {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= zeromark;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= zerospace;
        sctx->burst_idx++;
      }
    }
  }

}

void  sendGeneric64(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                         const uint16_t onemark, const uint32_t onespace,
                         const uint16_t zeromark, const uint32_t zerospace,
                         const uint16_t footermark, const uint32_t gap,
                         const uint64_t data, const uint16_t nbits,
                         const uint16_t frequency, const bool MSBfirst,
                         const uint16_t repeat, const uint8_t dutycycle) {
  sendGenericMT(sctx, headermark, headerspace, onemark, onespace, zeromark, zerospace,
              footermark, gap, 0U, data, nbits, frequency, MSBfirst, repeat,
              dutycycle);
}

void  sendGenericMT(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                         const uint16_t onemark, const uint32_t onespace,
                         const uint16_t zeromark, const uint32_t zerospace,
                         const uint16_t footermark, const uint32_t gap,
                         const uint32_t mesgtime, const uint64_t data,
                         const uint16_t nbits, const uint16_t frequency,
                         const bool MSBfirst, const uint16_t repeat,
                         const uint8_t dutycycle) {

  enableIROut(sctx, frequency, dutycycle);
  if (headermark){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= headermark;
    sctx->burst_idx++;
  }
  if (headerspace){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= headerspace;
    sctx->burst_idx++;
  }
  sendData(sctx, onemark, onespace, zeromark, zerospace, data, nbits, MSBfirst);
  if (footermark){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= footermark;
    sctx->burst_idx++;
  }
  if (gap) {
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= gap;
    sctx->burst_idx++;
  }

}

void  sendGeneric8(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                         const uint16_t onemark, const uint32_t onespace,
                         const uint16_t zeromark, const uint32_t zerospace,
                         const uint16_t footermark, const uint32_t gap,
                         const uint8_t *dataptr, const uint16_t nbytes,
                         const uint16_t frequency, const bool MSBfirst,
                         const uint16_t repeat, const uint8_t dutycycle) {

  enableIROut(sctx, frequency, dutycycle);

  if (headermark){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= headermark;
    sctx->burst_idx++;
  }
  if (headerspace){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= headerspace;
    sctx->burst_idx++;
  }

  for (uint16_t i = 0; i < nbytes; i++) {
    sendData(sctx, onemark, onespace, zeromark, zerospace, *(dataptr + i), 8,MSBfirst);
  }

  if (footermark){
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= footermark;
    sctx->burst_idx++;
  }
  if (gap) {
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= gap;
    sctx->burst_idx++;
  }

}

void  sendManchesterData(ir_send_ctx_t *sctx, const uint16_t half_period,
                                const uint64_t data,
                                const uint16_t nbits, const bool MSBfirst,
                                const bool GEThomas) {

  if (nbits == 0) {
      return;
  }
  uint16_t bits = nbits;
  uint64_t copy = (GEThomas) ? data : ~data;
  if (MSBfirst) {

    if (bits > (sizeof(data) * 8)) {
      uint32_t premable = bits - sizeof(data) * 8;
      for (int i = 0; i < premable; i++)
      {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      }
    }

    for (uint64_t mask = 1ULL << (bits - 1); mask; mask >>= 1){
      if (copy & mask) {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      } else {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      }
    }

  } else {
    for (bits = 0; bits < nbits; bits++, copy >>= 1) {
      if (copy & 1) {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      } else {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      }
    }
  }

}

void  sendManchester(ir_send_ctx_t *sctx, const uint16_t headermark,
                            const uint32_t headerspace,
                            const uint16_t half_period,
                            const uint16_t footermark, const uint32_t gap,
                            const uint64_t data, const uint16_t nbits,
                            const uint16_t frequency, const bool MSBfirst,
                            const uint16_t repeat, const uint8_t dutycycle,
                            const bool GEThomas) {

  enableIROut(sctx, frequency, dutycycle);

  if (headermark) {
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= headermark;
    sctx->burst_idx++;
  }
  if (headerspace) {
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= headerspace;
    sctx->burst_idx++;
  }

  uint16_t bits = nbits;
  uint64_t copy = (GEThomas) ? data : ~data;

  if (MSBfirst) {

    if (bits > (sizeof(data) * 8)) {
      uint32_t premable = bits - sizeof(data) * 8;
      for (int i = 0; i < premable; i++)
      {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      }
    }

    for (uint64_t mask = 1ULL << (bits - 1); mask; mask >>= 1){
      if (copy & mask) {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      } else {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      }
    }

  } else {
    for (bits = 0; bits < nbits; bits++, copy >>= 1) {
      if (copy & 1) {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      } else {
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
        sctx->burst_buf[sctx->burst_idx].duty_cycle_us= half_period;
        sctx->burst_idx++;
      }
    }
  }

  if (footermark) {
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= footermark;
    sctx->burst_idx++;
  }

  if (gap) {
    sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
    sctx->burst_buf[sctx->burst_idx].duty_cycle_us= gap;
    sctx->burst_idx++;
  }

}

void  sendRaw(ir_send_ctx_t *sctx, const uint16_t buf[], const uint16_t len,
                     const uint16_t hz) {

  enableIROut(sctx, hz,kDutyDefault);
  reset_ir_data_burst(sctx);
  for (uint16_t i = 0; i < len; i++) {
    if (i & 1) {
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOn;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us= buf[i];
      sctx->burst_idx++;
    } else {
      sctx->burst_buf[sctx->burst_idx].duty_cycle_state =  sctx->outputOff;
      sctx->burst_buf[sctx->burst_idx].duty_cycle_us= buf[i];
      sctx->burst_idx++;
    }
  }

}

uint16_t minRepeats(const decode_type_t protocol) {
  switch (protocol) {

    case AIWA_RC_T501:
    case AMCOR:
    case COOLIX:
    case COOLIX48:
    case ELITESCREENS:
    case GICABLE:
    case INAX:
    case MIDEA24:
    case MITSUBISHI:
    case MITSUBISHI2:
    case MITSUBISHI_AC:
    case MULTIBRACKETS:
    case SHERWOOD:
    case TOSHIBA_AC:
    case TOTO:
      return kSingleRepeat;

    case AIRWELL:
      return kAirwellMinRepeats;
    case CARRIER_AC40:
      return kCarrierAc40MinRepeat;
    case DISH:
      return kDishMinRepeat;
    case EPSON:
      return kEpsonMinRepeat;
    case SANYO_AC88:
      return kSanyoAc88MinRepeat;
    case SONY:
      return kSonyMinRepeat;
    case SONY_38K:
      return kSonyMinRepeat + 1;
    case SYMPHONY:
      return kSymphonyDefaultRepeat;
    case ZEPEAL:
      return kZepealMinRepeat;
    default:
      return kNoRepeat;
  }
}

uint16_t  defaultBits(const decode_type_t protocol) {
  switch (protocol) {
    case MULTIBRACKETS:
      return 8;
    case RC5:
    case SYMPHONY:
      return 12;
    case LASERTAG:
    case RC5X:
      return 13;
    case AIWA_RC_T501:
    case DENON:
    case SHARP:
      return 15;
    case BOSE:
    case DISH:
    case GICABLE:
    case JVC:
    case LEGOPF:
    case MITSUBISHI:
    case MITSUBISHI2:
    case ZEPEAL:
      return 16;
    case METZ:
      return 19;
    case RC6:
    case SONY:
    case SONY_38K:
      return 20;
    case COOLIX:
    case INAX:
    case MIDEA24:
    case NIKAI:
    case RCMM:
    case TOTO:
    case TRANSCOLD:
      return 24;
    case LG:
    case LG2:
      return 28;
    case ARRIS:
    case CARRIER_AC:
    case ELITESCREENS:
    case EPSON:
    case NEC:
    case NEC_LIKE:
    case PANASONIC_AC32:
    case SAMSUNG:
    case SHERWOOD:
    case WHYNTER:
      return 32;
    case AIRWELL:
      return 34;
    case LUTRON:
    case TECO:
      return 35;
    case SAMSUNG36:
      return 36;
    case CARRIER_AC40:
      return kCarrierAc40Bits;
    case DOSHISHA:
      return kDoshishaBits;
    case SANYO_LC7461:
      return kSanyoLC7461Bits;
    case COOLIX48:
    case GOODWEATHER:
    case KELON:
    case MIDEA:
    case PANASONIC:
      return 48;
    case CLIMABUTLER:
      return kClimaButlerBits;
    case AIRTON:
    case ECOCLIM:
    case MAGIQUEST:
    case VESTEL_AC:
    case TECHNIBEL_AC:
    case TRUMA:
      return 56;
    case AMCOR:
    case CARRIER_AC64:
    case DELONGHI_AC:
    case PIONEER:
      return 64;
    case ARGO:
      return kArgoBits;
    case BOSCH144:
      return kBosch144Bits;
    case CORONA_AC:
      return kCoronaAcBits;
    case CARRIER_AC128:
      return kCarrierAc128Bits;
    case DAIKIN:
      return kDaikinBits;
    case DAIKIN128:
      return kDaikin128Bits;
    case DAIKIN152:
      return kDaikin152Bits;
    case DAIKIN160:
      return kDaikin160Bits;
    case DAIKIN176:
      return kDaikin176Bits;
    case DAIKIN2:
      return kDaikin2Bits;
    case DAIKIN200:
      return kDaikin200Bits;
    case DAIKIN216:
      return kDaikin216Bits;
    case DAIKIN312:
      return kDaikin312Bits;
    case DAIKIN64:
      return kDaikin64Bits;
    case ELECTRA_AC:
      return kElectraAcBits;
    case GREE:
      return kGreeBits;
    case HAIER_AC:
      return kHaierACBits;
    case HAIER_AC_YRW02:
      return kHaierACYRW02Bits;
    case HAIER_AC160:
      return kHaierAC160Bits;
    case HAIER_AC176:
      return kHaierAC176Bits;
    case HITACHI_AC:
      return kHitachiAcBits;
    case HITACHI_AC1:
      return kHitachiAc1Bits;
    case HITACHI_AC2:
      return kHitachiAc2Bits;
    case HITACHI_AC3:
      return kHitachiAc3Bits;
    case HITACHI_AC264:
      return kHitachiAc264Bits;
    case HITACHI_AC296:
      return kHitachiAc296Bits;
    case HITACHI_AC344:
      return kHitachiAc344Bits;
    case HITACHI_AC424:
      return kHitachiAc424Bits;
    case KELON168:
      return kKelon168Bits;
    case KELVINATOR:
      return kKelvinatorBits;
    case MILESTAG2:
      return kMilesTag2ShotBits;
    case MIRAGE:
      return kMirageBits;
    case MITSUBISHI_AC:
      return kMitsubishiACBits;
    case MITSUBISHI136:
      return kMitsubishi136Bits;
    case MITSUBISHI112:
      return kMitsubishi112Bits;
    case MITSUBISHI_HEAVY_152:
      return kMitsubishiHeavy152Bits;
    case MITSUBISHI_HEAVY_88:
      return kMitsubishiHeavy88Bits;
    case NEOCLIMA:
      return kNeoclimaBits;
    case PANASONIC_AC:
      return kPanasonicAcBits;
    case RHOSS:
      return kRhossBits;
    case SAMSUNG_AC:
      return kSamsungAcBits;
    case SANYO_AC:
      return kSanyoAcBits;
    case SANYO_AC88:
      return kSanyoAc88Bits;
    case SANYO_AC152:
      return kSanyoAc152Bits;
    case SHARP_AC:
      return kSharpAcBits;
    case TCL96AC:
      return kTcl96AcBits;
    case TCL112AC:
      return kTcl112AcBits;
    case TEKNOPOINT:
      return kTeknopointBits;
    case TOSHIBA_AC:
      return kToshibaACBits;
    case TROTEC:
    case TROTEC_3550:
      return kTrotecBits;
    case VOLTAS:
      return kVoltasBits;
    case WHIRLPOOL_AC:
      return kWhirlpoolAcBits;
    case XMP:
      return kXmpBits;

    case FUJITSU_AC:
    case MWM:
    default:
      return 0;
  }
}

bool  ir_send(ir_send_ctx_t *sctx, const decode_type_t type, const uint64_t data,
                  const uint16_t nbits, const uint16_t repeat) {
  uint16_t min_repeat __attribute__((unused)) =
       MAX( minRepeats(type), repeat);
  switch (type) {

    case AIRTON:
      sendAirton(sctx, data, nbits, min_repeat);
      break;
    case AIRWELL:
      sendAirwell(sctx, data, nbits, min_repeat);
      break;
    case AIWA_RC_T501:
      sendAiwaRCT501(sctx, data, nbits, min_repeat);
      break;
    case ARRIS:
      sendArris(sctx, data, nbits, min_repeat);
      break;
    case BOSE:
      sendBose(sctx, data, nbits, min_repeat);
      break;
    case CARRIER_AC:
      sendCarrierAC(sctx, data, nbits, min_repeat);
      break;
    case CARRIER_AC40:
      sendCarrierAC40(sctx, data, nbits, min_repeat);
      break;
    case CARRIER_AC64:
      sendCarrierAC64(sctx, data, nbits, min_repeat);
      break;
    case CLIMABUTLER:
      sendClimaButler(sctx, data, nbits, min_repeat);
      break;
    case COOLIX:
      sendCOOLIX(sctx, data, nbits, min_repeat);
      break;
    case COOLIX48:
      sendCoolix48(sctx, data, nbits, min_repeat);
      break;
    case DAIKIN64:
      sendDaikin64(sctx, data, nbits, min_repeat);
      break;
    case DELONGHI_AC:
      sendDelonghiAc(sctx, data, nbits, min_repeat);
      break;
    case DENON:
      sendDenon(sctx, data, nbits, min_repeat);
      break;
    case DISH:
      sendDISH(sctx, data, nbits, min_repeat);
      break;
    case DOSHISHA:
      sendDoshisha(sctx, data, nbits, min_repeat);
      break;
    case ECOCLIM:
      sendEcoclim(sctx, data, nbits, min_repeat);
      break;
    case ELITESCREENS:
      sendElitescreens(sctx, data, nbits, min_repeat);
      break;
    case EPSON:
      sendEpson(sctx, data, nbits, min_repeat);
      break;
    case GICABLE:
      sendGICable(sctx, data, nbits, min_repeat);
      break;
    case GOODWEATHER:
      sendGoodweather(sctx, data, nbits, min_repeat);
      break;
    case INAX:
      sendInax(sctx, data, nbits, min_repeat);
      break;
    case JVC:
      sendJVC(sctx, data, nbits, min_repeat);
      break;
    case KELON:
      sendKelon(sctx, data, nbits, min_repeat);
      break;
    case LASERTAG:
      sendLasertag(sctx, data, nbits, min_repeat);
      break;
    case LEGOPF:
      sendLegoPf(sctx, data, nbits, min_repeat);
      break;
    case LG:
      sendLG(sctx, data, nbits, min_repeat);
      break;
    case LG2:
      sendLG2(sctx, data, nbits, min_repeat);
      break;
    case LUTRON:
      sendLutron(sctx, data, nbits, min_repeat);
      break;
    case MAGIQUEST:
      sendMagiQuest(sctx, data, nbits, min_repeat);
      break;
    case METZ:
      sendMetz(sctx, data, nbits, min_repeat);
      break;
    case MIDEA:
      sendMidea(sctx, data, nbits, min_repeat);
      break;
    case MIDEA24:
      sendMidea24(sctx, data, nbits, min_repeat);
      break;
    case MILESTAG2:
      sendMilestag2(sctx, data, nbits, min_repeat);
      break;
    case MITSUBISHI:
      sendMitsubishi(sctx, data, nbits, min_repeat);
      break;
    case MITSUBISHI2:
      sendMitsubishi2(sctx, data, nbits, min_repeat);
      break;
    case MULTIBRACKETS:
      sendMultibrackets(sctx, data, nbits, min_repeat);
      break;
    case NIKAI:
      sendNikai(sctx, data, nbits, min_repeat);
      break;
    case NEC:
    case NEC_LIKE:
      sendNEC(sctx, data, nbits, min_repeat);
      break;
    case PANASONIC:
      sendPanasonic64(sctx, data, nbits, min_repeat);
      break;
    case PANASONIC_AC32:
      sendPanasonicAC32(sctx, data, nbits, min_repeat);
      break;
    case PIONEER:
      sendPioneer(sctx, data, nbits, min_repeat);
      break;
    case RC5:
    case RC5X:
      sendRC5(sctx, data, nbits, min_repeat);
      break;
    case RC6:
      sendRC6(sctx, data, nbits, min_repeat);
      break;
    case RCMM:
      sendRCMM(sctx, data, nbits, min_repeat);
      break;
    case SAMSUNG:
      sendSAMSUNG(sctx, data, nbits, min_repeat);
      break;
    case SAMSUNG36:
      sendSamsung36(sctx, data, nbits, min_repeat);
      break;
    case SANYO_LC7461:
      sendSanyoLC7461(sctx, data, nbits, min_repeat);
      break;
    case SHARP:
      sendSharpRaw(sctx, data, nbits, min_repeat);
      break;
    case SHERWOOD:
      sendSherwood(sctx, data, nbits, min_repeat);
      break;
    case SONY:
      sendSony(sctx, data, nbits, min_repeat);
      break;
    case SONY_38K:
      sendSony38(sctx, data, nbits, min_repeat);
      break;
    case SYMPHONY:
      sendSymphony(sctx, data, nbits, min_repeat);
      break;
    case TECHNIBEL_AC:
      sendTechnibelAc(sctx, data, nbits, min_repeat);
      break;
    case TECO:
      sendTeco(sctx, data, nbits, min_repeat);
      break;
    case TOTO:
      sendToto(sctx, data, nbits, min_repeat);
      break;
    case TRANSCOLD:
      sendTranscold(sctx, data, nbits, min_repeat);
      break;
    case TRUMA:
      sendTruma(sctx, data, nbits, min_repeat);
      break;
    case VESTEL_AC:
      sendVestelAc(sctx, data, nbits, min_repeat);
      break;
    case WHYNTER:
      sendWhynter(sctx, data, nbits, min_repeat);
      break;
    case XMP:
      sendXmp(sctx, data, nbits, min_repeat);
      break;
    case ZEPEAL:
      sendZepeal(sctx, data, nbits, min_repeat);
      break;
    default:
      return false;
  }
  return true;
}

bool  sendState(ir_send_ctx_t *sctx, const decode_type_t type, const uint8_t *state,
                  const uint16_t nbytes) {
  switch (type) {
    case VOLTAS:
      sendVoltas(sctx, state, nbytes,kNoRepeat);
      break;
    case AMCOR:
      sendAmcor(sctx, state, nbytes,kAmcorDefaultRepeat);
      break;
    case ARGO:
      sendArgo(sctx, state, nbytes,kArgoDefaultRepeat);
      break;
    case BOSCH144:
      sendBosch144(sctx, state, nbytes,kNoRepeat);
      break;
    case CARRIER_AC128:
      sendCarrierAC128(sctx, state, nbytes,kCarrierAc128MinRepeat);
      break;
    case CORONA_AC:
      sendCoronaAc(sctx, state, nbytes,kNoRepeat);
      break;
    case DAIKIN:
      sendDaikin(sctx, state, nbytes,kDaikinDefaultRepeat);
      break;
    case DAIKIN128:
        sendDaikin128(sctx, state, nbytes,kDaikin128DefaultRepeat);
        break;
    case DAIKIN152:
        sendDaikin152(sctx, state, nbytes,kDaikin152DefaultRepeat);
        break;
    case DAIKIN160:
      sendDaikin160(sctx, state, nbytes,kDaikin160DefaultRepeat);
      break;
    case DAIKIN176:
      sendDaikin176(sctx, state, nbytes,kDaikin176DefaultRepeat);
      break;
    case DAIKIN2:
      sendDaikin2(sctx, state, nbytes,kDaikin2DefaultRepeat);
      break;
    case DAIKIN200:
      sendDaikin200(sctx, state, nbytes,kDaikin200DefaultRepeat);
      break;
    case DAIKIN216:
      sendDaikin216(sctx, state, nbytes,kDaikin216DefaultRepeat);
      break;
    case DAIKIN312:
      sendDaikin312(sctx, state, nbytes,kDaikin312DefaultRepeat);
      break;
    case ELECTRA_AC:
      sendElectraAC(sctx, state, nbytes,kNoRepeat);
      break;
    case FUJITSU_AC:
      sendFujitsuAC(sctx, state, nbytes,kFujitsuAcMinRepeat);
      break;
    case GREE:
      sendGree(sctx, state, nbytes,kGreeDefaultRepeat);
      break;
    case HAIER_AC:
      sendHaierAC(sctx, state, nbytes,kHaierAcDefaultRepeat);
      break;
    case HAIER_AC_YRW02:
      sendHaierACYRW02(sctx, state, nbytes,kHaierAcYrw02DefaultRepeat);
      break;
    case HAIER_AC160:
      sendHaierAC160(sctx, state, nbytes,kHaierAc160DefaultRepeat);
      break;
    case HAIER_AC176:
      sendHaierAC176(sctx, state, nbytes,kHaierAc176DefaultRepeat);
      break;
    case HITACHI_AC:
      sendHitachiAC(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC1:
      sendHitachiAC1(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC2:
      sendHitachiAC2(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC3:
      sendHitachiAc3(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC264:
      sendHitachiAc264(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC296:
      sendHitachiAc296(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC344:
      sendHitachiAc344(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case HITACHI_AC424:
      sendHitachiAc424(sctx, state, nbytes,kHitachiAcDefaultRepeat);
      break;
    case KELON168:
      sendKelon168(sctx, state, nbytes,kNoRepeat);
      break;
    case KELVINATOR:
      sendKelvinator(sctx, state, nbytes,kKelvinatorDefaultRepeat);
      break;
    case MIRAGE:
      sendMirage(sctx, state, nbytes,kMirageMinRepeat);
      break;
    case MITSUBISHI_AC:
      sendMitsubishiAC(sctx, state, nbytes,kMitsubishiACMinRepeat);
      break;
    case MITSUBISHI136:
      sendMitsubishi136(sctx, state, nbytes,kMitsubishi136MinRepeat);
      break;
    case MITSUBISHI112:
      sendMitsubishi112(sctx, state, nbytes,kMitsubishi112MinRepeat);
      break;
    case MITSUBISHI_HEAVY_88:
      sendMitsubishiHeavy88(sctx, state, nbytes,kMitsubishiHeavy88MinRepeat);
      break;
    case MITSUBISHI_HEAVY_152:
      sendMitsubishiHeavy152(sctx, state, nbytes,kMitsubishiHeavy152MinRepeat);
      break;
    case MWM:
      sendMWM(sctx, state, nbytes,kNoRepeat);
      break;
    case NEOCLIMA:
      sendNeoclima(sctx, state, nbytes,kNeoclimaMinRepeat);
      break;
    case PANASONIC_AC:
      sendPanasonicAC(sctx, state, nbytes,kPanasonicAcDefaultRepeat);
      break;
    case RHOSS:
      sendRhoss(sctx, state, nbytes,kRhossDefaultRepeat);
      break;
    case SAMSUNG_AC:
      sendSamsungAC(sctx, state, nbytes,kSamsungAcDefaultRepeat);
      break;
    case SANYO_AC:
      sendSanyoAc(sctx, state, nbytes,kNoRepeat);
      break;
    case SANYO_AC88:
      sendSanyoAc88(sctx, state, nbytes,kSanyoAc88MinRepeat);
      break;
    case SANYO_AC152:
      sendSanyoAc152(sctx, state, nbytes,kSanyoAc152MinRepeat);
      break;
    case SHARP_AC:
      sendSharpAc(sctx, state, nbytes,kSharpAcDefaultRepeat);
      break;
    case TCL96AC:
      sendTcl96Ac(sctx, state, nbytes,kTcl96AcDefaultRepeat);
      break;
    case TCL112AC:
      sendTcl112Ac(sctx, state, nbytes,kTcl112AcDefaultRepeat);
      break;
    case TEKNOPOINT:
      sendTeknopoint(sctx, state, nbytes,kNoRepeat);
      break;
    case TOSHIBA_AC:
      sendToshibaAC(sctx, state, nbytes,kToshibaACMinRepeat);
      break;
    case TROTEC:
      sendTrotec(sctx, state, nbytes,kTrotecDefaultRepeat);
      break;
    case TROTEC_3550:
      sendTrotec3550(sctx, state, nbytes,kTrotecDefaultRepeat);
      break;
    case WHIRLPOOL_AC:
      sendWhirlpoolAC(sctx, state, nbytes,kWhirlpoolAcDefaultRepeat);
      break;
    default:
      return false;
  }
  return true;
}
