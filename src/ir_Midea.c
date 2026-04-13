// Copyright 2017 bwze, crankyoldgit
// Copyright 2018-2021 crankyoldgit
#include <stdint.h>
#include <string.h>
#include "ir_Midea.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kMideaBitMark      560
#define kMideaOneSpace    1680
#define kMideaZeroSpace    560
#define kMideaHdrMark     4480
#define kMideaHdrSpace    4480
#define kMideaMinGap      5040
#define kMidea24MinGap   13000
#define kMideaTolerance     30

#define kMideaNecHdrMark    9000
#define kMideaNecHdrSpace   4500
#define kMideaNecBitMark     560
#define kMideaNecOneSpace   1690
#define kMideaNecZeroSpace   560

uint8_t calcMideaChecksum(const uint64_t state) {
  uint8_t sum = 0;
  uint64_t temp_state = state;
  for (uint8_t i = 0; i < 5; i++) {
    temp_state >>= 8;
    sum += reverseBits((temp_state & 0xFF), 8);
  }
  sum = 256 - sum;
  return reverseBits(sum, 8);
}

void sendMidea(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (nbits % 8 != 0) {
      return;
  }
  reset_ir_data_burst(sctx);

  for (size_t inner = 0; inner < 2; inner++) {
    add_ir_single_mark(sctx, kMideaHdrMark, kMideaHdrSpace);
    for (uint16_t i = 8; i <= nbits; i += 8) {
      uint8_t segment = (data >> (nbits - i)) & 0xFF;
      sendData(sctx, kMideaBitMark, kMideaOneSpace,
               kMideaBitMark, kMideaZeroSpace, segment, 8, true);
    }
    uint32_t gap = (inner == 1) ? kDefaultMessageGap : kMideaMinGap;
    add_ir_single_mark(sctx, kMideaBitMark, gap);
    data = ~data;
  }

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeMidea(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict) {
  uint8_t min_nr_of_messages = 1;
  if (strict) {
    if (nbits != kMideaBits) {
        return false;
    }
    min_nr_of_messages = 2;
  }

  if (results->rawlen <
      min_nr_of_messages * (2 * nbits + kHeader + kFooter) - 1 + offset) {
    return false;
  }

  uint64_t data = 0;
  uint64_t inverted = 0;
  if (nbits > sizeof(data) * 8) {
      return false;
  }

  for (uint8_t i = 0; i < min_nr_of_messages; i++) {
    uint16_t used = matchGeneric64(results->rawbuf + offset,
                                   i % 2 ? &inverted : &data,
                                   results->rawlen - offset, nbits,
                                   kMideaHdrMark, kMideaHdrSpace,
                                   kMideaBitMark, kMideaOneSpace,
                                   kMideaBitMark, kMideaZeroSpace,
                                   kMideaBitMark, kMideaMinGap, i % 2,
                                   kMideaTolerance, kMarkExcess, true);
    if (!used) {
        return false;
    }
    offset += used;
  }

  if (strict) {
    uint64_t mask = (1ULL << kMideaBits) - 1;
    if ((data & mask) != ((inverted ^ mask) & mask)) {
        return false;
    }
    if ((data & 0xFF) != calcMideaChecksum(data)) {
        return false;
    }
  }

  results->decode_type = MIDEA;
  results->bits = nbits;
  results->value = data;
  results->address = 0;
  results->command = 0;
  return true;
}

void sendMidea24(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat) {
  uint64_t newdata = 0;
  for (int16_t i = nbits - 8; i >= 0; i -= 8) {
    newdata <<= 16;
    uint8_t next = GETBITS64(data, i, 8);
    newdata |= ((next << 8) | (next ^ 0xFF));
  }
  sendNEC(sctx, newdata, nbits * 2, repeat);
}

bool decodeMidea24(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict) {
  if (strict && nbits != kMidea24Bits) {
      return false;
  }
  if (nbits > 32) {
      return false;
  }

  uint64_t longdata = 0;
  if (!matchGeneric64(results->rawbuf + offset, &longdata,
                      results->rawlen - offset, nbits * 2,
                      kMideaNecHdrMark, kMideaNecHdrSpace,
                      kMideaNecBitMark, kMideaNecOneSpace,
                      kMideaNecBitMark, kMideaNecZeroSpace,
                      kMideaNecBitMark, kMidea24MinGap, true,
                      kUseDefTol, kMarkExcess, false)) {
      return false;
  }

  uint32_t out = 0;
  for (uint8_t i = nbits * 2; i >= 16;) {
    out <<= 8;
    i -= 8;
    uint8_t current = GETBITS64(longdata, i, 8);
    i -= 8;
    uint8_t next = GETBITS64(longdata, i, 8);
    if (current != (next ^ 0xFF)) {
        return false;
    }
    out |= current;
  }

  results->decode_type = MIDEA24;
  results->bits = nbits;
  results->value = out;
  results->address = 0;
  results->command = 0;
  return true;
}

uint8_t mideaAcCalcChecksum(const uint64_t state) {
  uint8_t sum = 0;
  uint64_t temp_state = state;
  for (uint8_t i = 0; i < 5; i++) {
    temp_state >>= 8;
    sum += reverseBits((temp_state & 0xFF), 8);
  }
  sum = 256 - sum;
  return reverseBits(sum, 8);
}

bool mideaAcValidChecksum(const uint64_t state) {
  return GETBITS64(state, 0, 8) == mideaAcCalcChecksum(state);
}

void mideaAcChecksum(MideaProtocol *Midea_) {
  Midea_->Sum = mideaAcCalcChecksum(Midea_->raw);
}

void mideaAcStateReset(MideaProtocol *Midea_) {

  Midea_->raw = 0xA1826FFFFF62ULL;
  Midea_->_CleanToggle = false;
  Midea_->_EconoToggle = false;
  Midea_->_8CHeatToggle = false;
  Midea_->_LightToggle = false;
  Midea_->_Quiet = false;
  Midea_->_Quiet_prev = false;
  Midea_->_SwingVToggle = false;
  Midea_->_TurboToggle = false;
}

void mideaAcBegin(void) {  }

uint64_t mideaAcGetRaw(MideaProtocol *Midea_) {
  mideaAcChecksum(Midea_);
  return Midea_->raw;
}

void mideaAcSetRaw(MideaProtocol *Midea_, const uint64_t newState) { Midea_->raw = newState; }

void mideaAcSend(ir_send_ctx_t *sctx, MideaProtocol *Midea_, const uint16_t repeat) {
  sendMidea(sctx, mideaAcGetRaw(Midea_), kMideaBits, repeat);
  if (Midea_->_SwingVToggle && !mideaAcIsSwingVToggle(Midea_)) {
    sendMidea(sctx, kMideaACToggleSwingV, kMideaBits, repeat);
  }
  Midea_->_SwingVToggle = false;
  if (Midea_->_EconoToggle && !mideaAcIsEconoToggle(Midea_)) {
    sendMidea(sctx, kMideaACToggleEcono, kMideaBits, repeat);
  }
  Midea_->_EconoToggle = false;
  if (Midea_->_TurboToggle && !mideaAcIsTurboToggle(Midea_)) {
    sendMidea(sctx, kMideaACToggleTurbo, kMideaBits, repeat);
  }
  Midea_->_TurboToggle = false;
  if (Midea_->_LightToggle && !mideaAcIsLightToggle(Midea_)) {
    sendMidea(sctx, kMideaACToggleLight, kMideaBits, repeat);
  }
  Midea_->_LightToggle = false;
  if (mideaAcGetMode(Midea_) <= kMideaACAuto) {
    if (Midea_->_CleanToggle && !mideaAcIsCleanToggle(Midea_)) {
      sendMidea(sctx, kMideaACToggleSelfClean, kMideaBits, repeat);
    }
    Midea_->_CleanToggle = false;
  } else if (mideaAcGetMode(Midea_) == kMideaACHeat) {
    if (Midea_->_8CHeatToggle && !mideaAcIs8CHeatToggle(Midea_)) {
      sendMidea(sctx, kMideaACToggle8CHeat, kMideaBits, repeat);
    }
    Midea_->_8CHeatToggle = false;
  }
  if (Midea_->_Quiet != Midea_->_Quiet_prev) {
    sendMidea(sctx, Midea_->_Quiet ? kMideaACQuietOn : kMideaACQuietOff,
              kMideaBits, repeat);
  }
  Midea_->_Quiet_prev = Midea_->_Quiet;
}

void mideaAcOn(MideaProtocol *Midea_)  { mideaAcSetPower(Midea_, true); }
void mideaAcOff(MideaProtocol *Midea_) { mideaAcSetPower(Midea_, false); }

void mideaAcSetPower(MideaProtocol *Midea_, const bool on) { Midea_->Power = on; }
bool mideaAcGetPower(MideaProtocol *Midea_) { return Midea_->Power; }

bool mideaAcGetUseCelsius(MideaProtocol *Midea_) { return !Midea_->useFahrenheit; }

void mideaAcSetUseCelsius(MideaProtocol *Midea_, const bool on) {
  if (on == Midea_->useFahrenheit) {
    uint8_t native_temp = mideaAcGetTemp(Midea_, !on);
    Midea_->useFahrenheit = !on;
    mideaAcSetTemp(Midea_, native_temp, !on);
  }
}

void mideaAcSetTemp(MideaProtocol *Midea_, const uint8_t temp, const bool useCelsius) {
  uint8_t max_temp = kMideaACMaxTempF;
  uint8_t min_temp = kMideaACMinTempF;
  if (useCelsius) {
    max_temp = kMideaACMaxTempC;
    min_temp = kMideaACMinTempC;
  }
  uint8_t new_temp = MIN(max_temp, MAX(min_temp, temp));
  if (!Midea_->useFahrenheit && !useCelsius) {
    new_temp = (uint8_t)fahrenheitToCelsius(new_temp) - kMideaACMinTempC;
  }
  else if (Midea_->useFahrenheit && useCelsius) {
    new_temp = (uint8_t)celsiusToFahrenheit(new_temp) - kMideaACMinTempF;
  }
  else {
    new_temp -= min_temp;
  }
  Midea_->Temp = new_temp;
}

uint8_t mideaAcGetTemp(MideaProtocol *Midea_, const bool celsius) {
  uint8_t temp = Midea_->Temp;
  if (!Midea_->useFahrenheit) {
      temp += kMideaACMinTempC;
  }
  else {
      temp += kMideaACMinTempF;
  }
  if (celsius && Midea_->useFahrenheit) {
    temp = (uint8_t)(fahrenheitToCelsius(temp) + 0.5f);
  }
  if (!celsius && !Midea_->useFahrenheit) {
    temp = (uint8_t)celsiusToFahrenheit(temp);
  }
  return temp;
}

void mideaAcSetSensorTemp(MideaProtocol *Midea_, const uint8_t temp, const bool useCelsius) {
  uint8_t max_temp = kMideaACMaxSensorTempF;
  uint8_t min_temp = kMideaACMinSensorTempF;
  if (useCelsius) {
    max_temp = kMideaACMaxSensorTempC;
    min_temp = kMideaACMinSensorTempC;
  }
  uint8_t new_temp = MIN(max_temp, MAX(min_temp, temp));
  if (!Midea_->useFahrenheit && !useCelsius) {
    new_temp = (uint8_t)fahrenheitToCelsius(new_temp) - kMideaACMinSensorTempC;
  }
  else if (Midea_->useFahrenheit && useCelsius) {
    new_temp = (uint8_t)celsiusToFahrenheit(new_temp) - kMideaACMinSensorTempF;
  }
  else {
    new_temp -= min_temp;
  }
  Midea_->SensorTemp = new_temp + 1;
  mideaAcSetEnableSensorTemp(Midea_, true);
}

uint8_t mideaAcGetSensorTemp(MideaProtocol *Midea_, const bool celsius) {
  uint8_t temp = Midea_->SensorTemp - 1;
  if (!Midea_->useFahrenheit) {
      temp += kMideaACMinSensorTempC;
  }
  else {
      temp += kMideaACMinSensorTempF;
  }
  if (celsius && Midea_->useFahrenheit) {
    temp = (uint8_t)(fahrenheitToCelsius(temp) + 0.5f);
  }
  if (!celsius && !Midea_->useFahrenheit) {
    temp = (uint8_t)celsiusToFahrenheit(temp);
  }
  return temp;
}

void mideaAcSetType(MideaProtocol *Midea_, const uint8_t setting) {
  switch (setting) {
    case kMideaACTypeFollow:
      Midea_->BeepDisable = false;
      __attribute__((fallthrough));
    case kMideaACTypeSpecial:
      Midea_->Type = setting;
      break;
    default:
      Midea_->Type = kMideaACTypeCommand;
      Midea_->BeepDisable = true;
  }
}

void mideaAcSetEnableSensorTemp(MideaProtocol *Midea_, const bool on) {
  Midea_->disableSensor = !on;
  if (on) {
    mideaAcSetType(Midea_, kMideaACTypeFollow);
  } else {
    mideaAcSetType(Midea_, kMideaACTypeCommand);
    Midea_->SensorTemp = kMideaACSensorTempOnTimerOff;
  }
}

bool mideaAcGetEnableSensorTemp(MideaProtocol *Midea_) { return !Midea_->disableSensor; }

void mideaAcSetFan(MideaProtocol *Midea_, const uint8_t fan) {
  Midea_->Fan = (fan > kMideaACFanHigh) ? kMideaACFanAuto : fan;
}

uint8_t mideaAcGetFan(MideaProtocol *Midea_) { return Midea_->Fan; }
uint8_t mideaAcGetMode(MideaProtocol *Midea_) { return Midea_->Mode; }

void mideaAcSetMode(MideaProtocol *Midea_, const uint8_t mode) {
  switch (mode) {
    case kMideaACAuto:
    case kMideaACCool:
    case kMideaACHeat:
    case kMideaACDry:
    case kMideaACFan:
      Midea_->Mode = mode;
      break;
    default:
      Midea_->Mode = kMideaACAuto;
  }
}

void mideaAcSetSleep(MideaProtocol *Midea_, const bool on) { Midea_->Sleep = on; }
bool mideaAcGetSleep(MideaProtocol *Midea_) { return Midea_->Sleep; }

void mideaAcSetSwingVToggle(MideaProtocol *Midea_, const bool on) { Midea_->_SwingVToggle = on; }
bool mideaAcIsSwingVToggle(MideaProtocol *Midea_) { return Midea_->raw == kMideaACToggleSwingV; }
bool mideaAcGetSwingVToggle(MideaProtocol *Midea_) {
  Midea_->_SwingVToggle |= mideaAcIsSwingVToggle(Midea_);
  return Midea_->_SwingVToggle;
}

void mideaAcSetEconoToggle(MideaProtocol *Midea_, const bool on) { Midea_->_EconoToggle = on; }
bool mideaAcIsEconoToggle(MideaProtocol *Midea_) { return Midea_->raw == kMideaACToggleEcono; }
bool mideaAcGetEconoToggle(MideaProtocol *Midea_) {
  Midea_->_EconoToggle |= mideaAcIsEconoToggle(Midea_);
  return Midea_->_EconoToggle;
}

void mideaAcSetTurboToggle(MideaProtocol *Midea_, const bool on) { Midea_->_TurboToggle = on; }
bool mideaAcIsTurboToggle(MideaProtocol *Midea_) { return Midea_->raw == kMideaACToggleTurbo; }
bool mideaAcGetTurboToggle(MideaProtocol *Midea_) {
  Midea_->_TurboToggle |= mideaAcIsTurboToggle(Midea_);
  return Midea_->_TurboToggle;
}

void mideaAcSetLightToggle(MideaProtocol *Midea_, const bool on) { Midea_->_LightToggle = on; }
bool mideaAcIsLightToggle(MideaProtocol *Midea_) { return Midea_->raw == kMideaACToggleLight; }
bool mideaAcGetLightToggle(MideaProtocol *Midea_) {
  Midea_->_LightToggle |= mideaAcIsLightToggle(Midea_);
  return Midea_->_LightToggle;
}

bool mideaAcIsCleanToggle(MideaProtocol *Midea_) {
  return Midea_->raw == kMideaACToggleSelfClean;
}
void mideaAcSetCleanToggle(MideaProtocol *Midea_, const bool on) {
  Midea_->_CleanToggle = on && mideaAcGetMode(Midea_) <= kMideaACAuto;
}
bool mideaAcGetCleanToggle(MideaProtocol *Midea_) {
  Midea_->_CleanToggle |= mideaAcIsCleanToggle(Midea_);
  return Midea_->_CleanToggle;
}

bool mideaAcIs8CHeatToggle(MideaProtocol *Midea_) {
  return Midea_->raw == kMideaACToggle8CHeat;
}
void mideaAcSet8CHeatToggle(MideaProtocol *Midea_, const bool on) {
  Midea_->_8CHeatToggle = on && mideaAcGetMode(Midea_) == kMideaACHeat;
}
bool mideaAcGet8CHeatToggle(MideaProtocol *Midea_) {
  Midea_->_8CHeatToggle |= mideaAcIs8CHeatToggle(Midea_);
  return Midea_->_8CHeatToggle;
}

bool mideaAcIsQuiet(MideaProtocol *Midea_) {
  return (Midea_->raw == kMideaACQuietOff || Midea_->raw == kMideaACQuietOn);
}
void mideaAcSetQuiet(MideaProtocol *Midea_, const bool on) { Midea_->_Quiet = on; }
void mideaAcSetQuietPrev(MideaProtocol *Midea_, const bool on, const bool prev) {
  mideaAcSetQuiet(Midea_, on);
  Midea_->_Quiet_prev = prev;
}
bool mideaAcGetQuiet(MideaProtocol *Midea_) {
  if (mideaAcIsQuiet(Midea_)) {
      return Midea_->raw == kMideaACQuietOn;
  }
  return Midea_->_Quiet;
}

uint8_t mideaAcGetType(MideaProtocol *Midea_) { return Midea_->Type; }

bool mideaAcIsOnTimerEnabled(MideaProtocol *Midea_) {
  return mideaAcGetType(Midea_) == kMideaACTypeCommand &&
         Midea_->SensorTemp != kMideaACSensorTempOnTimerOff;
}

uint16_t mideaAcGetOnTimer(MideaProtocol *Midea_) {
  return (Midea_->SensorTemp >> 1) * 30 + 30;
}

void mideaAcSetOnTimer(MideaProtocol *Midea_, const uint16_t mins) {
  mideaAcSetEnableSensorTemp(Midea_, false);
  uint8_t halfhours = MIN((uint16_t)(24 * 60), mins) / 30;
  if (halfhours) {
    Midea_->SensorTemp = ((halfhours - 1) << 1) | 1;
  }
  else {
    Midea_->SensorTemp = kMideaACSensorTempOnTimerOff;
  }
}

bool mideaAcIsOffTimerEnabled(MideaProtocol *Midea_) {
  return Midea_->OffTimer != kMideaACTimerOff;
}

uint16_t mideaAcGetOffTimer(MideaProtocol *Midea_) { return Midea_->OffTimer * 30 + 30; }

void mideaAcSetOffTimer(MideaProtocol *Midea_, const uint16_t mins) {
  uint8_t halfhours = MIN((uint16_t)(24 * 60), mins) / 30;
  if (halfhours) {
    Midea_->OffTimer = halfhours - 1;
  }
  else {
    Midea_->OffTimer = kMideaACTimerOff;
  }
}

uint8_t mideaAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kMideaACCool;
    case kHeatOpMode: return kMideaACHeat;
    case kDryOpMode:  return kMideaACDry;
    case kFanOpMode:  return kMideaACFan;
    default:          return kMideaACAuto;
  }
}

