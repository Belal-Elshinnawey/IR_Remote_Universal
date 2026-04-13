// Copyright 2020-2021 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_Mirage.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kMirageHdrMark    8360
#define kMirageBitMark     554
#define kMirageHdrSpace   4248
#define kMirageOneSpace   1592
#define kMirageZeroSpace   545
#define kMirageGap        kDefaultMessageGap
#define kMirageFreq         38

void sendMirage(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kMirageHdrMark, kMirageHdrSpace,
               kMirageBitMark, kMirageOneSpace,
               kMirageBitMark, kMirageZeroSpace,
               kMirageBitMark, kMirageGap,
               data, nbytes, kMirageFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMirage(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict) {
  if (strict && nbits != kMirageBits) {
      return false;
  }

  if (!matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits,
                     kMirageHdrMark, kMirageHdrSpace,
                     kMirageBitMark, kMirageOneSpace,
                     kMirageBitMark, kMirageZeroSpace,
                     kMirageBitMark, kMirageGap, true,
                     kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  if (strict) {
    if (sumNibbles8(results->state, kMirageStateLength - 1, 0) !=
        results->state[kMirageStateLength - 1]) {
        return false;
    }
  }

  results->decode_type = MIRAGE;
  results->bits = nbits;
  return true;
}

void mirageAcStateReset(MirageProtocol *Mirage_) {
  static const uint8_t kReset[kMirageStateLength] = {
      0x56, 0x6C, 0x00, 0x00, 0x20, 0x1A, 0x00, 0x00,
      0x0C, 0x00, 0x0C, 0x00, 0x00, 0x00, 0x42};
  mirageAcSetRaw(Mirage_, kReset);
  Mirage_->_model = KKG9AC1;
}

void mirageAcBegin(void) {  }

void mirageAcSend(ir_send_ctx_t *sctx, MirageProtocol *Mirage_, const uint16_t repeat) {
  uint8_t tmp[kMirageStateLength];

  mirageAcGetRaw(Mirage_, tmp);

  sendMirage(sctx, tmp, kMirageStateLength, repeat);

  switch (Mirage_->_model) {
    case KKG29AC1:
      mirageAcSetCleanToggle(Mirage_, false);
      mirageAcSetLight(Mirage_, false);
      break;
    default:
      break;
  }
}

uint8_t mirageAcCalculateChecksum(const uint8_t *data) {
  return sumNibbles8(data, kMirageStateLength - 1, 0);
}

bool mirageAcValidChecksum(const uint8_t *data) {
  return mirageAcCalculateChecksum(data) == data[kMirageStateLength - 1];
}

void mirageAcChecksum(MirageProtocol *Mirage_) {
  Mirage_->Sum = mirageAcCalculateChecksum(Mirage_->remote_state);
}

void mirageAcGetRaw(MirageProtocol *Mirage_, uint8_t *output) {
  mirageAcChecksum(Mirage_);

  memcpy(output, Mirage_->remote_state, kMirageStateLength);
}

mirage_ac_remote_model_t mirageAcGetModelFromState(const uint8_t *state) {
  MirageProtocol p;
  memcpy(p.remote_state, state, kMirageStateLength);

  if (p.RecycleHeat || p.Filter || p.Sleep_Kkg29ac1 || p.CleanToggle ||
      p.IFeel || p.OffTimerEnable || p.OnTimerEnable) {
    return KKG29AC1;
  }

  if ((p.Minutes || p.Seconds) ||
      (p.OffTimerHours || p.OffTimerMins) ||
      (p.OnTimerHours || p.OnTimerMins)) {
    return KKG9AC1;
  }
  return KKG29AC1;
}

void mirageAcSetRaw(MirageProtocol *Mirage_, const uint8_t *data) {
  memcpy(Mirage_->remote_state, data, kMirageStateLength);
  Mirage_->_model = mirageAcGetModelFromState(data);
}

mirage_ac_remote_model_t mirageAcGetModel(MirageProtocol *Mirage_, const bool useRaw) {
  return useRaw ? mirageAcGetModelFromState(Mirage_->remote_state) : Mirage_->_model;
}

void mirageAcSetModel(MirageProtocol *Mirage_, const mirage_ac_remote_model_t model) {
  if (model != Mirage_->_model) {

    state_t st = mirageAcToCommon(Mirage_);
    const uint16_t ontimer = mirageAcGetOnTimer(Mirage_);
    const uint16_t offtimer = mirageAcGetOffTimer(Mirage_);
    const bool ifeel = mirageAcGetIFeel(Mirage_);
    const uint8_t sensor = (uint8_t)mirageAcGetSensorTemp(Mirage_);
    st.model = model;
    mirageAcFromCommon(Mirage_, st);
    mirageAcSetOnTimer(Mirage_, ontimer);
    mirageAcSetOffTimer(Mirage_, offtimer);
    mirageAcSetIFeel(Mirage_, ifeel);
    mirageAcSetSensorTemp(Mirage_, sensor);
  }
}

void mirageAcOn(MirageProtocol *Mirage_)  { mirageAcSetPower(Mirage_, true); }
void mirageAcOff(MirageProtocol *Mirage_) { mirageAcSetPower(Mirage_, false); }

void mirageAcSetPower(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      Mirage_->Power = on ? kMirageAcKKG29AC1PowerOn : kMirageAcKKG29AC1PowerOff;
      break;
    default:
      if (on) {
        Mirage_->SwingAndPower -= mirageAcGetPower(Mirage_) ? 0 : kMirageAcPowerOff;
      }
      else {
        Mirage_->SwingAndPower += mirageAcGetPower(Mirage_) ? kMirageAcPowerOff : 0;
      }
  }
}

bool mirageAcGetPower(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->Power == kMirageAcKKG29AC1PowerOn;
    default:       return Mirage_->SwingAndPower < kMirageAcPowerOff;
  }
}

