// Copyright 2017 Jonny Graham, David Conran
// Copyright 2021 siriuslzx
#include "ir_Fujitsu.h"
#include <stdint.h>
#include <string.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

#define kFujitsuAcHdrMark         3324
#define kFujitsuAcHdrSpace        1574
#define kFujitsuAcBitMark          448
#define kFujitsuAcOneSpace        1182
#define kFujitsuAcZeroSpace        390
#define kFujitsuAcMinGap          8100
#define kFujitsuAcExtraTolerance     5
#define kFujitsuAcFreq              38

void sendFujitsuAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat) {
  reset_ir_data_burst(sctx);
  sendGeneric8(sctx, kFujitsuAcHdrMark, kFujitsuAcHdrSpace,
               kFujitsuAcBitMark, kFujitsuAcOneSpace,
               kFujitsuAcBitMark, kFujitsuAcZeroSpace,
               kFujitsuAcBitMark, kFujitsuAcMinGap,
               data, nbytes, kFujitsuAcFreq, false, 0, 50);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeFujitsuAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict) {
  uint16_t dataBitsSoFar = 0;

  if (results->rawlen < (2 * kFujitsuAcMinBits) + kHeader + kFooter - 1 +
      offset) {
    return false;
  }

  if (strict) {
    switch (nbits) {
      case kFujitsuAcBits:
      case kFujitsuAcBits - 8:
      case kFujitsuAcMinBits:
      case kFujitsuAcMinBits + 8: break;
      default: return false;
    }
  }

  uint16_t used = matchGeneric8(results->rawbuf + offset, results->state,
                                results->rawlen - offset,
                                kFujitsuAcMinBits - 8,
                                kFujitsuAcHdrMark, kFujitsuAcHdrSpace,
                                kFujitsuAcBitMark, kFujitsuAcOneSpace,
                                kFujitsuAcBitMark, kFujitsuAcZeroSpace,
                                0, 0, false,
                                kTolerance + kFujitsuAcExtraTolerance, 0,
                                false);
  if (!used) {
      return false;
  }
  offset += used;

  if (results->state[0] != 0x14 || results->state[1] != 0x63) {
      return false;
  }
  dataBitsSoFar += kFujitsuAcMinBits - 8;

  match_result_t data_result;
  for (uint16_t i = 5;
       offset <= results->rawlen - 16 && i < kFujitsuAcStateLength;
       i++, dataBitsSoFar += 8, offset += data_result.used) {
    data_result = matchData(&(results->rawbuf[offset]), 8,
                            kFujitsuAcBitMark, kFujitsuAcOneSpace,
                            kFujitsuAcBitMark, kFujitsuAcZeroSpace,
                            kTolerance + kFujitsuAcExtraTolerance, 0, false,
                            true);
    if (!data_result.success) {
        break;
    }
    results->state[i] = (uint8_t)data_result.data;
  }

  if (offset > results->rawlen ||
      !matchMark(results->rawbuf[offset++], kFujitsuAcBitMark,
                 kUseDefTol, kMarkExcess)) {
    return false;
  }
  if (offset < results->rawlen &&
      !matchAtLeast(results->rawbuf[offset], kFujitsuAcMinGap,
                    kUseDefTol, kMarkExcess, kDefaultTimeoutUs)) {
    return false;
  }

  if (strict && dataBitsSoFar != nbits) {
      return false;
  }

  results->decode_type = FUJITSU_AC;
  results->bits = dataBitsSoFar;

  switch (dataBitsSoFar) {
    case kFujitsuAcMinBits:
      if (results->state[5] == 0xFC) {
          return false;
      }
      return true;
    case kFujitsuAcMinBits + 8:
      if (results->state[5] == 0xFE) {
          return false;
      }
      if (results->state[5] != (uint8_t)~results->state[6]) {
          return false;
      }
      return true;
    case kFujitsuAcBits - 8:
      if (results->state[5] != 0xFC) {
          return false;
      }
      break;
    case kFujitsuAcBits:
      if (results->state[5] != 0xFE) {
          return false;
      }
      break;
    default:
      return false;
  }
  if (!fujitsuAcValidChecksum(results->state, dataBitsSoFar / 8)) {
      return false;
  }
  return true;
}

void IRFujitsuAC(ir_send_ctx_t *sctx, FujitsuProtocol *Fujitsu_, const uint16_t pin,
                 const fujitsu_ac_remote_model_t model,
                 const bool inverted, const bool use_modulation) {
  IRsend(sctx, pin, inverted, use_modulation);
  fujitsuAcSetModel(Fujitsu_, model);
  fujitsuAcStateReset(Fujitsu_);
}