uint8_t mideaAcConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kMideaACFanLow;
    case kMediumFanSpeed: return kMideaACFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kMideaACFanHigh;
    default:              return kMideaACFanAuto;
  }
}

opmode_t mideaAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kMideaACCool: return kCoolOpMode;
    case kMideaACHeat: return kHeatOpMode;
    case kMideaACDry:  return kDryOpMode;
    case kMideaACFan:  return kFanOpMode;
    default:           return kAutoOpMode;
  }
}

fanspeed_t mideaAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kMideaACFanHigh: return kMaxFanSpeed;
    case kMideaACFanMed:  return kMediumFanSpeed;
    case kMideaACFanLow:  return kMinFanSpeed;
    default:              return kAutoFanSpeed;
  }
}

state_t mideaAcToCommon(MideaProtocol *Midea_, const state_t *prev) {
  state_t result;
  if (prev != NULL) {
    result = *prev;
  } else {
    result = state_t_init;
    result.protocol = MIDEA;
    result.model = -1;
    result.swingh = kOffSwingH;
    result.swingv = kOffSwingV;
    result.quiet = false;
    result.turbo = false;
    result.econo = false;
    result.filter = false;
    result.light = false;
    result.beep = false;
    result.sleep = -1;
    result.clock = -1;
  }
  if (mideaAcIsSwingVToggle(Midea_)) {
    result.swingv = (result.swingv != kOffSwingV) ? kAutoSwingV : kOffSwingV;
    return result;
  }
  result.power = Midea_->Power;
  result.mode = mideaAcToCommonMode(Midea_->Mode);
  result.celsius = !Midea_->useFahrenheit;
  result.degrees = mideaAcGetTemp(Midea_, result.celsius);
  result.fanspeed = mideaAcToCommonFanSpeed(Midea_->Fan);
  result.sleep = Midea_->Sleep ? 0 : -1;
  result.econo = mideaAcGetEconoToggle(Midea_);
  result.clean ^= mideaAcGetCleanToggle(Midea_);
  return result;
}