uint8_t mirageAcGetMode(MirageProtocol *Mirage_) { return Mirage_->Mode; }

void mirageAcSetMode(MirageProtocol *Mirage_, const uint8_t mode) {
  switch (mode) {
    case kMirageAcCool:
    case kMirageAcDry:
    case kMirageAcHeat:
    case kMirageAcFan:
    case kMirageAcRecycle:
      Mirage_->Mode = mode;
      mirageAcSetTurbo(Mirage_, mirageAcGetTurbo(Mirage_));
      break;
    default:
      mirageAcSetMode(Mirage_, kMirageAcCool);
  }
}

void mirageAcSetTemp(MirageProtocol *Mirage_, const uint8_t degrees) {
  uint8_t celsius = MAX(degrees, (uint8_t)kMirageAcMinTemp);
  Mirage_->Temp = MIN(celsius, (uint8_t)kMirageAcMaxTemp) + kMirageAcTempOffset;
}

uint8_t mirageAcGetTemp(MirageProtocol *Mirage_) { return Mirage_->Temp - kMirageAcTempOffset; }

void mirageAcSetFan(MirageProtocol *Mirage_, const uint8_t speed) {
  Mirage_->Fan = (speed <= kMirageAcFanLow) ? speed : kMirageAcFanAuto;
}

uint8_t mirageAcGetFan(MirageProtocol *Mirage_) { return Mirage_->Fan; }

void mirageAcSetTurbo(MirageProtocol *Mirage_, const bool on) {
  const bool value = (on && (mirageAcGetMode(Mirage_) == kMirageAcCool));
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->Turbo_Kkg29ac1 = value; break;
    default:       Mirage_->Turbo_Kkg9ac1 = value;
  }
}

bool mirageAcGetTurbo(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->Turbo_Kkg29ac1;
    default:       return Mirage_->Turbo_Kkg9ac1;
  }
}

void mirageAcSetSleep(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->Sleep_Kkg29ac1 = on; break;
    default:       Mirage_->Sleep_Kkg9ac1 = on;
  }
}

bool mirageAcGetSleep(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->Sleep_Kkg29ac1;
    default:       return Mirage_->Sleep_Kkg9ac1;
  }
}

void mirageAcSetLight(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->LightToggle_Kkg29ac1 = on; break;
    default:       Mirage_->Light_Kkg9ac1 = on;
  }
}

bool mirageAcGetLight(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->LightToggle_Kkg29ac1;
    default:       return Mirage_->Light_Kkg9ac1;
  }
}

uint32_t mirageAcGetClock(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      return 0;
    default:
      return ((bcdToUint8(Mirage_->Hours) * 60) + bcdToUint8(Mirage_->Minutes)) * 60 +
             bcdToUint8(Mirage_->Seconds);
  }
}

void mirageAcSetClock(MirageProtocol *Mirage_, const uint32_t nr_of_seconds) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      Mirage_->Minutes = 0;
      Mirage_->Seconds = 0;
      break;
    default: {
      uint32_t remaining = MIN(nr_of_seconds, (uint32_t)(24 * 60 * 60 - 1));
      Mirage_->Seconds = uint8ToBcd(remaining % 60);
      remaining /= 60;
      Mirage_->Minutes = uint8ToBcd(remaining % 60);
      remaining /= 60;
      Mirage_->Hours = uint8ToBcd(remaining);
    }
  }
}

