// Copyright 2017 Ville Skyttä (scop)
// Copyright 2017, 2018 David Conran

#include "ir_Gree.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kGreeHdrMark           9000
#define kGreeHdrSpace          4500
#define kGreeBitMark           620
#define kGreeOneSpace          1600
#define kGreeZeroSpace         540
#define kGreeMsgSpace          19980
#define kGreeBlockFooter       0x2
#define kGreeBlockFooterBits   3

void sendGree(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
              const uint16_t repeat) {
  if (nbytes < kGreeStateLength) {
      return;
  }

  reset_ir_data_burst(sctx);

  sendGeneric8(sctx, kGreeHdrMark, kGreeHdrSpace,
               kGreeBitMark, kGreeOneSpace,
               kGreeBitMark, kGreeZeroSpace,
               0, 0, data, 4, 38, false, 0, 50);

  sendData(sctx, kGreeBitMark, kGreeOneSpace, kGreeBitMark, kGreeZeroSpace,
           kGreeBlockFooter, kGreeBlockFooterBits, false);
  add_ir_single_mark(sctx, kGreeBitMark, kGreeMsgSpace);

  sendGeneric8(sctx, 0, 0,
               kGreeBitMark, kGreeOneSpace,
               kGreeBitMark, kGreeZeroSpace,
               kGreeBitMark, kGreeMsgSpace,
               data + 4, nbytes - 4, 38, false, 0, 50);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendGree64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat) {
  if (nbits != kGreeBits) {
      return;
  }

  enableIROut(sctx, 38, 50);
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kGreeHdrMark, kGreeHdrSpace);

  for (int16_t i = 8; i <= nbits; i += 8) {
    sendData(sctx, kGreeBitMark, kGreeOneSpace, kGreeBitMark, kGreeZeroSpace,
             (data >> (nbits - i)) & 0xFF, 8, false);
    if (i == nbits / 2) {

      sendData(sctx, kGreeBitMark, kGreeOneSpace, kGreeBitMark, kGreeZeroSpace,
               kGreeBlockFooter, kGreeBlockFooterBits, false);
      add_ir_single_mark(sctx, kGreeBitMark, kGreeMsgSpace);
    }
  }

  add_ir_single_mark(sctx, kGreeBitMark, kGreeMsgSpace);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeGree(decode_results* results, uint16_t offset,
                const uint16_t nbits, const bool strict) {
  if (results->rawlen <=
      2 * (nbits + kGreeBlockFooterBits) + (kHeader + kFooter + 1) - 1 + offset) {
    return false;
  }
  if (strict && nbits != kGreeBits) {
      return false;
  }

  uint16_t used;

  used = matchGeneric8(results->rawbuf + offset, results->state,
                     results->rawlen - offset, nbits / 2,
                     kGreeHdrMark, kGreeHdrSpace,
                     kGreeBitMark, kGreeOneSpace,
                     kGreeBitMark, kGreeZeroSpace,
                     0, 0, false,
                     kUseDefTol, kMarkExcess, false);
  if (used == 0) {
      return false;
  }
  offset += used;

  match_result_t data_result;
  data_result = matchData(&(results->rawbuf[offset]), kGreeBlockFooterBits,
                          kGreeBitMark, kGreeOneSpace,
                          kGreeBitMark, kGreeZeroSpace,
                          kUseDefTol, kMarkExcess, false, true);
  if (data_result.success == false) {
      return false;
  }
  if (data_result.data != kGreeBlockFooter) {
      return false;
  }
  offset += data_result.used;

  if (!matchGeneric8(results->rawbuf + offset, results->state + 4,
                   results->rawlen - offset, nbits / 2,
                   kGreeBitMark, kGreeMsgSpace,
                   kGreeBitMark, kGreeOneSpace,
                   kGreeBitMark, kGreeZeroSpace,
                   kGreeBitMark, kGreeMsgSpace, true,
                   kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  results->decode_type = GREE;
  results->bits = nbits;
  return true;
}

#define kGreeChecksumStart 10U

uint8_t greeCalcBlockChecksum(const uint8_t *block, const uint16_t length) {
  uint8_t sum = kGreeChecksumStart;
  for (uint8_t i = 0; i < 4 && i < length - 1; i++, block++) {
    sum += (*block & 0x0F);
  }
  for (uint8_t i = 4; i < length - 1; i++, block++) {
      sum += (*block >> 4);
  }
  return sum & 0x0F;
}

void greeAcChecksum(GreeProtocol *Gree_) {
  Gree_->Sum = greeCalcBlockChecksum(Gree_->remote_state, kGreeStateLength);
}

bool greeAcValidChecksum(const uint8_t state[], const uint16_t length) {
  return GETBITS8(state[length - 1], kHighNibble, kNibbleSize) ==
         greeCalcBlockChecksum(state, length);
}

void greeAcFixup(GreeProtocol *Gree_) {
  greeAcSetPower(Gree_, greeAcGetPower(Gree_));
  greeAcChecksum(Gree_);
}

void greeAcStateReset(GreeProtocol *Gree_) {
  memset(Gree_->remote_state, 0, sizeof Gree_->remote_state);
  Gree_->Temp = 9;
  Gree_->Light = true;
  Gree_->unknown1 = 5;
  Gree_->unknown2 = 4;
}

void greeAcBegin(void) {  }

void greeAcSend(ir_send_ctx_t *sctx, GreeProtocol *Gree_, const uint16_t repeat) {
  uint8_t tmp[kGreeStateLength];

  greeAcGetRaw(Gree_, tmp);

  sendGree(sctx, tmp, kGreeStateLength, repeat);
}

void greeAcGetRaw(GreeProtocol *Gree_, uint8_t *output) {
  greeAcFixup(Gree_);

  memcpy(output, Gree_->remote_state, kGreeStateLength);
}

void greeAcSetRaw(GreeProtocol *Gree_, const uint8_t new_code[]) {
  memcpy(Gree_->remote_state, new_code, kGreeStateLength);
  if (Gree_->Power) {
    if (Gree_->ModelA) {
        Gree_->_model = YAW1F;
    }
    else {
        Gree_->_model = YBOFB;
    }
  }
  if (Gree_->Mode == kGreeEcono) {
      Gree_->_model = YX1FSF;
  }
}

void greeAcSetModel(GreeProtocol *Gree_, const gree_ac_remote_model_t model) {
  switch (model) {
    case YAW1F:
    case YBOFB:
    case YX1FSF: Gree_->_model = model; break;
    default:     Gree_->_model = YAW1F;
  }
}

gree_ac_remote_model_t greeAcGetModel(GreeProtocol *Gree_) { return Gree_->_model; }

void greeAcOn(GreeProtocol *Gree_)  { greeAcSetPower(Gree_, true); }
void greeAcOff(GreeProtocol *Gree_) { greeAcSetPower(Gree_, false); }

void greeAcSetPower(GreeProtocol *Gree_, const bool on) {
  Gree_->Power = on;
  Gree_->ModelA = (on && Gree_->_model == YAW1F);
}

bool greeAcGetPower(GreeProtocol *Gree_) { return Gree_->Power; }

void greeAcSetUseFahrenheit(GreeProtocol *Gree_, const bool on) { Gree_->UseFahrenheit = on; }
bool greeAcGetUseFahrenheit(GreeProtocol *Gree_) { return Gree_->UseFahrenheit; }

void greeAcSetTemp(GreeProtocol *Gree_, const uint8_t temp, const bool fahrenheit) {
  float safecelsius = temp;
  if (fahrenheit) {
      safecelsius = fahrenheitToCelsius(temp + 0.6f);
  }
  greeAcSetUseFahrenheit(Gree_, fahrenheit);
  if (safecelsius < (float)kGreeMinTempC) {
      safecelsius = (float)kGreeMinTempC;
  }
  if (safecelsius > (float)kGreeMaxTempC) {
      safecelsius = (float)kGreeMaxTempC;
  }
  if (Gree_->Mode == kGreeAuto) {
      safecelsius = 25;
  }
  Gree_->Temp = (uint8_t)safecelsius - kGreeMinTempC;
  Gree_->TempExtraDegreeF = ((uint8_t)(safecelsius * 2) & 1);
}

uint8_t greeAcGetTemp(GreeProtocol *Gree_) {
  uint8_t deg = kGreeMinTempC + Gree_->Temp;
  if (Gree_->UseFahrenheit) {
    deg = (uint8_t)celsiusToFahrenheit(deg);
    if (Gree_->TempExtraDegreeF) {
        deg++;
    }
    deg = MAX(deg, (uint8_t)kGreeMinTempF);
  }
  return deg;
}

void greeAcSetFan(GreeProtocol *Gree_, const uint8_t speed) {
  uint8_t fan = MIN((uint8_t)kGreeFanMax, speed);
  if (Gree_->Mode == kGreeDry) {
      fan = 1;
  }
  Gree_->Fan = fan;
}

uint8_t greeAcGetFan(GreeProtocol *Gree_) { return Gree_->Fan; }

void greeAcSetMode(GreeProtocol *Gree_, const uint8_t new_mode) {
  uint8_t mode = new_mode;
  switch (mode) {
    case kGreeAuto: greeAcSetTemp(Gree_, 25, false); break;
    case kGreeDry:  greeAcSetFan(Gree_, 1); break;
    case kGreeCool:
    case kGreeFan:
    case kGreeEcono:
    case kGreeHeat: break;
    default: mode = kGreeAuto;
  }
  Gree_->Mode = mode;
}

uint8_t greeAcGetMode(GreeProtocol *Gree_) { return Gree_->Mode; }

void greeAcSetLight(GreeProtocol *Gree_, const bool on) { Gree_->Light = on; }
bool greeAcGetLight(GreeProtocol *Gree_) { return Gree_->Light; }
void greeAcSetIFeel(GreeProtocol *Gree_, const bool on) { Gree_->IFeel = on; }
bool greeAcGetIFeel(GreeProtocol *Gree_) { return Gree_->IFeel; }
void greeAcSetWiFi(GreeProtocol *Gree_, const bool on) { Gree_->WiFi = on; }
bool greeAcGetWiFi(GreeProtocol *Gree_) { return Gree_->WiFi; }
void greeAcSetXFan(GreeProtocol *Gree_, const bool on) { Gree_->Xfan = on; }
bool greeAcGetXFan(GreeProtocol *Gree_) { return Gree_->Xfan; }
void greeAcSetSleep(GreeProtocol *Gree_, const bool on) { Gree_->Sleep = on; }
bool greeAcGetSleep(GreeProtocol *Gree_) { return Gree_->Sleep; }
void greeAcSetTurbo(GreeProtocol *Gree_, const bool on) { Gree_->Turbo = on; }
bool greeAcGetTurbo(GreeProtocol *Gree_) { return Gree_->Turbo; }

void greeAcSetEcono(GreeProtocol *Gree_, const bool on) {
  Gree_->Econo = on;
  if (on && greeAcGetModel(Gree_) == YX1FSF) {
      greeAcSetMode(Gree_, kGreeEcono);
  }
}

bool greeAcGetEcono(GreeProtocol *Gree_) { return Gree_->Econo || greeAcGetMode(Gree_) == kGreeEcono; }

void greeAcSetSwingVertical(GreeProtocol *Gree_, const bool automatic, const uint8_t position) {
  Gree_->SwingAuto = automatic;
  uint8_t new_position = position;
  if (!automatic) {
    switch (position) {
      case kGreeSwingUp:
      case kGreeSwingMiddleUp:
      case kGreeSwingMiddle:
      case kGreeSwingMiddleDown:
      case kGreeSwingDown: break;
      default: new_position = kGreeSwingLastPos;
    }
  } else {
    switch (position) {
      case kGreeSwingAuto:
      case kGreeSwingDownAuto:
      case kGreeSwingMiddleAuto:
      case kGreeSwingUpAuto: break;
      default: new_position = kGreeSwingAuto;
    }
  }
  Gree_->SwingV = new_position;
}

bool greeAcGetSwingVerticalAuto(GreeProtocol *Gree_) { return Gree_->SwingAuto; }
uint8_t greeAcGetSwingVerticalPosition(GreeProtocol *Gree_) { return Gree_->SwingV; }
uint8_t greeAcGetSwingHorizontal(GreeProtocol *Gree_) { return Gree_->SwingH; }

void greeAcSetSwingHorizontal(GreeProtocol *Gree_, const uint8_t position) {
  if (position <= kGreeSwingHMaxRight) {
      Gree_->SwingH = position;
  }
  else {
      Gree_->SwingH = kGreeSwingHOff;
  }
}

void greeAcSetTimerEnabled(GreeProtocol *Gree_, const bool on) { Gree_->TimerEnabled = on; }

uint16_t greeAcGetTimer(GreeProtocol *Gree_) {
  uint16_t hrs = bcdToUint8((Gree_->TimerTensHr << kNibbleSize) |
                            Gree_->TimerHours);
  return hrs * 60 + (Gree_->TimerHalfHr ? 30 : 0);
}

void greeAcSetTimer(GreeProtocol *Gree_, const uint16_t minutes) {
  uint16_t mins = MIN((uint16_t)kGreeTimerMax, minutes);
  greeAcSetTimerEnabled(Gree_, mins >= 30);
  uint8_t hours = mins / 60;
  Gree_->TimerHalfHr = (mins % 60) >= 30;
  Gree_->TimerTensHr = hours / 10;
  Gree_->TimerHours = hours % 10;
}

void greeAcSetDisplayTempSource(GreeProtocol *Gree_, const uint8_t mode) { Gree_->DisplayTemp = mode; }
uint8_t greeAcGetDisplayTempSource(GreeProtocol *Gree_) { return Gree_->DisplayTemp; }

uint8_t greeAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kGreeCool;
    case kHeatOpMode: return kGreeHeat;
    case kDryOpMode:  return kGreeDry;
    case kFanOpMode:  return kGreeFan;
    default:          return kGreeAuto;
  }
}

