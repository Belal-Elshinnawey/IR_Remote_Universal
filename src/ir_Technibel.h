// Copyright 2020 Quentin Briollant
#ifndef IR_TECHNIBEL_H_
#define IR_TECHNIBEL_H_

#include <stdint.h>
#include <stdbool.h>
#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"

typedef struct {
  union {
    uint64_t raw;
    struct {
      uint8_t Sum         :8;
      uint8_t Footer      :8;
      uint8_t TimerHours  :5;
      uint8_t             :3;
      uint8_t Temp        :7;
      uint8_t             :1;
      uint8_t Fan         :3;
      uint8_t             :1;
      uint8_t Sleep       :1;
      uint8_t Swing       :1;
      uint8_t UseFah      :1;
      uint8_t TimerEnable :1;
      uint8_t Mode        :4;
      uint8_t FanChange   :1;
      uint8_t TempChange  :1;
      uint8_t TimerChange :1;
      uint8_t Power       :1;
      uint8_t Header      :8;
    };
  };

  uint8_t saved_temp;
  uint8_t saved_temp_units;
} TechnibelProtocol;

#define kTechnibelAcTimerMax   24

#define kTechnibelAcTempMinC   16
#define kTechnibelAcTempMaxC   31
#define kTechnibelAcTempMinF   61
#define kTechnibelAcTempMaxF   88

#define kTechnibelAcFanSize    4
#define kTechnibelAcFanLow     0b0001
#define kTechnibelAcFanMedium  0b0010
#define kTechnibelAcFanHigh    0b0100

#define kTechnibelAcCool       0b0001
#define kTechnibelAcDry        0b0010
#define kTechnibelAcFan        0b0100
#define kTechnibelAcHeat       0b1000

#define kTechnibelAcHeader     0b00011000

#define kTechnibelAcResetState 0x180101140000EAULL

void sendTechnibelAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);

bool decodeTechnibelAc(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);

void technibelAcBegin(void);
void technibelAcStateReset(TechnibelProtocol *Technibel_);
void technibelAcSend(ir_send_ctx_t *sctx, TechnibelProtocol *Technibel_, const uint16_t repeat);
uint8_t technibelAcCalcChecksum(const uint64_t state);
bool technibelAcValidChecksum(const uint64_t state);
void technibelAcChecksum(TechnibelProtocol *Technibel_);

void technibelAcSetPower(TechnibelProtocol *Technibel_, const bool on);
bool technibelAcGetPower(TechnibelProtocol *Technibel_);
void technibelAcOn(TechnibelProtocol *Technibel_);
void technibelAcOff(TechnibelProtocol *Technibel_);

void technibelAcSetTempUnit(TechnibelProtocol *Technibel_, const bool fahrenheit);
bool technibelAcGetTempUnit(TechnibelProtocol *Technibel_);
void technibelAcSetTemp(TechnibelProtocol *Technibel_, const uint8_t degrees,
                        const bool fahrenheit);
uint8_t technibelAcGetTemp(TechnibelProtocol *Technibel_);

void technibelAcSetFan(TechnibelProtocol *Technibel_, const uint8_t speed);
uint8_t technibelAcGetFan(TechnibelProtocol *Technibel_);
uint8_t technibelAcConvertFan(const fanspeed_t speed);
fanspeed_t technibelAcToCommonFanSpeed(const uint8_t speed);

void technibelAcSetMode(TechnibelProtocol *Technibel_, const uint8_t mode);
uint8_t technibelAcGetMode(TechnibelProtocol *Technibel_);
uint8_t technibelAcConvertMode(const opmode_t mode);
opmode_t technibelAcToCommonMode(const uint8_t mode);

void technibelAcSetSwing(TechnibelProtocol *Technibel_, const bool on);
bool technibelAcGetSwing(TechnibelProtocol *Technibel_);
bool technibelAcConvertSwing(const swingv_t swing);
swingv_t technibelAcToCommonSwing(const bool swing);

void technibelAcSetSleep(TechnibelProtocol *Technibel_, const bool on);
bool technibelAcGetSleep(TechnibelProtocol *Technibel_);

void technibelAcSetTimerEnabled(TechnibelProtocol *Technibel_, const bool on);
bool technibelAcGetTimerEnabled(TechnibelProtocol *Technibel_);
void technibelAcSetTimer(TechnibelProtocol *Technibel_, const uint16_t nr_of_mins);
uint16_t technibelAcGetTimer(TechnibelProtocol *Technibel_);

uint64_t technibelAcGetRaw(TechnibelProtocol *Technibel_);
void technibelAcSetRaw(TechnibelProtocol *Technibel_, const uint64_t state);

state_t technibelAcToCommon(TechnibelProtocol *Technibel_);
void technibelAcToString(TechnibelProtocol *Technibel_, char *buf, size_t cap);

#endif
