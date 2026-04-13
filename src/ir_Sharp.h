// Copyright 2019 crankyoldgit
#ifndef IR_SHARP_H_
#define IR_SHARP_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t raw[13];
    struct {

      uint8_t pad[4];

      uint8_t Temp  :4;
      uint8_t Model :1;
      uint8_t       :3;

      uint8_t              :4;
      uint8_t PowerSpecial :4;

      uint8_t Mode  :2;
      uint8_t       :1;
      uint8_t Clean :1;
      uint8_t Fan   :3;
      uint8_t       :1;

      uint8_t TimerHours   :4;
      uint8_t              :2;
      uint8_t TimerType    :1;
      uint8_t TimerEnabled :1;

      uint8_t Swing :3;
      uint8_t       :5;

      uint8_t :8;

      uint8_t Special :8;

      uint8_t        :2;
      uint8_t Ion    :1;
      uint8_t        :1;
      uint8_t Model2 :1;
      uint8_t        :3;

      uint8_t     :4;
      uint8_t Sum :4;
    };
  };

  uint8_t userTemp;
  uint8_t userMode;
  uint8_t userFan;
  sharp_ac_remote_model_t model;
} SharpProtocol;

#define kSharpAcByteTemp 4
#define kSharpAcMinTemp  15
#define kSharpAcMaxTemp  30

#define kSharpAcPowerUnknown        0
#define kSharpAcPowerOnFromOff      1
#define kSharpAcPowerOff            2
#define kSharpAcPowerOn             3
#define kSharpAcPowerSetSpecialOn   6
#define kSharpAcPowerSetSpecialOff  7
#define kSharpAcPowerTimerSetting   8

#define kSharpAcAuto      0x0
#define kSharpAcFan       0x0
#define kSharpAcDry       0x3
#define kSharpAcCool      0x2
#define kSharpAcHeat      0x1

#define kSharpAcFanAuto       0x2
#define kSharpAcFanMin        0x4
#define kSharpAcFanMed        0x3
#define kSharpAcFanA705Low    0x3
#define kSharpAcFanHigh       0x5
#define kSharpAcFanA705Med    0x5
#define kSharpAcFanMax        0x7

#define kSharpAcTimerIncrement 30
#define kSharpAcTimerHoursOff  0x0
#define kSharpAcTimerHoursMax  0xC
#define kSharpAcOffTimerType   0
#define kSharpAcOnTimerType    1

#define kSharpAcSwingVIgnore  0x0
#define kSharpAcSwingVHigh    0x1
#define kSharpAcSwingVOff     0x2
#define kSharpAcSwingVMid     0x3
#define kSharpAcSwingVLow     0x4
#define kSharpAcSwingVLast    0x5
#define kSharpAcSwingVLowest  0x6
#define kSharpAcSwingVCoanda  kSharpAcSwingVLowest
#define kSharpAcSwingVToggle  0x7

#define kSharpAcSpecialPower         0x00
#define kSharpAcSpecialTurbo         0x01
#define kSharpAcSpecialTempEcono     0x04
#define kSharpAcSpecialFan           0x05
#define kSharpAcSpecialSwing         0x06
#define kSharpAcSpecialTimer         0xC0
#define kSharpAcSpecialTimerHalfHour 0xDE

void sendSharpRaw(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat);
uint32_t encodeSharp(const uint16_t address, const uint16_t command,
                     const uint16_t expansion, const uint16_t check,
                     const bool MSBfirst);
void sendSharp(ir_send_ctx_t *sctx, const uint16_t address, const uint16_t command,
               const uint16_t nbits, const uint16_t repeat);
bool decodeSharp(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict,
                 const bool expansion);

