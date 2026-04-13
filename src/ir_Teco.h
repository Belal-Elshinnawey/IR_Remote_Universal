// Copyright 2019 Fabien Valthier
#ifndef IR_TECO_H_
#define IR_TECO_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint64_t raw;
  struct {
    uint8_t Mode       :3;
    uint8_t Power      :1;
    uint8_t Fan        :2;
    uint8_t Swing      :1;
    uint8_t Sleep      :1;
    uint8_t Temp       :4;
    uint8_t HalfHour   :1;
    uint8_t TensHours  :2;
    uint8_t TimerOn    :1;
    uint8_t UnitHours  :4;
    uint8_t Humid      :1;
    uint8_t Light      :1;
    uint8_t            :1;
    uint8_t Save       :1;
    uint8_t            :8;
    uint8_t            :8;
  };
} TecoProtocol;

#define kTecoAuto     0
#define kTecoCool     1
#define kTecoDry      2
#define kTecoFan      3
#define kTecoHeat     4
#define kTecoFanAuto  0
#define kTecoFanLow   1
#define kTecoFanMed   2
#define kTecoFanHigh  3
#define kTecoMinTemp  16
#define kTecoMaxTemp  30

#define kTecoReset    ((uint64_t)0b01001010000000000000010000000000000)

void sendTeco(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
              const uint16_t repeat);
bool decodeTeco(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

void tecoAcStateReset(TecoProtocol *Teco_);
void tecoAcBegin(void);
void tecoAcSend(ir_send_ctx_t *sctx, TecoProtocol *Teco_, const uint16_t repeat);

void tecoAcOn(TecoProtocol *Teco_);
void tecoAcOff(TecoProtocol *Teco_);

void tecoAcSetPower(TecoProtocol *Teco_, const bool on);
bool tecoAcGetPower(TecoProtocol *Teco_);

void tecoAcSetTemp(TecoProtocol *Teco_, const uint8_t temp);
uint8_t tecoAcGetTemp(TecoProtocol *Teco_);

void tecoAcSetFan(TecoProtocol *Teco_, const uint8_t speed);
uint8_t tecoAcGetFan(TecoProtocol *Teco_);

void tecoAcSetMode(TecoProtocol *Teco_, const uint8_t mode);
uint8_t tecoAcGetMode(TecoProtocol *Teco_);

void tecoAcSetSwing(TecoProtocol *Teco_, const bool on);
bool tecoAcGetSwing(TecoProtocol *Teco_);

void tecoAcSetSleep(TecoProtocol *Teco_, const bool on);
bool tecoAcGetSleep(TecoProtocol *Teco_);

void tecoAcSetLight(TecoProtocol *Teco_, const bool on);
bool tecoAcGetLight(TecoProtocol *Teco_);

void tecoAcSetHumid(TecoProtocol *Teco_, const bool on);
bool tecoAcGetHumid(TecoProtocol *Teco_);

void tecoAcSetSave(TecoProtocol *Teco_, const bool on);
bool tecoAcGetSave(TecoProtocol *Teco_);

uint16_t tecoAcGetTimer(TecoProtocol *Teco_);
void tecoAcSetTimer(TecoProtocol *Teco_, const uint16_t nr_mins);

uint64_t tecoAcGetRaw(TecoProtocol *Teco_);
void tecoAcSetRaw(TecoProtocol *Teco_, const uint64_t new_code);

uint8_t tecoAcConvertMode(const opmode_t mode);
uint8_t tecoAcConvertFan(const fanspeed_t speed);
opmode_t tecoAcToCommonMode(const uint8_t mode);
fanspeed_t tecoAcToCommonFanSpeed(const uint8_t speed);
state_t tecoAcToCommon(TecoProtocol *Teco_);
void tecoAcToString(TecoProtocol *Teco_, char *buf, size_t cap);

#endif
