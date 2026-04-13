// Copyright 2015 Darryl Smith
// Copyright 2015 cheaplin
// Copyright 2017-2021 David Conran

#include "ir_LG.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_Class.h"
#include "ir_utils.h"
#include "irtext.h"

 #define  kLgBitMark  550
 #define  kLgOneSpace  1600
 #define  kLgZeroSpace  550
 #define  kLgRptSpace  2250
 #define  kLgMinGap  39750
 #define  kLgMinMessageLength  108050

 #define  kLgHdrMark  8500
 #define  kLgHdrSpace  4250

 #define  kLg32HdrMark  4500
 #define  kLg32HdrSpace  4450
 #define  kLg32RptHdrMark  8950

 #define  kLg2HdrMark  3200
 #define  kLg2HdrSpace  9900
 #define  kLg2BitMark  480

#define  kLgAcAKB74955603DetectionMask  0x0000080
#define   kLgAcChecksumSize  4

#define   kLgAcSwingHOffsetSize  (kLgAcChecksumSize + 1)
#define  kLgAcSwingHSignature   (kLgAcSwingHOff >> kLgAcSwingHOffsetSize)
#define  kLgAcVaneSwingVBase  0x8813200

#ifdef VANESWINGVPOS
#undef VANESWINGVPOS
#endif
#define VANESWINGVPOS(code) (code % kLgAcVaneSwingVSize)

void lgBegin(){
  return;
}