void mirageAcSetSwingV(MirageProtocol *Mirage_, const uint8_t position) {
  switch (position) {
    case kMirageAcSwingVOff:
    case kMirageAcSwingVLowest:
    case kMirageAcSwingVLow:
    case kMirageAcSwingVMiddle:
    case kMirageAcSwingVHigh:
    case kMirageAcSwingVHighest:
    case kMirageAcSwingVAuto:
      switch (Mirage_->_model) {
        case KKG29AC1:
          Mirage_->SwingV = (position != kMirageAcSwingVOff);
          break;
        default: {
          const bool power = mirageAcGetPower(Mirage_);
          Mirage_->SwingAndPower = position;
          mirageAcSetPower(Mirage_, power);
        }
      }
      break;
    default:
      mirageAcSetSwingV(Mirage_, kMirageAcSwingVAuto);
  }
}

uint8_t mirageAcGetSwingV(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      return Mirage_->SwingV ? kMirageAcSwingVAuto : kMirageAcSwingVOff;
    default:
      return Mirage_->SwingAndPower - (mirageAcGetPower(Mirage_) ? 0 : kMirageAcPowerOff);
  }
}

void mirageAcSetSwingH(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->SwingH = on; break;
    default: break;
  }
}

bool mirageAcGetSwingH(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->SwingH;
    default:       return false;
  }
}

void mirageAcSetQuiet(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->Quiet = on; break;
    default: break;
  }
}

bool mirageAcGetQuiet(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->Quiet;
    default:       return false;
  }
}

void mirageAcSetCleanToggle(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->CleanToggle = on; break;
    default: break;
  }
}

bool mirageAcGetCleanToggle(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->CleanToggle;
    default:       return false;
  }
}

void mirageAcSetFilter(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1: Mirage_->Filter = on; break;
    default: break;
  }
}

bool mirageAcGetFilter(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->Filter;
    default:       return false;
  }
}

void mirageAcSetIFeel(MirageProtocol *Mirage_, const bool on) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      Mirage_->IFeel = on;
      if (on) {
        if (!Mirage_->SensorTemp) {
            Mirage_->SensorTemp = mirageAcGetTemp(Mirage_);
        }
      } else {
        Mirage_->SensorTemp = 0;
      }
      break;
    default: break;
  }
}

bool mirageAcGetIFeel(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->IFeel;
    default:       return false;
  }
}

void mirageAcSetSensorTemp(MirageProtocol *Mirage_, const uint8_t degrees) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      Mirage_->SensorTemp = MIN((uint8_t)kMirageAcSensorTempMax, degrees) +
                           kMirageAcSensorTempOffset;
      break;
    default: break;
  }
}

uint16_t mirageAcGetSensorTemp(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1: return Mirage_->SensorTemp - kMirageAcSensorTempOffset;
    default:       return 0;
  }
}

uint16_t mirageAcGetOnTimer(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      return Mirage_->OnTimerEnable ? Mirage_->OnTimerHours * 60 + Mirage_->OnTimerMins : 0;
    default: return 0;
  }
}

void mirageAcSetOnTimer(MirageProtocol *Mirage_, const uint16_t nr_of_mins) {
  uint16_t mins = MIN(nr_of_mins, (uint16_t)(24 * 60));
  switch (Mirage_->_model) {
    case KKG29AC1:
      Mirage_->OnTimerEnable = (mins > 0);
      Mirage_->OnTimerHours = mins / 60;
      Mirage_->OnTimerMins = mins % 60;
      break;
    default: break;
  }
}

uint16_t mirageAcGetOffTimer(MirageProtocol *Mirage_) {
  switch (Mirage_->_model) {
    case KKG29AC1:
      return Mirage_->OffTimerEnable ? Mirage_->OffTimerHours * 60 + Mirage_->OffTimerMins : 0;
    default: return 0;
  }
}

void mirageAcSetOffTimer(MirageProtocol *Mirage_, const uint16_t nr_of_mins) {
  uint16_t mins = MIN(nr_of_mins, (uint16_t)(24 * 60));
  switch (Mirage_->_model) {
    case KKG29AC1:
      Mirage_->OffTimerEnable = (mins > 0);
      Mirage_->OffTimerHours = mins / 60;
      Mirage_->OffTimerMins = mins % 60;
      break;
    default: break;
  }
}