void mideaAcToString(MideaProtocol *Midea_, char *buf, size_t cap) {
  const uint8_t message_type = mideaAcGetType(Midea_);
  addIntToString(buf, cap, message_type, kTypeStr, false);
  addLabeledString(buf, cap, "", kSpaceLBraceStr, false);
  switch (message_type) {
    case kMideaACTypeCommand:
      addLabeledString(buf, cap, kCommandStr, "", false); break;
    case kMideaACTypeSpecial:
      addLabeledString(buf, cap, kSpecialStr, "", false); break;
    case kMideaACTypeFollow:
      addLabeledString(buf, cap, kFollowStr, "", false); break;
    default:
      addLabeledString(buf, cap, kUnknownStr, "", false);
  }
  addLabeledString(buf, cap, ")", "", false);
  if (message_type != kMideaACTypeSpecial) {
    addBoolToString(buf, cap, Midea_->Power, kPowerStr, true);
    addModeToString(buf, cap, Midea_->Mode, kMideaACAuto, kMideaACCool,
                    kMideaACHeat, kMideaACDry, kMideaACFan);
    addBoolToString(buf, cap, !Midea_->useFahrenheit, kCelsiusStr, true);
    addTempToString(buf, cap, mideaAcGetTemp(Midea_, true), true, true);
    addIntToString(buf, cap, mideaAcGetTemp(Midea_, false), "F", false);
    if (mideaAcGetEnableSensorTemp(Midea_)) {
      addLabeledString(buf, cap, "", kSensorStr, true);
      addTempToString(buf, cap, mideaAcGetSensorTemp(Midea_, true), true, false);
      addIntToString(buf, cap, mideaAcGetSensorTemp(Midea_, false), "F", false);
    } else {
      if (mideaAcIsOnTimerEnabled(Midea_)) {
        minsToString(buf, cap, mideaAcGetOnTimer(Midea_));
      }
      else {
        addLabeledString(buf, cap, kOffStr, kOnTimerStr, true);
      }
    }
    if (mideaAcIsOffTimerEnabled(Midea_)) {
      minsToString(buf, cap, mideaAcGetOffTimer(Midea_));
    }
    else {
      addLabeledString(buf, cap, kOffStr, kOffTimerStr, true);
    }
    addFanToString(buf, cap, Midea_->Fan, kMideaACFanHigh, kMideaACFanLow,
                   kMideaACFanAuto, kMideaACFanAuto, kMideaACFanMed,
                   kMideaACFanHigh);
    addBoolToString(buf, cap, Midea_->Sleep, kSleepStr, true);
  }
  addToggleToString(buf, cap, mideaAcGetSwingVToggle(Midea_), kSwingVStr, true);
  addToggleToString(buf, cap, mideaAcGetEconoToggle(Midea_), kEconoStr, true);
  addToggleToString(buf, cap, mideaAcGetTurboToggle(Midea_), kTurboStr, true);
  addBoolToString(buf, cap, mideaAcGetQuiet(Midea_), kQuietStr, true);
  addToggleToString(buf, cap, mideaAcGetLightToggle(Midea_), kLightStr, true);
  addToggleToString(buf, cap, mideaAcGetCleanToggle(Midea_), kCleanStr, true);
  addToggleToString(buf, cap, mideaAcGet8CHeatToggle(Midea_), k8CHeatStr, true);
}