void fujitsuAcSetModel(FujitsuProtocol *Fujitsu_,
                       const fujitsu_ac_remote_model_t model) {
  Fujitsu_->fujitsu_model = model;
  switch (model) {
    case ARDB1:
    case ARJW2:
      Fujitsu_->fujitsu_state_length = kFujitsuAcStateLength - 1;
      Fujitsu_->fujitsu_state_length_short = kFujitsuAcStateLengthShort - 1;
      break;
    case ARRY4:
    case ARRAH2E:
    case ARREB1E:
    default:
      Fujitsu_->fujitsu_state_length = kFujitsuAcStateLength;
      Fujitsu_->fujitsu_state_length_short = kFujitsuAcStateLengthShort;
  }
}

fujitsu_ac_remote_model_t fujitsuAcGetModel(FujitsuProtocol *Fujitsu_) {
  return Fujitsu_->fujitsu_model;
}

void fujitsuAcStateReset(FujitsuProtocol *Fujitsu_) {
  for (size_t i = 0; i < kFujitsuAcStateLength; i++) {
      Fujitsu_->longcode[i] = 0;
  }
  fujitsuAcSetTemp(Fujitsu_, 24, true);
  Fujitsu_->Fan = kFujitsuAcFanHigh;
  Fujitsu_->Mode = kFujitsuAcModeCool;
  Fujitsu_->Swing = kFujitsuAcSwingBoth;
  Fujitsu_->fujitsu_cmd = kFujitsuAcCmdTurnOn;
  Fujitsu_->Filter = false;
  Fujitsu_->Clean = false;
  Fujitsu_->TimerType = kFujitsuAcStopTimers;
  Fujitsu_->OnTimer = 0;
  Fujitsu_->OffTimer = 0;
  Fujitsu_->longcode[0] = 0x14;
  Fujitsu_->longcode[1] = 0x63;
  Fujitsu_->longcode[3] = 0x10;
  Fujitsu_->longcode[4] = 0x10;
  Fujitsu_->fujitsu_rawstatemodified = true;
}

void fujitsuAcBegin(void) { return; }

bool fujitsuAcUpdateUseLongOrShort(FujitsuProtocol *Fujitsu_) {
  bool fullCmd = false;
  switch (Fujitsu_->fujitsu_cmd) {
    case kFujitsuAcCmdTurnOff:
    case kFujitsuAcCmdEcono:
    case kFujitsuAcCmdPowerful:
    case kFujitsuAcCmdStepVert:
    case kFujitsuAcCmdToggleSwingVert:
    case kFujitsuAcCmdStepHoriz:
    case kFujitsuAcCmdToggleSwingHoriz:
      Fujitsu_->Cmd = Fujitsu_->fujitsu_cmd;
      Fujitsu_->fujitsu_rawstatemodified = true;
      break;
    default:
      switch (Fujitsu_->fujitsu_model) {
        case ARDB1:
        case ARJW2:
          Fujitsu_->Cmd = 0xFC;
          Fujitsu_->fujitsu_rawstatemodified = true;
          break;
        case ARRY4:
        case ARRAH2E:
        case ARREB1E:
        case ARREW4E:
        default:
          Fujitsu_->Cmd = 0xFE;
          Fujitsu_->fujitsu_rawstatemodified = true;
          break;
      }
      fullCmd = true;
      break;
  }
  return fullCmd;
}

