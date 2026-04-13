// Copyright 2019 David Conran
#include <stdint.h>
#include <string.h>
#include "ir_Neoclima.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kNeoclimaHdrMark   6112
#define kNeoclimaHdrSpace  7391
#define kNeoclimaBitMark    537
#define kNeoclimaOneSpace  1651
#define kNeoclimaZeroSpace  571
#define kNeoclimaMinGap    kDefaultMessageGap
#define kNeoclimaFreq        38

void sendNeoclima(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kNeoclimaHdrMark, kNeoclimaHdrSpace,
               kNeoclimaBitMark, kNeoclimaOneSpace,
               kNeoclimaBitMark, kNeoclimaZeroSpace,
               kNeoclimaBitMark, kNeoclimaHdrSpace,
               data, nbytes, kNeoclimaFreq, false, 0, 50);
  add_ir_single_mark(sctx, kNeoclimaBitMark, kNeoclimaMinGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeNeoclima(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict) {
  if (strict && nbits != kNeoclimaBits) {
      return false;
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset, nbits,
                                kNeoclimaHdrMark, kNeoclimaHdrSpace,
                                kNeoclimaBitMark, kNeoclimaOneSpace,
                                kNeoclimaBitMark, kNeoclimaZeroSpace,
                                kNeoclimaBitMark, kNeoclimaHdrSpace, false,
                                kUseDefTol, 0, false);
  if (!used) {
      return false;
  }
  offset += used;

  uint64_t unused;
  if (!matchGeneric64(results->rawbuf + offset, &unused,
                      results->rawlen - offset, 0,
                      0, 0, 0, 0, 0, 0,
                      kNeoclimaBitMark, kNeoclimaHdrSpace, true,
                      kUseDefTol, 0, true)) {
      return false;
  }

  if (strict) {
    const uint16_t length = nbits / 8;
    if (length >= 2) {
      if (results->state[length - 1] !=
          sumBytes8(results->state, length - 1, 0)) {
          return false;
      }
    }
  }

  results->decode_type = NEOCLIMA;
  results->bits = nbits;
  return true;
}

uint8_t neoclimaAcCalcChecksum(const uint8_t state[], const uint16_t length) {
  if (length == 0) {
      return state[0];
  }
  return sumBytes8(state, length - 1, 0);
}

bool neoclimaAcValidChecksum(const uint8_t state[], const uint16_t length) {
  if (length < 2) {
      return true;
  }
  return (state[length - 1] == neoclimaAcCalcChecksum(state, length));
}

void neoclimaAcChecksum(NeoclimaProtocol *Neoclima_,
                               const uint16_t length) {
  if (length < 2) {
      return;
  }
  Neoclima_->Sum = neoclimaAcCalcChecksum(Neoclima_->remote_state, length);
}

void neoclimaAcStateReset(NeoclimaProtocol *Neoclima_) {
  static const uint8_t kReset[kNeoclimaStateLength] = {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x6A, 0x00, 0x2A, 0xA5};
  neoclimaAcSetRaw(Neoclima_, kReset, kNeoclimaStateLength);
}

void neoclimaAcBegin(void) {  }

void neoclimaAcSend(ir_send_ctx_t *sctx, NeoclimaProtocol *Neoclima_, const uint16_t repeat) {
  uint8_t tmp[kNeoclimaStateLength];
  neoclimaAcGetRaw(Neoclima_, tmp);
  sendNeoclima(sctx, tmp, kNeoclimaStateLength, repeat);
}

void neoclimaAcGetRaw(NeoclimaProtocol *Neoclima_, uint8_t *output) {
  neoclimaAcChecksum(Neoclima_, kNeoclimaStateLength);

  memcpy(output, Neoclima_->remote_state, kNeoclimaStateLength);
}

void neoclimaAcSetRaw(NeoclimaProtocol *Neoclima_, const uint8_t new_code[],
                      const uint16_t length) {
  memcpy(Neoclima_->remote_state, new_code,
         MIN(length, (uint16_t)kNeoclimaStateLength));
}

void neoclimaAcSetButton(NeoclimaProtocol *Neoclima_, const uint8_t button) {
  switch (button) {
    case kNeoclimaButtonPower:
    case kNeoclimaButtonMode:
    case kNeoclimaButtonTempUp:
    case kNeoclimaButtonTempDown:
    case kNeoclimaButtonSwing:
    case kNeoclimaButtonFanSpeed:
    case kNeoclimaButtonAirFlow:
    case kNeoclimaButtonHold:
    case kNeoclimaButtonSleep:
    case kNeoclimaButtonLight:
    case kNeoclimaButtonEye:
    case kNeoclimaButtonFollow:
    case kNeoclimaButtonIon:
    case kNeoclimaButtonFresh:
    case kNeoclimaButton8CHeat:
    case kNeoclimaButtonTurbo:
    case kNeoclimaButtonEcono:
    case kNeoclimaButtonTempUnit:
      Neoclima_->Button = button;
      break;
    default:
      Neoclima_->Button = kNeoclimaButtonPower;
  }
}

uint8_t neoclimaAcGetButton(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Button;
}

void neoclimaAcOn(NeoclimaProtocol *Neoclima_)  {
  neoclimaAcSetPower(Neoclima_, true);
}
void neoclimaAcOff(NeoclimaProtocol *Neoclima_) {
  neoclimaAcSetPower(Neoclima_, false);
}

void neoclimaAcSetPower(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonPower;
  Neoclima_->Power = on;
}

bool neoclimaAcGetPower(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Power;
}

void neoclimaAcSetMode(NeoclimaProtocol *Neoclima_, const uint8_t mode) {
  switch (mode) {
    case kNeoclimaDry:

      neoclimaAcSetFan(Neoclima_, kNeoclimaFanLow);
      __attribute__((fallthrough));
    case kNeoclimaAuto:
    case kNeoclimaCool:
    case kNeoclimaFan:
    case kNeoclimaHeat:
      Neoclima_->Mode = mode;
      Neoclima_->Button = kNeoclimaButtonMode;
      break;
    default:
      Neoclima_->Mode = kNeoclimaAuto;
      Neoclima_->Button = kNeoclimaButtonMode;
  }
}

uint8_t neoclimaAcGetMode(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Mode;
}

uint8_t neoclimaAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kNeoclimaCool;
    case kHeatOpMode: return kNeoclimaHeat;
    case kDryOpMode:  return kNeoclimaDry;
    case kFanOpMode:  return kNeoclimaFan;
    default:          return kNeoclimaAuto;
  }
}

