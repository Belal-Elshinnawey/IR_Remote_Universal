// Copyright 2019 ribeirodanielf
// Copyright 2019 David Conran
// Supports:
//   Brand: Goodweather,  Model: ZH/JT-03 remote

#ifndef IR_GOODWEATHER_H_
#define IR_GOODWEATHER_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint64_t raw;
  struct {

    uint64_t        :8;

    uint64_t Light  :1;
    uint64_t        :2;
    uint64_t Turbo  :1;
    uint64_t        :4;

    uint64_t Command :4;
    uint64_t         :4;

    uint64_t Sleep   :1;
    uint64_t Power   :1;
    uint64_t Swing   :2;
    uint64_t AirFlow :1;
    uint64_t Fan     :2;
    uint64_t         :1;

    uint64_t Temp    :4;
    uint64_t         :1;
    uint64_t Mode    :3;
  };
} GoodweatherProtocol;

#define kGoodweatherAuto      0x0
#define kGoodweatherCool      0x1
#define kGoodweatherDry       0x2
#define kGoodweatherFan       0x3
#define kGoodweatherHeat      0x4

#define kGoodweatherSwingFast 0x0
#define kGoodweatherSwingSlow 0x1
#define kGoodweatherSwingOff  0x2

#define kGoodweatherFanAuto   0x0
#define kGoodweatherFanHigh   0x1
#define kGoodweatherFanMed    0x2
#define kGoodweatherFanLow    0x3

#define kGoodweatherTempMin   16
#define kGoodweatherTempMax   31

#define kGoodweatherCmdPower    0x00
#define kGoodweatherCmdMode     0x01
#define kGoodweatherCmdUpTemp   0x02
#define kGoodweatherCmdDownTemp 0x03
#define kGoodweatherCmdSwing    0x04
#define kGoodweatherCmdFan      0x05
#define kGoodweatherCmdTimer    0x06
#define kGoodweatherCmdAirFlow  0x07
#define kGoodweatherCmdHold     0x08
#define kGoodweatherCmdSleep    0x09
#define kGoodweatherCmdTurbo    0x0A
#define kGoodweatherCmdLight    0x0B

#define kGoodweatherStateInit   0xD50000000000ULL

void sendGoodweather(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);
bool decodeGoodweather(decode_results* results, uint16_t offset,
                       const uint16_t nbits, const bool strict);

void goodweatherAcStateReset(GoodweatherProtocol *Goodweather_);
void goodweatherAcSend(ir_send_ctx_t *sctx, GoodweatherProtocol *Goodweather_, const uint16_t repeat);
void goodweatherAcBegin(void);
void goodweatherAcOn(GoodweatherProtocol *Goodweather_);
void goodweatherAcOff(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetPower(GoodweatherProtocol *Goodweather_, const bool on);
bool goodweatherAcGetPower(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetTemp(GoodweatherProtocol *Goodweather_, const uint8_t temp);
uint8_t goodweatherAcGetTemp(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetFan(GoodweatherProtocol *Goodweather_, const uint8_t speed);
uint8_t goodweatherAcGetFan(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetMode(GoodweatherProtocol *Goodweather_, const uint8_t mode);
uint8_t goodweatherAcGetMode(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetSwing(GoodweatherProtocol *Goodweather_, const uint8_t speed);
uint8_t goodweatherAcGetSwing(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetSleep(GoodweatherProtocol *Goodweather_, const bool toggle);
bool goodweatherAcGetSleep(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetTurbo(GoodweatherProtocol *Goodweather_, const bool toggle);
bool goodweatherAcGetTurbo(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetLight(GoodweatherProtocol *Goodweather_, const bool toggle);
bool goodweatherAcGetLight(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetCommand(GoodweatherProtocol *Goodweather_, const uint8_t cmd);
uint8_t goodweatherAcGetCommand(GoodweatherProtocol *Goodweather_);
uint64_t goodweatherAcGetRaw(GoodweatherProtocol *Goodweather_);
void goodweatherAcSetRaw(GoodweatherProtocol *Goodweather_, const uint64_t state);
uint8_t goodweatherAcConvertMode(const opmode_t mode);
uint8_t goodweatherAcConvertFan(const fanspeed_t speed);
uint8_t goodweatherAcConvertSwingV(const swingv_t swingv);
opmode_t goodweatherAcToCommonMode(const uint8_t mode);
fanspeed_t goodweatherAcToCommonFanSpeed(const uint8_t speed);
state_t goodweatherAcToCommon(GoodweatherProtocol *Goodweather_);
void goodweatherAcToString(GoodweatherProtocol *Goodweather_, char *buf, size_t cap);

#endif