opmode_t mirageAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kMirageAcHeat: return kHeatOpMode;
    case kMirageAcDry:  return kDryOpMode;
    case kMirageAcFan:  return kFanOpMode;
    default:            return kCoolOpMode;
  }
}

fanspeed_t mirageAcToCommonFanSpeed(const uint8_t speed,
                                    const mirage_ac_remote_model_t model) {
  switch (model) {
    case KKG29AC1:
      switch (speed) {
        case kMirageAcKKG29AC1FanHigh: return kHighFanSpeed;
        case kMirageAcKKG29AC1FanMed:  return kMediumFanSpeed;
        case kMirageAcKKG29AC1FanLow:  return kLowFanSpeed;
        default:                       return kAutoFanSpeed;
      }
    default:
      switch (speed) {
        case kMirageAcFanHigh: return kHighFanSpeed;
        case kMirageAcFanMed:  return kMediumFanSpeed;
        case kMirageAcFanLow:  return kLowFanSpeed;
        default:               return kAutoFanSpeed;
      }
  }
}

uint8_t mirageAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kHeatOpMode: return kMirageAcHeat;
    case kDryOpMode:  return kMirageAcDry;
    case kFanOpMode:  return kMirageAcFan;
    default:          return kMirageAcCool;
  }
}

uint8_t mirageAcConvertFan(const fanspeed_t speed,
                           const mirage_ac_remote_model_t model) {
  uint8_t low;
  uint8_t med;
  switch (model) {
    case KKG29AC1:
      low = kMirageAcKKG29AC1FanLow;
      med = kMirageAcKKG29AC1FanMed;
      break;
    default:
      low = kMirageAcFanLow;
      med = kMirageAcFanMed;
  }
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return low;
    case kMediumFanSpeed: return med;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kMirageAcFanHigh;
    default:              return kMirageAcFanAuto;
  }
}

uint8_t mirageAcConvertSwingV(const swingv_t position) {
  switch (position) {
    case kHighestSwingV: return kMirageAcSwingVHighest;
    case kHighSwingV:    return kMirageAcSwingVHigh;
    case kMiddleSwingV:  return kMirageAcSwingVMiddle;
    case kLowSwingV:     return kMirageAcSwingVLow;
    case kLowestSwingV:  return kMirageAcSwingVLowest;
    case kOffSwingV:     return kMirageAcSwingVOff;
    default:             return kMirageAcSwingVAuto;
  }
}

swingv_t mirageAcToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kMirageAcSwingVHighest: return kHighestSwingV;
    case kMirageAcSwingVHigh:    return kHighSwingV;
    case kMirageAcSwingVMiddle:  return kMiddleSwingV;
    case kMirageAcSwingVLow:     return kLowSwingV;
    case kMirageAcSwingVLowest:  return kLowestSwingV;
    case kMirageAcSwingVAuto:    return kAutoSwingV;
    default:                     return kOffSwingV;
  }
}

state_t mirageAcToCommon(MirageProtocol *Mirage_) {
  state_t result;
  result.protocol = MIRAGE;
  result.model = Mirage_->_model;
  result.power = mirageAcGetPower(Mirage_);
  result.mode = mirageAcToCommonMode(Mirage_->Mode);
  result.celsius = true;
  result.degrees = mirageAcGetTemp(Mirage_);
  result.fanspeed = mirageAcToCommonFanSpeed(mirageAcGetFan(Mirage_), Mirage_->_model);
  result.swingv = mirageAcToCommonSwingV(mirageAcGetSwingV(Mirage_));
  result.swingh = mirageAcGetSwingH(Mirage_) ? kAutoSwingH : kOffSwingH;
  result.turbo = mirageAcGetTurbo(Mirage_);
  result.light = mirageAcGetLight(Mirage_);
  result.clean = mirageAcGetCleanToggle(Mirage_);
  result.filter = mirageAcGetFilter(Mirage_);
  result.sleep = mirageAcGetSleep(Mirage_) ? 0 : -1;
  result.quiet = mirageAcGetQuiet(Mirage_);
  result.clock = mirageAcGetClock(Mirage_) / 60;
  result.econo = false;
  result.beep = false;
  return result;
}

