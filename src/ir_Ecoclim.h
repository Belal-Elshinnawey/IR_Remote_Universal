// Copyright 2021 David Conran
// Supports:
//   Brand: EcoClim,  Model: HYSFR-P348 remote
//   Brand: EcoClim,  Model: ZC200DPO A/C

#ifndef IR_ECOCLIM_H_
#define IR_ECOCLIM_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

#define kEcoclimAuto       0b000
#define kEcoclimCool       0b001
#define kEcoclimDry        0b010
#define kEcoclimRecycle    0b011
#define kEcoclimFan        0b100
#define kEcoclimHeat       0b101
#define kEcoclimSleep      0b111
#define kEcoclimFanMin     0b00
#define kEcoclimFanMed     0b01
#define kEcoclimFanMax     0b10
#define kEcoclimFanAuto    0b11
#define kEcoclimDipMaster  0b0000
#define kEcoclimDipSlave   0b0111
#define kEcoclimTempMin    5
#define kEcoclimTempMax    (kEcoclimTempMin + 31)
#define kEcoclimTimerDisable  (0x1F * 60 + 7 * 10)
#define kEcoclimDefaultState  0x11063000FFFF02ULL

typedef union {
  uint64_t raw;
  struct {
    uint64_t            :3;
    uint64_t            :1;
    uint64_t DipConfig  :4;
    uint64_t OffTenMins :3;
    uint64_t OffHours   :5;
    uint64_t OnTenMins  :3;
    uint64_t OnHours    :5;
    uint64_t Clock      :11;
    uint64_t            :1;
    uint64_t Fan        :2;
    uint64_t Power      :1;
    uint64_t Clear      :1;
    uint64_t Temp       :5;
    uint64_t Mode       :3;
    uint64_t SensorTemp :5;
    uint64_t            :3;
  };
} EcoclimProtocol;

void sendEcoclim(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat);
bool decodeEcoclim(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

void IREcoclimAc(ir_send_ctx_t *sctx, EcoclimProtocol *Ecoclim_, const uint16_t pin,
                 const bool inverted, const bool use_modulation);
void ecoclimAcStateReset(EcoclimProtocol *Ecoclim_);
void ecoclimAcSend(ir_send_ctx_t *sctx, EcoclimProtocol *Ecoclim_, const uint16_t repeat);
void ecoclimAcBegin(void);
void ecoclimAcOn(EcoclimProtocol *Ecoclim_);
void ecoclimAcOff(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetPower(EcoclimProtocol *Ecoclim_, const bool on);
bool ecoclimAcGetPower(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetTemp(EcoclimProtocol *Ecoclim_, const uint8_t celsius);
uint8_t ecoclimAcGetTemp(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetSensorTemp(EcoclimProtocol *Ecoclim_, const uint8_t celsius);
uint8_t ecoclimAcGetSensorTemp(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetFan(EcoclimProtocol *Ecoclim_, const uint8_t speed);
uint8_t ecoclimAcGetFan(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetMode(EcoclimProtocol *Ecoclim_, const uint8_t mode);
uint8_t ecoclimAcGetMode(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetClock(EcoclimProtocol *Ecoclim_, const uint16_t nr_of_mins);
uint16_t ecoclimAcGetClock(EcoclimProtocol *Ecoclim_);
uint64_t ecoclimAcGetRaw(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetRaw(EcoclimProtocol *Ecoclim_, const uint64_t new_code);
void ecoclimAcSetType(EcoclimProtocol *Ecoclim_, const uint8_t code);
uint8_t ecoclimAcGetType(EcoclimProtocol *Ecoclim_);
uint8_t ecoclimAcConvertMode(const opmode_t mode);
uint8_t ecoclimAcConvertFan(const fanspeed_t speed);
opmode_t ecoclimAcToCommonMode(const uint8_t mode);
fanspeed_t ecoclimAcToCommonFanSpeed(const uint8_t speed);
state_t ecoclimAcToCommon(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetOnTimer(EcoclimProtocol *Ecoclim_, const uint16_t nr_of_mins);
uint16_t ecoclimAcGetOnTimer(EcoclimProtocol *Ecoclim_);
bool ecoclimAcIsOnTimerEnabled(EcoclimProtocol *Ecoclim_);
void ecoclimAcDisableOnTimer(EcoclimProtocol *Ecoclim_);
void ecoclimAcSetOffTimer(EcoclimProtocol *Ecoclim_, const uint16_t nr_of_mins);
uint16_t ecoclimAcGetOffTimer(EcoclimProtocol *Ecoclim_);
bool ecoclimAcIsOffTimerEnabled(EcoclimProtocol *Ecoclim_);
void ecoclimAcDisableOffTimer(EcoclimProtocol *Ecoclim_);
void ecoclimAcToString(EcoclimProtocol *Ecoclim_, char *buf, size_t cap);

#endif