uint8_t greeAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kGreeFanMin;
    case kLowFanSpeed:
    case kMediumFanSpeed: return kGreeFanMax - 1;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kGreeFanMax;
    default:              return kGreeFanAuto;
  }
}

uint8_t greeAcConvertSwingV(const swingv_t swingv) {
  switch (swingv) {
    case kHighestSwingV: return kGreeSwingUp;
    case kHighSwingV:    return kGreeSwingMiddleUp;
    case kMiddleSwingV:  return kGreeSwingMiddle;
    case kLowSwingV:     return kGreeSwingMiddleDown;
    case kLowestSwingV:  return kGreeSwingDown;
    default:             return kGreeSwingAuto;
  }
}

uint8_t greeAcConvertSwingH(const swingh_t swingh) {
  switch (swingh) {
    case kAutoSwingH:     return kGreeSwingHAuto;
    case kLeftMaxSwingH:  return kGreeSwingHMaxLeft;
    case kLeftSwingH:     return kGreeSwingHLeft;
    case kMiddleSwingH:   return kGreeSwingHMiddle;
    case kRightSwingH:    return kGreeSwingHRight;
    case kRightMaxSwingH: return kGreeSwingHMaxRight;
    default:              return kGreeSwingHOff;
  }
}

opmode_t greeAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kGreeCool: return kCoolOpMode;
    case kGreeHeat: return kHeatOpMode;
    case kGreeDry:  return kDryOpMode;
    case kGreeFan:  return kFanOpMode;
    default:        return kAutoOpMode;
  }
}