void fujitsuAcCheckSum(FujitsuProtocol *Fujitsu_) {
  Fujitsu_->fujitsu_rawstatemodified = true;
  if (fujitsuAcUpdateUseLongOrShort(Fujitsu_)) {
    Fujitsu_->RestLength = Fujitsu_->fujitsu_state_length - 7;
    Fujitsu_->Protocol = (Fujitsu_->fujitsu_model == ARREW4E) ? 0x31 : 0x30;
    Fujitsu_->Power = (Fujitsu_->fujitsu_cmd == kFujitsuAcCmdTurnOn) || fujitsuAcGet10CHeat(Fujitsu_);

    if (Fujitsu_->fujitsu_model != ARREB1E && Fujitsu_->fujitsu_model != ARREW4E) {
      Fujitsu_->OutsideQuiet = 0;
      if (Fujitsu_->fujitsu_model != ARRAH2E) {
        Fujitsu_->TimerType = kFujitsuAcStopTimers;
      }
    }
    if (Fujitsu_->fujitsu_model != ARRY4) {
      switch (Fujitsu_->fujitsu_model) {
        case ARRAH2E:
        case ARREW4E:
          break;
        default:
          Fujitsu_->Clean = false;
      }
      Fujitsu_->Filter = false;
    }
    Fujitsu_->OffTimer = fujitsuAcGetOffSleepTimer(Fujitsu_);
    Fujitsu_->OnTimer = fujitsuAcGetOnTimer(Fujitsu_);
    Fujitsu_->OffTimerEnable = Fujitsu_->OffTimer > 0;
    Fujitsu_->OnTimerEnable = Fujitsu_->OnTimer > 0;

    uint8_t checksum = 0;
    uint8_t checksum_complement = 0;
    switch (Fujitsu_->fujitsu_model) {
      case ARDB1:
      case ARJW2:
        Fujitsu_->Swing = kFujitsuAcSwingOff;
        checksum = sumBytes8(Fujitsu_->longcode, Fujitsu_->fujitsu_state_length - 1, 0);
        checksum_complement = 0x9B;
        break;
      case ARREB1E:
      case ARRAH2E:
      case ARRY4:
        Fujitsu_->unknown = 1;
        __attribute__((fallthrough));
      default:
        checksum = sumBytes8(Fujitsu_->longcode + Fujitsu_->fujitsu_state_length_short,
                             Fujitsu_->fujitsu_state_length - Fujitsu_->fujitsu_state_length_short
                             - 1, 0);
    }
    Fujitsu_->longcode[Fujitsu_->fujitsu_state_length - 1] = checksum_complement - checksum;
  } else {
    for (size_t i = 0; i < Fujitsu_->fujitsu_state_length_short; i++) {
      Fujitsu_->shortcode[i] = Fujitsu_->longcode[i];
    }
    switch (Fujitsu_->fujitsu_model) {
      case ARRY4:
      case ARRAH2E:
      case ARREB1E:
      case ARREW4E:
        Fujitsu_->shortcode[Fujitsu_->fujitsu_state_length_short - 1] =
            ~Fujitsu_->shortcode[Fujitsu_->fujitsu_state_length_short - 2];
        break;
      default:
        break;
    }
  }
}

uint8_t fujitsuAcGetStateLength(FujitsuProtocol *Fujitsu_) {
  return fujitsuAcUpdateUseLongOrShort(Fujitsu_) ? Fujitsu_->fujitsu_state_length
                                         : Fujitsu_->fujitsu_state_length_short;
}

bool fujitsuAcIsLongCode(FujitsuProtocol *Fujitsu_) {
  return Fujitsu_->Cmd == 0xFE || Fujitsu_->Cmd == 0xFC;
}

void fujitsuAcGetRaw(FujitsuProtocol *Fujitsu_, uint8_t *output) {
  fujitsuAcCheckSum(Fujitsu_);
  const uint8_t *src = fujitsuAcIsLongCode(Fujitsu_) ? Fujitsu_->longcode : Fujitsu_->shortcode;
  memcpy(output, src, fujitsuAcGetStateLength(Fujitsu_));
}

void fujitsuAcSend(ir_send_ctx_t *sctx, FujitsuProtocol *Fujitsu_, const uint16_t repeat) {
  uint8_t tmp[kFujitsuAcStateLength];
  fujitsuAcGetRaw(Fujitsu_, tmp);
  sendFujitsuAC(sctx, tmp, fujitsuAcGetStateLength(Fujitsu_), repeat);
}