opmode_t neoclimaAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kNeoclimaCool: return kCoolOpMode;
    case kNeoclimaHeat: return kHeatOpMode;
    case kNeoclimaDry:  return kDryOpMode;
    case kNeoclimaFan:  return kFanOpMode;
    default:            return kAutoOpMode;
  }
}

void neoclimaAcSetTemp(NeoclimaProtocol *Neoclima_, const uint8_t temp,
                       const bool celsius) {
  uint8_t oldtemp = neoclimaAcGetTemp(Neoclima_);
  Neoclima_->UseFah = !celsius;
  const uint8_t min_temp = celsius ? (uint8_t)kNeoclimaMinTempC
                                   : (uint8_t)kNeoclimaMinTempF;
  const uint8_t max_temp = celsius ? (uint8_t)kNeoclimaMaxTempC
                                   : (uint8_t)kNeoclimaMaxTempF;
  const uint8_t newtemp = MIN(max_temp, MAX(min_temp, temp));
  if (oldtemp > newtemp) {
    Neoclima_->Button = kNeoclimaButtonTempDown;
  }
  else if (newtemp > oldtemp) {
    Neoclima_->Button = kNeoclimaButtonTempUp;
  }
  Neoclima_->Temp = newtemp - min_temp;
}

uint8_t neoclimaAcGetTemp(NeoclimaProtocol *Neoclima_) {
  const uint8_t min_temp = neoclimaAcGetTempUnits(Neoclima_)
                               ? (uint8_t)kNeoclimaMinTempC
                               : (uint8_t)kNeoclimaMinTempF;
  return Neoclima_->Temp + min_temp;
}