fanspeed_t greeAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kGreeFanMax:     return kMaxFanSpeed;
    case kGreeFanMax - 1: return kMediumFanSpeed;
    case kGreeFanMin:     return kMinFanSpeed;
    default:              return kAutoFanSpeed;
  }
}

swingv_t greeAcToCommonSwingV(const uint8_t pos) {
  switch (pos) {
    case kGreeSwingUp:         return kHighestSwingV;
    case kGreeSwingMiddleUp:   return kHighSwingV;
    case kGreeSwingMiddle:     return kMiddleSwingV;
    case kGreeSwingMiddleDown: return kLowSwingV;
    case kGreeSwingDown:       return kLowestSwingV;
    default:                   return kAutoSwingV;
  }
}

swingh_t greeAcToCommonSwingH(const uint8_t pos) {
  switch (pos) {
    case kGreeSwingHAuto:     return kAutoSwingH;
    case kGreeSwingHMaxLeft:  return kLeftMaxSwingH;
    case kGreeSwingHLeft:     return kLeftSwingH;
    case kGreeSwingHMiddle:   return kMiddleSwingH;
    case kGreeSwingHRight:    return kRightSwingH;
    case kGreeSwingHMaxRight: return kRightMaxSwingH;
    default:                  return kOffSwingH;
  }
}