void fujitsuAcBuildFromState(FujitsuProtocol *Fujitsu_, const uint16_t length) {
  switch (length) {
    case kFujitsuAcStateLength - 1:
    case kFujitsuAcStateLengthShort - 1:
      fujitsuAcSetModel(Fujitsu_, ARDB1);
      if (Fujitsu_->Swing > kFujitsuAcSwingVert) {
        fujitsuAcSetModel(Fujitsu_, ARJW2);
      }
      break;
    default:
      switch (Fujitsu_->Cmd) {
        case kFujitsuAcCmdEcono:
        case kFujitsuAcCmdPowerful:
          fujitsuAcSetModel(Fujitsu_, ARREB1E);
          break;
        default:
          fujitsuAcSetModel(Fujitsu_, ARRAH2E);
      }
  }
  switch (Fujitsu_->RestLength) {
    case 8:
      if (Fujitsu_->fujitsu_model != ARJW2) {
          fujitsuAcSetModel(Fujitsu_, ARDB1);
      }
      break;
    case 9:
      if (Fujitsu_->fujitsu_model != ARREB1E) {
          fujitsuAcSetModel(Fujitsu_, ARRAH2E);
      }
      break;
  }
  if (Fujitsu_->Power) {
    fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdTurnOn);
  }
  else {
    fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
  }
  if (Fujitsu_->fujitsu_model == ARRAH2E && (Fujitsu_->Filter || Fujitsu_->Clean) &&
      !fujitsuAcGet10CHeat(Fujitsu_)) {
    fujitsuAcSetModel(Fujitsu_, ARRY4);
  }
  if (Fujitsu_->fujitsu_state_length == kFujitsuAcStateLength && Fujitsu_->OutsideQuiet) {
    fujitsuAcSetModel(Fujitsu_, ARREB1E);
  }
  switch (Fujitsu_->Cmd) {
    case kFujitsuAcCmdTurnOff:
    case kFujitsuAcCmdStepHoriz:
    case kFujitsuAcCmdToggleSwingHoriz:
    case kFujitsuAcCmdStepVert:
    case kFujitsuAcCmdToggleSwingVert:
    case kFujitsuAcCmdEcono:
    case kFujitsuAcCmdPowerful:
      fujitsuAcSetCmd(Fujitsu_, Fujitsu_->Cmd);
      break;
  }
  if (Fujitsu_->Protocol == 0x31) {
      fujitsuAcSetModel(Fujitsu_, ARREW4E);
  }
}

bool fujitsuAcSetRaw(FujitsuProtocol *Fujitsu_, const uint8_t newState[], const uint16_t length) {
  if (length > kFujitsuAcStateLength) {
      return false;
  }
  for (uint16_t i = 0; i < kFujitsuAcStateLength; i++) {
    if (i < length) {
      Fujitsu_->longcode[i] = newState[i];
    }
    else {
      Fujitsu_->longcode[i] = 0;
    }
  }
  fujitsuAcBuildFromState(Fujitsu_, length);
  Fujitsu_->fujitsu_rawstatemodified = false;
  return true;
}

void fujitsuAcStepHoriz(FujitsuProtocol *Fujitsu_) { fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStepHoriz); }

void fujitsuAcToggleSwingHoriz(FujitsuProtocol *Fujitsu_, const bool update) {
  if (update) {
      fujitsuAcSetSwing(Fujitsu_, fujitsuAcGetSwing(Fujitsu_) ^ kFujitsuAcSwingHoriz);
  }
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdToggleSwingHoriz);
}

void fujitsuAcStepVert(FujitsuProtocol *Fujitsu_) { fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStepVert); }

void fujitsuAcToggleSwingVert(FujitsuProtocol *Fujitsu_, const bool update) {
  if (update) {
      fujitsuAcSetSwing(Fujitsu_, fujitsuAcGetSwing(Fujitsu_) ^ kFujitsuAcSwingVert);
  }
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdToggleSwingVert);
}

void fujitsuAcSetCmd(FujitsuProtocol *Fujitsu_, const uint8_t cmd) {
  switch (cmd) {
    case kFujitsuAcCmdTurnOff:
    case kFujitsuAcCmdTurnOn:
    case kFujitsuAcCmdStayOn:
    case kFujitsuAcCmdStepVert:
    case kFujitsuAcCmdToggleSwingVert:
      Fujitsu_->fujitsu_cmd = cmd;
      break;
    case kFujitsuAcCmdStepHoriz:
    case kFujitsuAcCmdToggleSwingHoriz:
      switch (Fujitsu_->fujitsu_model) {
        case ARRAH2E:
        case ARJW2:
          Fujitsu_->fujitsu_cmd = cmd;
          break;
        default:
          Fujitsu_->fujitsu_cmd = kFujitsuAcCmdStayOn;
      }
      break;
    case kFujitsuAcCmdEcono:
    case kFujitsuAcCmdPowerful:
      switch (Fujitsu_->fujitsu_model) {
        case ARREB1E:
        case ARREW4E:
          Fujitsu_->fujitsu_cmd = cmd;
          break;
        default:
          Fujitsu_->fujitsu_cmd = kFujitsuAcCmdStayOn;
      }
      break;
    default:
      Fujitsu_->fujitsu_cmd = kFujitsuAcCmdStayOn;
  }
}

uint8_t fujitsuAcGetCmd(FujitsuProtocol *Fujitsu_) { return Fujitsu_->fujitsu_cmd; }

void fujitsuAcSetPower(FujitsuProtocol *Fujitsu_, const bool on) {
  fujitsuAcSetCmd(Fujitsu_, on ? kFujitsuAcCmdTurnOn : kFujitsuAcCmdTurnOff);
}