void sendLG(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  uint16_t repeatHeaderMark = 0;
  uint8_t duty = kDutyDefault;
  reset_ir_data_burst(sctx);
  if (nbits >= kLg32Bits) {

    sendSAMSUNG(sctx, data, nbits, 0);
    repeatHeaderMark = kLg32RptHdrMark;
    duty = 33;
    repeat++;
  } else {

    repeatHeaderMark = kLgHdrMark;
    sendGenericMT(sctx, kLgHdrMark, kLgHdrSpace, kLgBitMark, kLgOneSpace, kLgBitMark,
                kLgZeroSpace, kLgBitMark, kLgMinGap, kLgMinMessageLength, data,
                nbits, 38, true, 0,
                duty);
  }

  if (repeat) {
    sendGenericMT(sctx, repeatHeaderMark, kLgRptSpace, 0, 0, 0, 0,
                kLgBitMark, kLgMinGap, kLgMinMessageLength, 0, 0,
                38, true, repeat - 1, duty);
  }
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void sendLG2(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (nbits >= kLg32Bits) {

    sendLG(sctx, data, nbits, repeat);
    return;
  }
  reset_ir_data_burst(sctx);

  sendGenericMT(sctx, kLg2HdrMark, kLg2HdrSpace, kLg2BitMark, kLgOneSpace, kLg2BitMark,
              kLgZeroSpace, kLg2BitMark, kLgMinGap, kLgMinMessageLength, data,
              nbits, 38, true, 0,
              33);

  if (repeat) {
    sendGenericMT(sctx, kLg2HdrMark, kLgRptSpace, 0, 0, 0, 0,
                kLgBitMark, kLgMinGap, kLgMinMessageLength, 0, 0,
                38, true, repeat - 1, 50);
  }

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

uint32_t encodeLG(uint16_t address, uint16_t command) {
  return ((address << 20) | (command << kLgAcChecksumSize) |sumNibbles64(command, 4, 0, true));
}

bool decodeLG(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict) {
  if (nbits >= kLg32Bits) {
    if (results->rawlen <= 2 * nbits + 2 * (kHeader + kFooter) - 1 + offset) {
      return false;
    }
  } else {
    if (results->rawlen <= 2 * nbits + kHeader - 1 + offset) {
      return false;
    }
  }

  if (strict && nbits != kLgBits && nbits != kLg32Bits) {
    return false;
  }

  uint32_t kHdrSpace;
  if (matchMark(results->rawbuf[offset], kLgHdrMark,kUseDefTol,kMarkExcess)) {
    kHdrSpace = kLgHdrSpace;
  }
  else if (matchMark(results->rawbuf[offset], kLg2HdrMark,kUseDefTol,kMarkExcess)) {
    kHdrSpace = kLg2HdrSpace;
  }
  else if (matchMark(results->rawbuf[offset], kLg32HdrMark,kUseDefTol,kMarkExcess)) {
    kHdrSpace = kLg32HdrSpace;
  }
  else {
    return false;
  }
  offset++;

  const uint16_t kBitmark = (kHdrSpace == kLg2HdrSpace) ? kLg2BitMark
                                                        : kLgBitMark;

  uint64_t data = 0;
  uint16_t used = matchGeneric64(results->rawbuf + offset, &data,
                               results->rawlen - offset, nbits,
                               0,
                               kHdrSpace,
                               kBitmark, kLgOneSpace, kBitmark, kLgZeroSpace,
                               kBitmark, kLgMinGap, true, kUseDefTol, 0, true);
  if (!used) {
      return false;
  }
  offset += used;

  if (nbits >= kLg32Bits) {

    uint64_t unused;
    if (!matchGeneric64(results->rawbuf + offset, &unused,
                      results->rawlen - offset, 0,
                      kLg32RptHdrMark, kLgRptSpace,
                      kBitmark, kLgOneSpace, kBitmark, kLgZeroSpace,
                      kBitmark, kLgMinGap, true, kUseDefTol,kMarkExcess,true)) {
        return false;
    }
  }

  uint16_t command = (data >> kLgAcChecksumSize);

  if (strict && (data & 0xF) != sumNibbles64(command, 4,0,true)) {
    return false;
  }

  if (kHdrSpace == kLg2HdrSpace) {
    results->decode_type = LG2;
  }
  else {
    results->decode_type = LG;
  }
  results->bits = nbits;
  results->value = data;
  results->command = command;
  results->address = data >> 20;
  return true;
}

void IRLgAc(ir_send_ctx_t *sctx, LGProtocol *LG_, const uint16_t pin, const bool inverted,
               const bool use_modulation){
    IRsend(sctx, pin, inverted, use_modulation);
    lgStateReset(LG_);
}

void  lgStateReset(LGProtocol *LG_) {
  lgSetRaw(LG_, kLgAcOffCommand,UNKNOWN);
  lgSetModel(LG_, GE6711AR2853M);
  LG_->_light = true;
  LG_->_swingv = kLgAcSwingVOff;
  LG_->_swingh = false;
  for (uint8_t i = 0; i < kLgAcSwingVMaxVanes; i++) {
    LG_->_vaneswingv[i] = 0;
  }
  lgUpdateSwingPrev(LG_);
}

void  lgSend(ir_send_ctx_t *sctx, LGProtocol *LG_, const uint16_t repeat) {
  if (lgGetPower(LG_)) {
    ir_send(sctx, LG_->_protocol, lgGetRaw(LG_), kLgBits, repeat);

    switch (lgGetModel(LG_)) {
      case LG6711A20083V:

        if (LG_->_swingv != LG_->_swingv_prev) {
          ir_send(sctx, LG_->_protocol, LG_->_swingv, kLgBits, repeat);
        }
        break;
      case AKB74955603:

        if (LG_->_swingv != LG_->_swingv_prev) {
          ir_send(sctx, LG_->_protocol, LG_->_swingv, kLgBits, repeat);
        }

        if (!LG_->_light) {
            ir_send(sctx, LG_->_protocol, kLgAcLightToggle, kLgBits, repeat);
        }
        break;
      case AKB73757604:

        for (uint8_t i = 0; i < kLgAcSwingVMaxVanes; i++) {
          if (LG_->_vaneswingv[i] != LG_->_vaneswingv_prev[i]) {
            ir_send(sctx, LG_->_protocol, lgCalcVaneSwingV(i, LG_->_vaneswingv[i]), kLgBits,
                         repeat);
          }
        }

        if (LG_->_swingh != LG_->_swingh_prev) {
          ir_send(sctx, LG_->_protocol, LG_->_swingh ? kLgAcSwingHAuto : kLgAcSwingHOff,
                       kLgBits, repeat);
        }
        break;
      default:
        break;
    }
    lgUpdateSwingPrev(LG_);
  } else {

    ir_send(sctx, LG_->_protocol, kLgAcOffCommand, kLgBits, repeat);
  }
}

bool  _lgIsNormal(LGProtocol *LG_){
  switch ( LG_->raw) {
    case kLgAcOffCommand:
    case kLgAcLightToggle:
      return false;
  }
  if (lgIsSwing(LG_)) {
      return false;
  }
  return true;
}

void  lgSetModel(LGProtocol *LG_, const lg_ac_remote_model_t model) {
  switch (model) {
    case AKB75215403:
    case AKB74955603:
    case AKB73757604:
      LG_->_protocol = LG2;
      break;
    case GE6711AR2853M:
    case LG6711A20083V:
      LG_->_protocol = LG;
      break;
    default:
      return;
  }
  LG_->_model = model;
}

lg_ac_remote_model_t  lgGetModel(LGProtocol *LG_)  { return LG_->_model; }

bool  _lgIsAKB73757604(LGProtocol *LG_)  { return lgIsSwingH(LG_) || lgIsVaneSwingV(LG_); }

bool  _lgIsLG6711A20083V(LGProtocol *LG_)  { return lgIsSwingVToggle(LG_); }

uint32_t  lgGetRaw(LGProtocol *LG_) {
  lgChecksum(LG_);
  return  LG_->raw;
}

void  lgSetRaw(LGProtocol *LG_, const uint32_t new_code, const decode_type_t protocol) {
   LG_->raw = new_code;

  switch (protocol) {
    case LG:
      if (lgIsSwingVToggle(LG_)) {
        lgSetModel(LG_, LG6711A20083V);
      }
      else {
        lgSetModel(LG_, GE6711AR2853M);
      }
      break;
    case LG2:
      lgSetModel(LG_, AKB75215403);
      break;
    default:

      break;
  }

  if (_lgIsAKB74955603(LG_)) {
    lgSetModel(LG_, AKB74955603);
    if (lgIsSwingV(LG_)) {
        LG_->_swingv = new_code;
    }
  }
  if (_lgIsAKB73757604(LG_)) {
    lgSetModel(LG_, AKB73757604);
    if (lgIsVaneSwingV(LG_)) {

      const uint32_t vanecode = lgGetVaneCode( LG_->raw);
      LG_->_vaneswingv[vanecode / kLgAcVaneSwingVSize] = VANESWINGVPOS(vanecode);
    } else if (lgIsSwingH(LG_)) {
      LG_->_swingh = ( LG_->raw == kLgAcSwingHAuto);
    }
  }
  LG_->_temp = 15;
  LG_->_temp = lgGetTemp(LG_);
}

 uint8_t  lgCalcChecksum(const uint32_t state) {
  return sumNibbles64(state >> kLgAcChecksumSize, 4,0,true);
}

 bool  lgValidChecksum(const uint32_t state) {
  LGProtocol LGp;
  LGp.raw = state;
  return lgCalcChecksum(state) == LGp.Sum;
}

void  lgChecksum(LGProtocol *LG_) {
   LG_->Sum = lgCalcChecksum( LG_->raw);
}

void  lgOn(LGProtocol *LG_) { lgSetPower(LG_, true); }

void  lgOff(LGProtocol *LG_) { lgSetPower(LG_, false); }

void  lgSetPower(LGProtocol *LG_, const bool on) {
   LG_->Power = (on ? kLgAcPowerOn : kLgAcPowerOff);
  if (on) {
    lgSetTemp(LG_, LG_->_temp);
  }
  else {
    _lgSetTemp(LG_, 0);
  }
}

bool  lgGetPower(LGProtocol *LG_)  {
  return  LG_->Power == kLgAcPowerOn;
}

bool  lgIsOffCommand(LGProtocol *LG_)  { return  LG_->raw == kLgAcOffCommand; }

void  lgSetLight(LGProtocol *LG_, const bool on) { LG_->_light = on; }

bool  lgGetLight(LGProtocol *LG_)  { return LG_->_light; }

bool  lgIsLightToggle(LGProtocol *LG_)  { return  LG_->raw == kLgAcLightToggle; }

inline void  _lgSetTemp(LGProtocol *LG_, const uint8_t value) {  LG_->Temp = value; }

void  lgSetTemp(LGProtocol *LG_, const uint8_t degrees) {
  uint8_t temp =  MAX(kLgAcMinTemp, degrees);
  temp = MIN(kLgAcMaxTemp, temp);
  LG_->_temp = temp;
  _lgSetTemp(LG_, temp - kLgAcTempAdjust);
}

uint8_t  lgGetTemp(LGProtocol *LG_)  {
  return _lgIsNormal(LG_) ?  LG_->Temp + kLgAcTempAdjust : LG_->_temp;
}

void  lgSetFan(LGProtocol *LG_, const uint8_t speed) {
  uint8_t _speed = speed;

  if (lgGetModel(LG_) != AKB74955603) {
    switch (speed) {
      case kLgAcFanLowAlt:
         LG_->Fan = kLgAcFanLow;
        return;
      case kLgAcFanHigh:
         LG_->Fan = kLgAcFanMax;
        return;
    }
  }
  switch (speed) {
    case kLgAcFanLow:
    case kLgAcFanLowAlt:
      _speed = (lgGetModel(LG_) != AKB74955603)
          ? kLgAcFanLow : kLgAcFanLowAlt;
      break;
    case kLgAcFanHigh:
      _speed = (lgGetModel(LG_) != AKB74955603)
          ? kLgAcFanMax : speed;
      break;
    case kLgAcFanAuto:
    case kLgAcFanLowest:
    case kLgAcFanMedium:
    case kLgAcFanMax:
      _speed = speed;
      break;
    default:
      _speed = kLgAcFanAuto;
  }
   LG_->Fan = _speed;
}

uint8_t  lgGetFan(LGProtocol *LG_)  { return  LG_->Fan; }

uint8_t  lgGetMode(LGProtocol *LG_)  { return  LG_->Mode; }

void  lgSetMode(LGProtocol *LG_, const uint8_t mode) {
  switch (mode) {
    case kLgAcAuto:
    case kLgAcDry:
    case kLgAcHeat:
    case kLgAcCool:
    case kLgAcFan:
       LG_->Mode = mode;
      break;
    default:
       LG_->Mode = kLgAcAuto;
  }
}

bool  lgIsSwingVToggle(LGProtocol *LG_)  { return  LG_->raw == kLgAcSwingVToggle; }

bool  lgIsSwing(LGProtocol *LG_)  {
  return (( LG_->raw >> 12) == kLgAcSwingSignature) || lgIsSwingVToggle(LG_);
}

bool  lgIsSwingV(LGProtocol *LG_)  {
  const uint32_t code =  LG_->raw >> kLgAcChecksumSize;
  return (code >= (kLgAcSwingVLowest >> kLgAcChecksumSize) &&
          code < (kLgAcSwingHAuto >> kLgAcChecksumSize)) || lgIsSwingVToggle(LG_);
}

bool  lgIsSwingH(LGProtocol *LG_)  {
  return ( LG_->raw >> kLgAcSwingHOffsetSize) == kLgAcSwingHSignature;
}

bool  lgGetSwingH(LGProtocol *LG_)  { return LG_->_swingh; }

void  lgSetSwingH(LGProtocol *LG_, const bool on) { LG_->_swingh = on; }

bool  lgIsVaneSwingV(LGProtocol *LG_)  {
  return  LG_->raw > kLgAcVaneSwingVBase &&
       LG_->raw < (kLgAcVaneSwingVBase +
               ((kLgAcSwingVMaxVanes *
                 kLgAcVaneSwingVSize) << kLgAcChecksumSize));
}

void  lgSetSwingV(LGProtocol *LG_, const uint32_t position) {

  if (position == kLgAcSwingVOff || position == kLgAcSwingVToggle ||
      lgToCommonSwingV(position) != kOffSwingV) {
    if (position <= 0xFF) {
      LG_->_swingv = (kLgAcSwingSignature << 8 | position) << kLgAcChecksumSize;
      LG_->_swingv |= lgCalcChecksum(LG_->_swingv);
    } else {
      LG_->_swingv = position;
    }
  }
}

void  lgUpdateSwingPrev(LGProtocol *LG_) {
  LG_->_swingv_prev = LG_->_swingv;
  for (uint8_t i = 0; i < kLgAcSwingVMaxVanes; i++) {
    LG_->_vaneswingv_prev[i] = LG_->_vaneswingv[i];
  }
}

uint32_t  lgGetSwingV(LGProtocol *LG_)  { return LG_->_swingv; }

void  lgSetVaneSwingV(LGProtocol *LG_, const uint8_t vane, const uint8_t position) {
  if (vane < kLgAcSwingVMaxVanes) {
    if (position && position <= kLgAcVaneSwingVLowest) {
  }
    }
      LG_->_vaneswingv[vane] = position;
}

uint8_t  lgGetVaneSwingV(LGProtocol *LG_, const uint8_t vane)  {
  return (vane < kLgAcSwingVMaxVanes) ? LG_->_vaneswingv[vane] : 0;
}

 uint8_t  lgGetVaneCode(const uint32_t raw) {
  return (raw - kLgAcVaneSwingVBase) >> kLgAcChecksumSize;
}

 uint32_t  lgCalcVaneSwingV(const uint8_t vane, const uint8_t position) {
  uint32_t result = kLgAcVaneSwingVBase;
  if (vane < kLgAcSwingVMaxVanes) {
    if (position && position <= kLgAcVaneSwingVLowest) {
  }
    }
      result += ((vane * kLgAcVaneSwingVSize + position) << kLgAcChecksumSize);
  return result | lgCalcChecksum(result);
}

 uint8_t  lgConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kLgAcCool;
    case kHeatOpMode: return kLgAcHeat;
    case kFanOpMode:  return kLgAcFan;
    case kDryOpMode:  return kLgAcDry;
    default:                     return kLgAcAuto;
  }
}

 opmode_t  lgToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kLgAcCool: return kCoolOpMode;
    case kLgAcHeat: return kHeatOpMode;
    case kLgAcDry:  return kDryOpMode;
    case kLgAcFan:  return kFanOpMode;
    default:        return kAutoOpMode;
  }
}

 uint8_t  lgConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:    return kLgAcFanLowest;
    case kLowFanSpeed:    return kLgAcFanLow;
    case kMediumFanSpeed: return kLgAcFanMedium;
    case kHighFanSpeed:   return kLgAcFanHigh;
    case kMaxFanSpeed:    return kLgAcFanMax;
    default:                         return kLgAcFanAuto;
  }
}

 fanspeed_t  lgToCommonFanSpeed(const uint8_t speed) {
  switch (speed) {
    case kLgAcFanMax:     return kMaxFanSpeed;
    case kLgAcFanHigh:    return kHighFanSpeed;
    case kLgAcFanMedium:  return kMediumFanSpeed;
    case kLgAcFanLow:
    case kLgAcFanLowAlt:  return kLowFanSpeed;
    case kLgAcFanLowest:  return kMinFanSpeed;
    default:              return kAutoFanSpeed;
  }
}

 uint32_t  lgConvertSwingV(const swingv_t swingv) {
  switch (swingv) {
    case kHighestSwingV: return kLgAcSwingVHighest;
    case kHighSwingV:    return kLgAcSwingVHigh;
    case kMiddleSwingV:  return kLgAcSwingVMiddle;
    case kLowSwingV:     return kLgAcSwingVLow;
    case kLowestSwingV:  return kLgAcSwingVLowest;
    case kAutoSwingV:    return kLgAcSwingVSwing;
    default:             return kLgAcSwingVOff;
  }
}

 swingv_t  lgToCommonSwingV(const uint32_t code) {
  switch (code) {
    case kLgAcSwingVHighest_Short:
    case kLgAcSwingVHighest: return kHighestSwingV;
    case kLgAcSwingVHigh_Short:
    case kLgAcSwingVHigh:    return kHighSwingV;
    case kLgAcSwingVUpperMiddle_Short:
    case kLgAcSwingVUpperMiddle:
    case kLgAcSwingVMiddle_Short:
    case kLgAcSwingVMiddle:  return kMiddleSwingV;
    case kLgAcSwingVLow_Short:
    case kLgAcSwingVLow:     return kLowSwingV;
    case kLgAcSwingVLowest_Short:
    case kLgAcSwingVLowest:  return kLowestSwingV;
    case kLgAcSwingVToggle:
    case kLgAcSwingVSwing_Short:
    case kLgAcSwingVSwing:   return kAutoSwingV;
    default:                 return kOffSwingV;
  }
}

 swingv_t  lgToCommonVaneSwingV(const uint8_t pos) {
  switch (pos) {
    case kLgAcVaneSwingVHigh:    return kHighSwingV;
    case kLgAcVaneSwingVUpperMiddle:
    case kLgAcVaneSwingVMiddle:  return kMiddleSwingV;
    case kLgAcVaneSwingVLow:     return kLowSwingV;
    case kLgAcVaneSwingVLowest:  return kLowestSwingV;
    default:                     return kHighestSwingV;
  }
}

 uint8_t  lgConvertVaneSwingV(const swingv_t swingv) {
  switch (swingv) {
    case kHighSwingV:    return kLgAcVaneSwingVHigh;
    case kMiddleSwingV:  return kLgAcVaneSwingVMiddle;
    case kLowSwingV:     return kLgAcVaneSwingVLow;
    case kLowestSwingV:  return kLgAcVaneSwingVLowest;
    default:             return kLgAcVaneSwingVHighest;
  }
}