state_t greeAcToCommon(GreeProtocol *Gree_) {
  state_t result;
  result.protocol = GREE;
  result.model = Gree_->_model;
  result.power = Gree_->Power;
  result.mode = greeAcToCommonMode(Gree_->Mode);
  result.celsius = !Gree_->UseFahrenheit;
  result.degrees = greeAcGetTemp(Gree_);
  result.fanspeed = greeAcToCommonFanSpeed(Gree_->Fan);
  if (Gree_->SwingAuto) {
      result.swingv = kAutoSwingV;
  }
  else {
      result.swingv = greeAcToCommonSwingV(Gree_->SwingV);
  }
  result.swingh = greeAcToCommonSwingH(Gree_->SwingH);
  result.turbo = Gree_->Turbo;
  result.econo = greeAcGetEcono(Gree_);
  result.light = Gree_->Light;
  result.clean = Gree_->Xfan;
  result.sleep = Gree_->Sleep ? 0 : -1;
  result.quiet = false;
  result.filter = false;
  result.beep = false;
  result.clock = -1;
  return result;
}

void greeAcToString(GreeProtocol *Gree_, char *buf, size_t cap) {
  addModelToString(buf, cap, GREE, Gree_->_model, false);
  addBoolToString(buf, cap, Gree_->Power, kPowerStr, true);
  if (Gree_->_model == YX1FSF && Gree_->Mode == kGreeEcono) {
    addIntToString(buf, cap, Gree_->Mode, kModeStr, true);
    addLabeledString(buf, cap, kEconoStr, "", false);
  } else {
    addModeToString(buf, cap, Gree_->Mode, kGreeAuto, kGreeCool, kGreeHeat,
                    kGreeDry, kGreeFan);
  }
  addTempToString(buf, cap, greeAcGetTemp(Gree_), !Gree_->UseFahrenheit, true);
  addFanToString(buf, cap, Gree_->Fan, kGreeFanMax, kGreeFanMin, kGreeFanAuto,
                 kGreeFanAuto, kGreeFanMed, kGreeFanMax);
  addBoolToString(buf, cap, Gree_->Turbo, kTurboStr, true);
  addBoolToString(buf, cap, Gree_->Econo, kEconoStr, true);
  addBoolToString(buf, cap, Gree_->IFeel, kIFeelStr, true);
  addBoolToString(buf, cap, Gree_->WiFi, kWifiStr, true);
  addBoolToString(buf, cap, Gree_->Xfan, kXFanStr, true);
  addBoolToString(buf, cap, Gree_->Light, kLightStr, true);
  addBoolToString(buf, cap, Gree_->Sleep, kSleepStr, true);
  addLabeledString(buf, cap, Gree_->SwingAuto ? kAutoStr : kManualStr,
                   kSwingVModeStr, true);
  addIntToString(buf, cap, Gree_->SwingV, kSwingVStr, true);
  addSwingHToString(buf, cap, Gree_->SwingH, kGreeSwingHAuto, kGreeSwingHMaxLeft,
                    kGreeSwingHLeft, kGreeSwingHMiddle,
                    kGreeSwingHRight, kGreeSwingHMaxRight,
                    kGreeSwingHOff, 0xFF, 0xFF, 0xFF, 0xFF);
  if (Gree_->TimerEnabled) {
    minsToString(buf, cap, greeAcGetTimer(Gree_));
  }
  else {
    addLabeledString(buf, cap, kOffStr, kTimerStr, true);
  }
  addIntToString(buf, cap, Gree_->DisplayTemp, kDisplayTempStr, true);
}