void fujitsuAcOff(FujitsuProtocol *Fujitsu_) { fujitsuAcSetPower(Fujitsu_, false); }
void fujitsuAcOn(FujitsuProtocol *Fujitsu_) { fujitsuAcSetPower(Fujitsu_, true); }
bool fujitsuAcGetPower(FujitsuProtocol *Fujitsu_) { return Fujitsu_->fujitsu_cmd != kFujitsuAcCmdTurnOff; }

void fujitsuAcSetOutsideQuiet(FujitsuProtocol *Fujitsu_, const bool on) {
  Fujitsu_->OutsideQuiet = on;
  Fujitsu_->fujitsu_rawstatemodified = true;
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

bool fujitsuAcGetOutsideQuiet(FujitsuProtocol *Fujitsu_) {
  switch (Fujitsu_->fujitsu_model) {
    case ARREB1E:
    case ARREW4E:
      return Fujitsu_->OutsideQuiet;
    default: return false;
  }
}

void fujitsuAcSetTemp(FujitsuProtocol *Fujitsu_, const float temp, const bool useCelsius) {
  float mintemp;
  float maxtemp;
  uint8_t offset;
  bool _useCelsius;
  float _temp;

  switch (Fujitsu_->fujitsu_model) {
    case ARREW4E:
      _useCelsius = useCelsius;
      _temp = temp;
      break;
    default:
      _useCelsius = true;
      _temp = useCelsius ? temp : ((temp - 32) * 5.0f / 9.0f);
  }
  fujitsuAcSetCelsius(Fujitsu_, _useCelsius);
  if (_useCelsius) {
    mintemp = kFujitsuAcMinTemp;
    maxtemp = kFujitsuAcMaxTemp;
    offset = kFujitsuAcTempOffsetC;
  } else {
    mintemp = kFujitsuAcMinTempF;
    maxtemp = kFujitsuAcMaxTempF;
    offset = kFujitsuAcTempOffsetF;
  }
  _temp = MAX(mintemp, _temp);
  _temp = MIN(maxtemp, _temp);
  if (_useCelsius) {
    if (Fujitsu_->fujitsu_model == ARREW4E) {
      Fujitsu_->Temp = (_temp - (offset / 2)) * 2;
    }
    else {
      Fujitsu_->Temp = (_temp - offset) * 4;
    }
  } else {
    Fujitsu_->Temp = _temp - offset;
  }
  Fujitsu_->fujitsu_rawstatemodified = true;
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

float fujitsuAcGetTemp(FujitsuProtocol *Fujitsu_) {
  if (Fujitsu_->fujitsu_model == ARREW4E) {
    if (Fujitsu_->Fahrenheit) {
      return Fujitsu_->Temp + kFujitsuAcTempOffsetF;
    }
    else {
      return (Fujitsu_->Temp / 2.0f) + (kFujitsuAcMinTemp / 2);
    }
  } else {
    return Fujitsu_->Temp / 4 + kFujitsuAcMinTemp;
  }
}

void fujitsuAcSetFanSpeed(FujitsuProtocol *Fujitsu_, const uint8_t fanSpeed) {
  if (fanSpeed > kFujitsuAcFanQuiet) {
    Fujitsu_->Fan = kFujitsuAcFanHigh;
  }
  else {
    Fujitsu_->Fan = fanSpeed;
  }
  Fujitsu_->fujitsu_rawstatemodified = true;
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

uint8_t fujitsuAcGetFanSpeed(FujitsuProtocol *Fujitsu_) { return Fujitsu_->Fan; }

void fujitsuAcSetMode(FujitsuProtocol *Fujitsu_, const uint8_t mode) {
  if (mode > kFujitsuAcModeHeat) {
    Fujitsu_->Mode = kFujitsuAcModeHeat;
  }
  else {
    Fujitsu_->Mode = mode;
  }
  Fujitsu_->fujitsu_rawstatemodified = true;
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

uint8_t fujitsuAcGetMode(FujitsuProtocol *Fujitsu_) { return Fujitsu_->Mode; }

void fujitsuAcSetSwing(FujitsuProtocol *Fujitsu_, const uint8_t swingMode) {
  Fujitsu_->Swing = swingMode;
  Fujitsu_->fujitsu_rawstatemodified = true;
  switch (Fujitsu_->fujitsu_model) {
    case ARDB1:
    case ARREB1E:
    case ARRY4:
      if (swingMode > kFujitsuAcSwingVert) {
          Fujitsu_->Swing = kFujitsuAcSwingVert;
      }
      break;
    case ARRAH2E:
    case ARJW2:
    default:
      if (swingMode > kFujitsuAcSwingBoth) {
          Fujitsu_->Swing = kFujitsuAcSwingBoth;
      }
  }
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

uint8_t fujitsuAcGetSwing(FujitsuProtocol *Fujitsu_) { return Fujitsu_->Swing; }

void fujitsuAcSetClean(FujitsuProtocol *Fujitsu_, const bool on) {
  Fujitsu_->Clean = on;
  Fujitsu_->fujitsu_rawstatemodified = true;
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

bool fujitsuAcGetClean(FujitsuProtocol *Fujitsu_) {
  switch (Fujitsu_->fujitsu_model) {
    case ARRY4: return Fujitsu_->Clean;
    default:    return false;
  }
}

void fujitsuAcSetFilter(FujitsuProtocol *Fujitsu_, const bool on) {
  Fujitsu_->Filter = on;
  Fujitsu_->fujitsu_rawstatemodified = true;
  fujitsuAcSetCmd(Fujitsu_, kFujitsuAcCmdStayOn);
}

bool fujitsuAcGetFilter(FujitsuProtocol *Fujitsu_) {
  switch (Fujitsu_->fujitsu_model) {
    case ARRY4: return Fujitsu_->Filter;
    default:    return false;
  }
}

void fujitsuAcSet10CHeat(FujitsuProtocol *Fujitsu_, const bool on) {
  switch (Fujitsu_->fujitsu_model) {
    case ARRAH2E:
    case ARREW4E:
      fujitsuAcSetClean(Fujitsu_, on);
      if (on) {
        Fujitsu_->Mode = kFujitsuAcModeFan;
        Fujitsu_->Power = true;
        Fujitsu_->Fan = kFujitsuAcFanAuto;
        Fujitsu_->Swing = kFujitsuAcSwingOff;
        Fujitsu_->fujitsu_rawstatemodified = true;
      }
    default:
      break;
  }
}

bool fujitsuAcGet10CHeat(FujitsuProtocol *Fujitsu_) {
  switch (Fujitsu_->fujitsu_model) {
    case ARRAH2E:
    case ARREW4E:
      return (Fujitsu_->Clean && Fujitsu_->Power &&
              Fujitsu_->Mode == kFujitsuAcModeFan &&
              Fujitsu_->Fan == kFujitsuAcFanAuto &&
              Fujitsu_->Swing == kFujitsuAcSwingOff);
    default: return false;
  }
}

uint8_t fujitsuAcGetTimerType(FujitsuProtocol *Fujitsu_) {
  switch (Fujitsu_->fujitsu_model) {
    case ARRAH2E:
    case ARREB1E: return Fujitsu_->TimerType;
    default:      return kFujitsuAcStopTimers;
  }
}

void fujitsuAcSetTimerType(FujitsuProtocol *Fujitsu_, const uint8_t timertype) {
  switch (timertype) {
    case kFujitsuAcSleepTimer:
    case kFujitsuAcOnTimer:
    case kFujitsuAcOffTimer:
    case kFujitsuAcStopTimers:
      Fujitsu_->TimerType = timertype;
      break;
    default: Fujitsu_->TimerType = kFujitsuAcStopTimers;
  }
  Fujitsu_->fujitsu_rawstatemodified = true;
}

uint16_t fujitsuAcGetOnTimer(FujitsuProtocol *Fujitsu_) {
  if (fujitsuAcGetTimerType(Fujitsu_) == kFujitsuAcOnTimer) {
    return Fujitsu_->OnTimer;
  }
  return 0;
}

void fujitsuAcSetOnTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins) {
  Fujitsu_->OnTimer = MIN((uint16_t)kFujitsuAcTimerMax, nr_mins);
  Fujitsu_->fujitsu_rawstatemodified = true;
  if (Fujitsu_->OnTimer) {
    Fujitsu_->TimerType = kFujitsuAcOnTimer;
  } else if (fujitsuAcGetTimerType(Fujitsu_) == kFujitsuAcOnTimer) {
    Fujitsu_->TimerType = kFujitsuAcStopTimers;
  }
}

uint16_t fujitsuAcGetOffSleepTimer(FujitsuProtocol *Fujitsu_) {
  switch (fujitsuAcGetTimerType(Fujitsu_)) {
    case kFujitsuAcOffTimer:
    case kFujitsuAcSleepTimer: return Fujitsu_->OffTimer;
    default:                   return 0;
  }
}

void fujitsuAcSetOffSleepTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins) {
  Fujitsu_->OffTimer = MIN((uint16_t)kFujitsuAcTimerMax, nr_mins);
  Fujitsu_->fujitsu_rawstatemodified = true;
}

void fujitsuAcSetOffTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins) {
  fujitsuAcSetOffSleepTimer(Fujitsu_, nr_mins);
  if (nr_mins) {
    Fujitsu_->TimerType = kFujitsuAcOffTimer;
  }
  else if (fujitsuAcGetTimerType(Fujitsu_) != kFujitsuAcOnTimer) {
    Fujitsu_->TimerType = kFujitsuAcStopTimers;
  }
}

void fujitsuAcSetSleepTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins) {
  fujitsuAcSetOffSleepTimer(Fujitsu_, nr_mins);
  if (nr_mins) {
    Fujitsu_->TimerType = kFujitsuAcSleepTimer;
  }
  else if (fujitsuAcGetTimerType(Fujitsu_) != kFujitsuAcOnTimer) {
    Fujitsu_->TimerType = kFujitsuAcStopTimers;
  }
}

bool fujitsuAcValidChecksum(uint8_t* state, const uint16_t length) {
  uint8_t sum = 0;
  uint8_t sum_complement = 0;
  uint8_t checksum = state[length - 1];
  switch (length) {
    case kFujitsuAcStateLengthShort:
      return state[length - 1] == (uint8_t)~state[length - 2];
    case kFujitsuAcStateLength - 1:
      sum = sumBytes8(state, length - 1, 0);
      sum_complement = 0x9B;
      break;
    case kFujitsuAcStateLength:
      sum = sumBytes8(state + kFujitsuAcStateLengthShort,
                      length - 1 - kFujitsuAcStateLengthShort, 0);
      break;
    default:
      return true;
  }
  return checksum == (uint8_t)(sum_complement - sum);
}

void fujitsuAcSetId(FujitsuProtocol *Fujitsu_, const uint8_t num) {
  Fujitsu_->Id = num;
  Fujitsu_->fujitsu_rawstatemodified = true;
}

uint8_t fujitsuAcGetId(FujitsuProtocol *Fujitsu_) { return Fujitsu_->Id; }

void fujitsuAcSetCelsius(FujitsuProtocol *Fujitsu_, const bool on) {
  Fujitsu_->Fahrenheit = !on;
  Fujitsu_->fujitsu_rawstatemodified = true;
}

bool fujitsuAcGetCelsius(FujitsuProtocol *Fujitsu_) { return !Fujitsu_->Fahrenheit; }

uint8_t fujitsuAcConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kFujitsuAcModeCool;
    case kHeatOpMode: return kFujitsuAcModeHeat;
    case kDryOpMode:  return kFujitsuAcModeDry;
    case kFanOpMode:  return kFujitsuAcModeFan;
    default:          return kFujitsuAcModeAuto;
  }
}