state_t  lgToCommon(LGProtocol *LG_, const state_t *prev)  {
  state_t result = {};

  if (prev != NULL) {
    result = *prev;
  } else {

    result.light = true;
    result.swingv = lgToCommonSwingV(lgGetSwingV(LG_));
  }
  result.protocol = LG_->_protocol;
  if (lgIsLightToggle(LG_)) {
    result.light = !result.light;
    return result;
  } else {
    result.light = LG_->_light;
  }
  result.model = lgGetModel(LG_);
  result.power = lgGetPower(LG_);
  result.mode = lgToCommonMode( LG_->Mode);
  result.celsius = true;
  result.degrees = lgGetTemp(LG_);
  result.fanspeed = lgToCommonFanSpeed( LG_->Fan);
  if (lgIsSwingV(LG_)) {
      result.swingv = lgToCommonSwingV(lgGetSwingV(LG_));
  }
  if (lgIsVaneSwingV(LG_)) {
    result.swingv = lgToCommonVaneSwingV(VANESWINGVPOS(lgGetVaneCode( LG_->raw)));
  }
  result.swingh = lgIsSwingH(LG_) ? kAutoSwingH : kOffSwingH;

  result.quiet = false;
  result.turbo = false;
  result.filter = false;
  result.clean = false;
  result.econo = false;
  result.beep = false;
  result.sleep = -1;
  result.clock = -1;
  return result;
}