void sendSharpAc(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat);
bool decodeSharpAc(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

void sharpAcStateReset(SharpProtocol *Sharp_);
void sharpAcBegin(void);
void sharpAcSend(ir_send_ctx_t *sctx, SharpProtocol *Sharp_, const uint16_t repeat);
uint8_t sharpAcCalcChecksum(uint8_t state[], const uint16_t length);
bool sharpAcValidChecksum(uint8_t state[], const uint16_t length);
void sharpAcGetRaw(SharpProtocol *Sharp_, uint8_t *output);
void sharpAcSetRaw(SharpProtocol *Sharp_, const uint8_t new_code[],
                   const uint16_t length);
void sharpAcSetModel(SharpProtocol *Sharp_,
                     const sharp_ac_remote_model_t model);
sharp_ac_remote_model_t sharpAcGetModel(SharpProtocol *Sharp_, const bool raw);
void sharpAcOn(SharpProtocol *Sharp_);
void sharpAcOff(SharpProtocol *Sharp_);
void sharpAcSetPower(SharpProtocol *Sharp_, const bool on, const bool prev_on);
bool sharpAcGetPower(SharpProtocol *Sharp_);
bool sharpAcIsPowerSpecial(SharpProtocol *Sharp_);
void sharpAcSetTemp(SharpProtocol *Sharp_, const uint8_t temp, const bool save);
uint8_t sharpAcGetTemp(SharpProtocol *Sharp_);
void sharpAcSetFan(SharpProtocol *Sharp_, const uint8_t speed, const bool save);
uint8_t sharpAcGetFan(SharpProtocol *Sharp_);
void sharpAcSetMode(SharpProtocol *Sharp_, const uint8_t mode, const bool save);
uint8_t sharpAcGetMode(SharpProtocol *Sharp_);
void sharpAcSetSpecial(SharpProtocol *Sharp_, const uint8_t mode);
uint8_t sharpAcGetSpecial(SharpProtocol *Sharp_);
bool sharpAcGetTurbo(SharpProtocol *Sharp_);
void sharpAcSetTurbo(SharpProtocol *Sharp_, const bool on);
bool sharpAcGetSwingToggle(SharpProtocol *Sharp_);
void sharpAcSetSwingToggle(SharpProtocol *Sharp_, const bool on);
uint8_t sharpAcGetSwingV(SharpProtocol *Sharp_);
void sharpAcSetSwingV(SharpProtocol *Sharp_, const uint8_t position,
                      const bool force);
bool sharpAcGetIon(SharpProtocol *Sharp_);
void sharpAcSetIon(SharpProtocol *Sharp_, const bool on);
bool sharpAcGetEconoToggle(SharpProtocol *Sharp_);
void sharpAcSetEconoToggle(SharpProtocol *Sharp_, const bool on);
bool sharpAcGetLightToggle(SharpProtocol *Sharp_);
void sharpAcSetLightToggle(SharpProtocol *Sharp_, const bool on);
uint16_t sharpAcGetTimerTime(SharpProtocol *Sharp_);
bool sharpAcGetTimerEnabled(SharpProtocol *Sharp_);
bool sharpAcGetTimerType(SharpProtocol *Sharp_);
void sharpAcSetTimer(SharpProtocol *Sharp_, bool enable, bool timer_type,
                     uint16_t mins);
bool sharpAcGetClean(SharpProtocol *Sharp_);
void sharpAcSetClean(SharpProtocol *Sharp_, const bool on);
uint8_t sharpAcConvertMode(const opmode_t mode);
uint8_t sharpAcConvertFan(const fanspeed_t speed,
                          const sharp_ac_remote_model_t model);
uint8_t sharpAcConvertSwingV(const swingv_t position);
opmode_t sharpAcToCommonMode(SharpProtocol *Sharp_, const uint8_t mode);
fanspeed_t sharpAcToCommonFanSpeed(SharpProtocol *Sharp_, const uint8_t speed);
swingv_t sharpAcToCommonSwingV(const uint8_t pos, const opmode_t mode);
state_t sharpAcToCommon(SharpProtocol *Sharp_);
void sharpAcToString(SharpProtocol *Sharp_, char *buf, size_t cap);

#endif
