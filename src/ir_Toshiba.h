// Copyright 2017 David Conran
#ifndef IR_TOSHIBA_H_
#define IR_TOSHIBA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t raw[kToshibaACStateLengthLong];
    struct {

      uint8_t           :8;

      uint8_t           :8;

      uint8_t Length    :8;

      uint8_t           :8;

      uint8_t           :3;
      uint8_t LongMsg   :1;
      uint8_t           :1;
      uint8_t ShortMsg  :1;
      uint8_t           :2;

      uint8_t Swing     :3;
      uint8_t           :1;
      uint8_t Temp      :4;

      uint8_t Mode      :3;
      uint8_t           :2;
      uint8_t Fan       :3;

      uint8_t           :4;
      uint8_t Filter    :1;
      uint8_t           :3;

      uint8_t EcoTurbo  :8;
    };
  };

  uint8_t backup[kToshibaACStateLengthLong];
  uint8_t prev_mode;
  bool    send_swing;
  uint8_t swing_mode;
} ToshibaProtocol;

#define kToshibaAcLengthByte     2
#define kToshibaAcMinLength      6
#define kToshibaAcInvertedLength 4

#define kToshibaAcSwingStep    0
#define kToshibaAcSwingOn      1
#define kToshibaAcSwingOff     2
#define kToshibaAcSwingToggle  4

#define kToshibaAcMinTemp 17
#define kToshibaAcMaxTemp 30

#define kToshibaAcAuto 0
#define kToshibaAcCool 1
#define kToshibaAcDry  2
#define kToshibaAcHeat 3
#define kToshibaAcFan  4
#define kToshibaAcOff  7

#define kToshibaAcFanAuto 0
#define kToshibaAcFanMin  1
#define kToshibaAcFanMed  3
#define kToshibaAcFanMax  5

#define kToshibaAcTurboOn 1
#define kToshibaAcEconoOn 3

void sendToshibaAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat);
bool decodeToshibaAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);

void toshibaAcStateReset(ToshibaProtocol *Toshiba_);
void toshibaAcBegin(void);
void toshibaAcSend(ir_send_ctx_t *sctx, ToshibaProtocol *Toshiba_, const uint16_t repeat);
void toshibaAcGetRaw(ToshibaProtocol *Toshiba_, uint8_t *output);
void toshibaAcSetRaw(ToshibaProtocol *Toshiba_, const uint8_t newState[],
                     const uint16_t length);
uint16_t toshibaAcGetInternalStateLength(const uint8_t state[],
                                         const uint16_t size);
uint16_t toshibaAcGetStateLength(ToshibaProtocol *Toshiba_);
uint8_t toshibaAcCalcChecksum(const uint8_t state[], const uint16_t length);
bool toshibaAcValidChecksum(const uint8_t state[], const uint16_t length);
void toshibaAcOn(ToshibaProtocol *Toshiba_);
void toshibaAcOff(ToshibaProtocol *Toshiba_);
void toshibaAcSetPower(ToshibaProtocol *Toshiba_, const bool on);
bool toshibaAcGetPower(ToshibaProtocol *Toshiba_);
void toshibaAcSetTemp(ToshibaProtocol *Toshiba_, const uint8_t degrees);
uint8_t toshibaAcGetTemp(ToshibaProtocol *Toshiba_);
void toshibaAcSetFan(ToshibaProtocol *Toshiba_, const uint8_t speed);
uint8_t toshibaAcGetFan(ToshibaProtocol *Toshiba_);
void toshibaAcSetTurbo(ToshibaProtocol *Toshiba_, const bool on);
bool toshibaAcGetTurbo(ToshibaProtocol *Toshiba_);
void toshibaAcSetEcono(ToshibaProtocol *Toshiba_, const bool on);
bool toshibaAcGetEcono(ToshibaProtocol *Toshiba_);
void toshibaAcSetFilter(ToshibaProtocol *Toshiba_, const bool on);
bool toshibaAcGetFilter(ToshibaProtocol *Toshiba_);
uint8_t toshibaAcGetMode(ToshibaProtocol *Toshiba_, const bool raw);
void toshibaAcSetMode(ToshibaProtocol *Toshiba_, const uint8_t mode);
uint8_t toshibaAcGetSwing(ToshibaProtocol *Toshiba_, const bool raw);
void toshibaAcSetSwing(ToshibaProtocol *Toshiba_, const uint8_t setting);
uint8_t toshibaAcConvertMode(const opmode_t mode);
uint8_t toshibaAcConvertFan(const fanspeed_t speed);
opmode_t toshibaAcToCommonMode(const uint8_t mode);
fanspeed_t toshibaAcToCommonFanSpeed(const uint8_t speed);
state_t toshibaAcToCommon(ToshibaProtocol *Toshiba_, const state_t *prev);
void toshibaAcToString(ToshibaProtocol *Toshiba_, char *buf, size_t cap);

#endif