void  lgToString(LGProtocol *LG_, char *buf, size_t cap)  {
  addModelToString(buf, cap,LG_->_protocol, lgGetModel(LG_), false);
  if (_lgIsNormal(LG_)) {
    addBoolToString(buf, cap,lgGetPower(LG_), kPowerStr, true);
    if (lgGetPower(LG_)) {
      addModeToString(buf, cap,LG_->Mode, kLgAcAuto, kLgAcCool,
                                kLgAcHeat, kLgAcDry, kLgAcFan);
      addTempToString(buf, cap,lgGetTemp(LG_),true,true);
      addFanToString(buf, cap,LG_->Fan, kLgAcFanHigh,
                               _lgIsAKB74955603(LG_) ? kLgAcFanLowAlt : kLgAcFanLow,
                               kLgAcFanAuto, kLgAcFanLowest, kLgAcFanMedium,
                               kLgAcFanMax);
    }
  }else {
    if (lgIsOffCommand(LG_)) {
      addBoolToString(buf, cap,false, kPowerStr,true);
    } else if (lgIsLightToggle(LG_)) {
      addBoolToString(buf, cap,true, kLightToggleStr,true);
    } else if (lgIsSwingH(LG_)) {
      addBoolToString(buf, cap,LG_->_swingh, kSwingHStr,true);
    } else if (lgIsSwingV(LG_)) {
      if (lgIsSwingVToggle(LG_)){
        addToggleToString(buf, cap,lgIsSwingVToggle(LG_), kSwingVStr,true);
      }
      else {
        addSwingVToString(buf, cap,(uint8_t)(LG_->_swingv >> kLgAcChecksumSize),
                                    0,
                                    kLgAcSwingVHighest_Short,
                                    kLgAcSwingVHigh_Short,
                                    kLgAcSwingVUpperMiddle_Short,
                                    kLgAcSwingVMiddle_Short,
                                    0,
                                    kLgAcSwingVLow_Short,
                                    kLgAcSwingVLowest_Short,
                                    kLgAcSwingVOff_Short,
                                    kLgAcSwingVSwing_Short,
                                    0, 0);
      }

    } else if (lgIsVaneSwingV(LG_)) {
      const uint8_t vane = lgGetVaneCode(LG_->raw) / kLgAcVaneSwingVSize;
       addIntToString(buf, cap,vane, kVaneStr,true);
       addSwingVToString(buf, cap,LG_->_vaneswingv[vane],
                                  0,
                                  kLgAcVaneSwingVHighest,
                                  kLgAcVaneSwingVHigh,
                                  kLgAcVaneSwingVUpperMiddle,
                                  kLgAcVaneSwingVMiddle,
                                  0,
                                  kLgAcVaneSwingVLow,
                                  kLgAcVaneSwingVLowest,

                                  0, 0, 0, 0);
    }
  }
}

bool _lgIsAKB74955603(LGProtocol *LG_)  {
  return ((LG_->raw & kLgAcAKB74955603DetectionMask) && _lgIsNormal(LG_)) ||
      (lgIsSwingV(LG_) && !lgIsSwingVToggle(LG_)) || lgIsLightToggle(LG_);
}

bool  lgIsValidLgAc(LGProtocol *LG_)  {
  return lgValidChecksum( LG_->raw) && ( LG_->Sign == kLgAcSignature);
}