void neoclimaAcSetFan(NeoclimaProtocol *Neoclima_, const uint8_t speed) {
  Neoclima_->Button = kNeoclimaButtonFanSpeed;
  if (Neoclima_->Mode == kNeoclimaDry) {
    Neoclima_->Fan = kNeoclimaFanLow;
    return;
  }
  switch (speed) {
    case kNeoclimaFanAuto:
    case kNeoclimaFanHigh:
    case kNeoclimaFanMed:
    case kNeoclimaFanLow:
      Neoclima_->Fan = speed;
      break;
    default:
      Neoclima_->Fan = kNeoclimaFanAuto;
  }
}

uint8_t neoclimaAcGetFan(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Fan;
}

uint8_t neoclimaAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kNeoclimaFanLow;
    case kMediumFanSpeed: return kNeoclimaFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kNeoclimaFanHigh;
    default:              return kNeoclimaFanAuto;
  }
}

fanspeed_t neoclimaAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kNeoclimaFanHigh: return kMaxFanSpeed;
    case kNeoclimaFanMed:  return kMediumFanSpeed;
    case kNeoclimaFanLow:  return kMinFanSpeed;
    default:               return kAutoFanSpeed;
  }
}

void neoclimaAcSetSleep(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonSleep;
  Neoclima_->Sleep = on;
}

bool neoclimaAcGetSleep(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Sleep;
}

void neoclimaAcSetSwingV(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonSwing;
  Neoclima_->SwingV = (on ? kNeoclimaSwingVOn : kNeoclimaSwingVOff);
}

bool neoclimaAcGetSwingV(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->SwingV == kNeoclimaSwingVOn;
}

void neoclimaAcSetSwingH(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonAirFlow;
  Neoclima_->SwingH = !on;
}

bool neoclimaAcGetSwingH(NeoclimaProtocol *Neoclima_) {
  return !Neoclima_->SwingH;
}

void neoclimaAcSetTurbo(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonTurbo;
  Neoclima_->Turbo = on;
}

bool neoclimaAcGetTurbo(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Turbo;
}

void neoclimaAcSetEcono(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonEcono;
  Neoclima_->Econo = on;
}

bool neoclimaAcGetEcono(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Econo;
}

void neoclimaAcSetFresh(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonFresh;
  Neoclima_->Fresh = on;
}

bool neoclimaAcGetFresh(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Fresh;
}

void neoclimaAcSetHold(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonHold;
  Neoclima_->Hold = on;
}

bool neoclimaAcGetHold(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Hold;
}

void neoclimaAcSetIon(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonIon;
  Neoclima_->Ion = on;
}

bool neoclimaAcGetIon(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Ion;
}

void neoclimaAcSetLight(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonLight;
  Neoclima_->Light = on;
}

bool neoclimaAcGetLight(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Light;
}

void neoclimaAcSet8CHeat(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButton8CHeat;
  Neoclima_->CHeat = on;
}

bool neoclimaAcGet8CHeat(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->CHeat;
}

void neoclimaAcSetEye(NeoclimaProtocol *Neoclima_, const bool on) {
  Neoclima_->Button = kNeoclimaButtonEye;
  Neoclima_->Eye = on;
}

bool neoclimaAcGetEye(NeoclimaProtocol *Neoclima_) {
  return Neoclima_->Eye;
}

bool neoclimaAcGetTempUnits(NeoclimaProtocol *Neoclima_) {
  return !Neoclima_->UseFah;
}

bool neoclimaAcGetFollow(NeoclimaProtocol *Neoclima_) {
  return (Neoclima_->Follow & kNeoclimaFollowMe) == kNeoclimaFollowMe;
}