void mirageAcFromCommon(MirageProtocol *Mirage_, const state_t state) {
  mirageAcStateReset(Mirage_);
  Mirage_->_model = (mirage_ac_remote_model_t)state.model;
  mirageAcSetPower(Mirage_, state.power);
  mirageAcSetTemp(Mirage_, state.celsius ? (uint8_t)state.degrees
                                : (uint8_t)fahrenheitToCelsius(state.degrees));
  mirageAcSetMode(Mirage_, mirageAcConvertMode(state.mode));
  mirageAcSetFan(Mirage_, mirageAcConvertFan(state.fanspeed, Mirage_->_model));
  mirageAcSetTurbo(Mirage_, state.turbo);
  mirageAcSetSleep(Mirage_, state.sleep >= 0);
  mirageAcSetLight(Mirage_, state.light);
  mirageAcSetSwingV(Mirage_, mirageAcConvertSwingV(state.swingv));
  mirageAcSetSwingH(Mirage_, state.swingh != kOffSwingH);
  mirageAcSetQuiet(Mirage_, state.quiet);
  mirageAcSetCleanToggle(Mirage_, state.clean);
  mirageAcSetFilter(Mirage_, state.filter);
  mirageAcSetClock(Mirage_, (state.clock > 0) ? (uint32_t)state.clock * 60 : 0);
  mirageAcSetOnTimer(Mirage_, 0);
  mirageAcSetOffTimer(Mirage_, 0);
  mirageAcSetIFeel(Mirage_, false);
}

void mirageAcToString(MirageProtocol *Mirage_, char *buf, size_t cap) {
  addModelToString(buf, cap, MIRAGE, Mirage_->_model, false);
  addBoolToString(buf, cap, mirageAcGetPower(Mirage_), kPowerStr, true);
  addModeToString(buf, cap, Mirage_->Mode, 0xFF, kMirageAcCool,
                  kMirageAcHeat, kMirageAcDry, kMirageAcFan);
  addTempToString(buf, cap, mirageAcGetTemp(Mirage_), true, true);
  uint8_t fanlow;
  uint8_t fanmed;
  switch (Mirage_->_model) {
    case KKG29AC1:
      fanlow = kMirageAcKKG29AC1FanLow;
      fanmed = kMirageAcKKG29AC1FanMed;
      break;
    default:
      fanlow = kMirageAcFanLow;
      fanmed = kMirageAcFanMed;
  }
  addFanToString(buf, cap, Mirage_->Fan, kMirageAcFanHigh, fanlow,
                 kMirageAcFanAuto, kMirageAcFanAuto, fanmed, kMirageAcFanHigh);
  addBoolToString(buf, cap, mirageAcGetTurbo(Mirage_), kTurboStr, true);
  addBoolToString(buf, cap, mirageAcGetSleep(Mirage_), kSleepStr, true);
  switch (Mirage_->_model) {
    case KKG29AC1:
      addBoolToString(buf, cap, Mirage_->Quiet, kQuietStr, true);
      addToggleToString(buf, cap, mirageAcGetLight(Mirage_), kLightStr, true);
      addBoolToString(buf, cap, Mirage_->SwingV, kSwingVStr, true);
      addBoolToString(buf, cap, Mirage_->SwingH, kSwingHStr, true);
      addBoolToString(buf, cap, Mirage_->Filter, kFilterStr, true);
      addToggleToString(buf, cap, Mirage_->CleanToggle, kCleanStr, true);
      if (mirageAcGetOnTimer(Mirage_)) {
        minsToString(buf, cap, mirageAcGetOnTimer(Mirage_));
      }
      else {
        addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
      }
      if (mirageAcGetOffTimer(Mirage_)) {
        minsToString(buf, cap, mirageAcGetOffTimer(Mirage_));
      }
      else {
        addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
      }
      addBoolToString(buf, cap, Mirage_->IFeel, kIFeelStr, true);
      if (Mirage_->IFeel) {
        addIntToString(buf, cap, mirageAcGetSensorTemp(Mirage_), kSensorTempStr, true);
      }
      break;
    default:
      addBoolToString(buf, cap, mirageAcGetLight(Mirage_), kLightStr, true);
      addSwingVToString(buf, cap, mirageAcGetSwingV(Mirage_),
                        kMirageAcSwingVAuto,
                        kMirageAcSwingVHighest,
                        kMirageAcSwingVHigh,
                        0xFF,
                        kMirageAcSwingVMiddle,
                        0xFF,
                        kMirageAcSwingVLow,
                        kMirageAcSwingVLowest,
                        kMirageAcSwingVOff,
                        0xFF, 0xFF, 0xFF);
      minsToString(buf, cap, mirageAcGetClock(Mirage_) / 60);
  }
}