uint8_t fujitsuAcConvertFan(fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kFujitsuAcFanQuiet;
    case kLowFanSpeed:    return kFujitsuAcFanLow;
    case kMediumFanSpeed: return kFujitsuAcFanMed;
    case kHighFanSpeed:
    case kMaxFanSpeed:    return kFujitsuAcFanHigh;
    default:              return kFujitsuAcFanAuto;
  }
}

opmode_t fujitsuAcToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kFujitsuAcModeCool: return kCoolOpMode;
    case kFujitsuAcModeHeat: return kHeatOpMode;
    case kFujitsuAcModeDry:  return kDryOpMode;
    case kFujitsuAcModeFan:  return kFanOpMode;
    default:                 return kAutoOpMode;
  }
}

fanspeed_t fujitsuAcToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kFujitsuAcFanHigh:  return kMaxFanSpeed;
    case kFujitsuAcFanMed:   return kMediumFanSpeed;
    case kFujitsuAcFanLow:   return kLowFanSpeed;
    case kFujitsuAcFanQuiet: return kMinFanSpeed;
    default:                 return kAutoFanSpeed;
  }
}

state_t fujitsuAcToCommon(FujitsuProtocol *Fujitsu_, const state_t *prev) {
  state_t result = {};
  if (prev != NULL) {
      result = *prev;
  }
  result.protocol = FUJITSU_AC;
  fujitsuAcCheckSum(Fujitsu_);
  result.model = Fujitsu_->fujitsu_model;
  result.power = fujitsuAcGetPower(Fujitsu_);
  if (fujitsuAcIsLongCode(Fujitsu_) || prev == NULL) {
    result.mode = fujitsuAcToCommonMode(Fujitsu_->Mode);
    result.celsius = fujitsuAcGetCelsius(Fujitsu_);
    {
      const float minHeat = result.celsius ? kFujitsuAcMinHeat
                                           : kFujitsuAcMinHeatF;
      result.degrees = fujitsuAcGet10CHeat(Fujitsu_) ? minHeat : fujitsuAcGetTemp(Fujitsu_);
    }
    result.fanspeed = fujitsuAcToCommonFanSpeed(Fujitsu_->Fan);
    uint8_t swing = Fujitsu_->Swing;
    switch (Fujitsu_->fujitsu_model) {
      case ARREB1E:
      case ARRAH2E:
      case ARRY4:
        result.clean = Fujitsu_->Clean;
        result.filter = Fujitsu_->Filter;
        result.swingv = (swing & kFujitsuAcSwingVert) ? kAutoSwingV
                                                      : kOffSwingV;
        result.swingh = (swing & kFujitsuAcSwingHoriz) ? kAutoSwingH
                                                       : kOffSwingH;
        break;
      case ARDB1:
      case ARJW2:
      default:
        result.swingv = kOffSwingV;
        result.swingh = kOffSwingH;
    }
  }
  result.quiet = Fujitsu_->Fan == kFujitsuAcFanQuiet;
  result.turbo = Fujitsu_->fujitsu_cmd == kFujitsuAcCmdPowerful;
  result.econo = Fujitsu_->fujitsu_cmd == kFujitsuAcCmdEcono;
  result.light = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void fujitsuAcToString(FujitsuProtocol *Fujitsu_, char *buf, size_t cap) {
  addIntToString(buf, cap, Fujitsu_->fujitsu_model, kModelStr, false);
  addIntToString(buf, cap, Fujitsu_->Id, kIdStr, true);
  addBoolToString(buf, cap, fujitsuAcGetPower(Fujitsu_), kPowerStr, true);
  if (Fujitsu_->fujitsu_rawstatemodified || fujitsuAcIsLongCode(Fujitsu_)) {
    addModeToString(buf, cap, Fujitsu_->Mode, kFujitsuAcModeAuto,
                    kFujitsuAcModeCool, kFujitsuAcModeHeat, kFujitsuAcModeDry,
                    kFujitsuAcModeFan);
    addTempToString(buf, cap, (uint8_t)fujitsuAcGetTemp(Fujitsu_), fujitsuAcGetCelsius(Fujitsu_),
                    true);
    addFanToString(buf, cap, Fujitsu_->Fan, kFujitsuAcFanHigh, kFujitsuAcFanLow,
                   kFujitsuAcFanAuto, kFujitsuAcFanQuiet, kFujitsuAcFanMed,
                   kFujitsuAcFanHigh);
    switch (Fujitsu_->fujitsu_model) {
      case ARDB1:
      case ARJW2:
        break;
      case ARRAH2E:
      case ARREB1E:
      case ARRY4:
        addBoolToString(buf, cap, fujitsuAcGetClean(Fujitsu_), kCleanStr, true);
        addBoolToString(buf, cap, fujitsuAcGetFilter(Fujitsu_), kFilterStr, true);
        __attribute__((fallthrough));
      default:
        addIntToString(buf, cap, Fujitsu_->Swing, kSwingStr, true);
    }
  }
  addIntToString(buf, cap, Fujitsu_->fujitsu_cmd, kCommandStr, true);
  if (Fujitsu_->fujitsu_rawstatemodified || fujitsuAcIsLongCode(Fujitsu_)) {
    uint16_t mins = 0;
    switch (Fujitsu_->fujitsu_model) {
      case ARREB1E:
      case ARREW4E:
        addBoolToString(buf, cap, fujitsuAcGetOutsideQuiet(Fujitsu_), kOutsideQuietStr,
                        true);
        __attribute__((fallthrough));
      case ARRAH2E:
        switch (fujitsuAcGetTimerType(Fujitsu_)) {
          case kFujitsuAcOnTimer:  mins = fujitsuAcGetOnTimer(Fujitsu_); break;
          case kFujitsuAcOffTimer:
          case kFujitsuAcSleepTimer: mins = fujitsuAcGetOffSleepTimer(Fujitsu_); break;
        }
        if (mins) {
          minsToString(buf, cap, mins);
        }
        else {
          addLabeledString(buf, cap, kOffStr, kTimerStr, true);
        }
        break;
      default:
        break;
    }
  }
}