state_t neoclimaAcToCommon(NeoclimaProtocol *Neoclima_) {
  state_t result;
  result.protocol = NEOCLIMA;
  result.model = -1;
  result.power = Neoclima_->Power;
  result.mode = neoclimaAcToCommonMode(Neoclima_->Mode);
  result.celsius = neoclimaAcGetTempUnits(Neoclima_);
  result.degrees = neoclimaAcGetTemp(Neoclima_);
  result.fanspeed = neoclimaAcToCommonFanSpeed(Neoclima_->Fan);
  result.swingv = neoclimaAcGetSwingV(Neoclima_) ? kAutoSwingV : kOffSwingV;
  result.swingh = neoclimaAcGetSwingH(Neoclima_) ? kAutoSwingH : kOffSwingH;
  result.turbo = Neoclima_->Turbo;
  result.econo = Neoclima_->Econo;
  result.light = Neoclima_->Light;
  result.filter = Neoclima_->Ion;
  result.sleep = Neoclima_->Sleep ? 0 : -1;
  result.quiet = false;
  result.clean = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void neoclimaAcToString(NeoclimaProtocol *Neoclima_, char *buf, size_t cap) {
  addBoolToString(buf, cap, Neoclima_->Power, kPowerStr, false);
  addModeToString(buf, cap, Neoclima_->Mode, kNeoclimaAuto, kNeoclimaCool,
                  kNeoclimaHeat, kNeoclimaDry, kNeoclimaFan);
  addTempToString(buf, cap, neoclimaAcGetTemp(Neoclima_),
                  neoclimaAcGetTempUnits(Neoclima_), true);
  addFanToString(buf, cap, Neoclima_->Fan, kNeoclimaFanHigh, kNeoclimaFanLow,
                 kNeoclimaFanAuto, kNeoclimaFanAuto, kNeoclimaFanMed,
                 kNeoclimaFanHigh);
  addBoolToString(buf, cap, neoclimaAcGetSwingV(Neoclima_), kSwingVStr, true);
  addBoolToString(buf, cap, neoclimaAcGetSwingH(Neoclima_), kSwingHStr, true);
  addBoolToString(buf, cap, Neoclima_->Sleep, kSleepStr, true);
  addBoolToString(buf, cap, Neoclima_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, Neoclima_->Econo, kEconoStr, true);
  addBoolToString(buf, cap, Neoclima_->Hold, kHoldStr, true);
  addBoolToString(buf, cap, Neoclima_->Ion, kIonStr, true);
  addBoolToString(buf, cap, Neoclima_->Eye, kEyeStr, true);
  addBoolToString(buf, cap, Neoclima_->Light, kLightStr, true);
  addBoolToString(buf, cap, neoclimaAcGetFollow(Neoclima_), kFollowStr, true);
  addBoolToString(buf, cap, Neoclima_->CHeat, k8CHeatStr, true);
  addBoolToString(buf, cap, Neoclima_->Fresh, kFreshStr, true);
  addIntToString(buf, cap, Neoclima_->Button, kButtonStr, true);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  const char *btn_str;
  switch (Neoclima_->Button) {
    case kNeoclimaButtonPower:    btn_str = kPowerStr; break;
    case kNeoclimaButtonMode:     btn_str = kModeStr; break;
    case kNeoclimaButtonTempUp:   btn_str = kTempUpStr; break;
    case kNeoclimaButtonTempDown: btn_str = kTempDownStr; break;
    case kNeoclimaButtonSwing:    btn_str = kSwingStr; break;
    case kNeoclimaButtonFanSpeed: btn_str = kFanStr; break;
    case kNeoclimaButtonAirFlow:  btn_str = kAirFlowStr; break;
    case kNeoclimaButtonHold:     btn_str = kHoldStr; break;
    case kNeoclimaButtonSleep:    btn_str = kSleepStr; break;
    case kNeoclimaButtonLight:    btn_str = kLightStr; break;
    case kNeoclimaButtonEye:      btn_str = kEyeStr; break;
    case kNeoclimaButtonFollow:   btn_str = kFollowStr; break;
    case kNeoclimaButtonIon:      btn_str = kIonStr; break;
    case kNeoclimaButtonFresh:    btn_str = kFreshStr; break;
    case kNeoclimaButton8CHeat:   btn_str = k8CHeatStr; break;
    case kNeoclimaButtonTurbo:    btn_str = kTurboStr; break;
    case kNeoclimaButtonEcono:    btn_str = kEconoStr; break;
    case kNeoclimaButtonTempUnit: btn_str = kCelsiusFahrenheitStr; break;
    default:                      btn_str = kUnknownStr;
  }
  addLabeledString(buf, cap, btn_str, "", false);
  addLabeledString(buf, cap, ")", "", false);
}
