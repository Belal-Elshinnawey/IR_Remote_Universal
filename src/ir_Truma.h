// Copyright 2021 David Conran (crankyoldgit)
#ifndef IR_TRUMA_H_
#define IR_TRUMA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint64_t raw;
    struct {

      uint8_t          :8;

      uint8_t Mode     :2;
      uint8_t PowerOff :1;
      uint8_t Fan      :3;
      uint8_t          :2;

      uint8_t Temp     :5;
      uint8_t          :3;

      uint8_t          :8;

      uint8_t          :8;

      uint8_t          :8;

      uint8_t Sum      :8;
    };
  };

  uint8_t lastfan;
  uint8_t lastmode;
} TrumaProtocol;

#define kTrumaDefaultState 0x50FFFFFFE6E781ULL
#define kTrumaChecksumInit 5

#define kTrumaAuto      0
#define kTrumaCool      2
#define kTrumaFan       3

#define kTrumaFanQuiet  3
#define kTrumaFanHigh   4
#define kTrumaFanMed    5
#define kTrumaFanLow    6

#define kTrumaTempOffset 10
#define kTrumaMinTemp    16
#define kTrumaMaxTemp    31

void sendTruma(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
               const uint16_t repeat);
bool decodeTruma(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);

void trumaAcStateReset(TrumaProtocol *Truma_);
void trumaAcBegin(void);
void trumaAcSend(ir_send_ctx_t *sctx, TrumaProtocol *Truma_, const uint16_t repeat);
uint8_t trumaAcCalcChecksum(const uint64_t state);
bool trumaAcValidChecksum(const uint64_t state);
uint64_t trumaAcGetRaw(TrumaProtocol *Truma_);
void trumaAcSetRaw(TrumaProtocol *Truma_, const uint64_t state);
void trumaAcOn(TrumaProtocol *Truma_);
void trumaAcOff(TrumaProtocol *Truma_);
void trumaAcSetPower(TrumaProtocol *Truma_, const bool on);
bool trumaAcGetPower(TrumaProtocol *Truma_);
void trumaAcSetTemp(TrumaProtocol *Truma_, const uint8_t celsius);
uint8_t trumaAcGetTemp(TrumaProtocol *Truma_);
void trumaAcSetFan(TrumaProtocol *Truma_, const uint8_t speed);
uint8_t trumaAcGetFan(TrumaProtocol *Truma_);
void trumaAcSetMode(TrumaProtocol *Truma_, const uint8_t mode);
uint8_t trumaAcGetMode(TrumaProtocol *Truma_);
void trumaAcSetQuiet(TrumaProtocol *Truma_, const bool on);
bool trumaAcGetQuiet(TrumaProtocol *Truma_);
uint8_t trumaAcConvertMode(const opmode_t mode);
uint8_t trumaAcConvertFan(const fanspeed_t speed);
opmode_t trumaAcToCommonMode(const uint8_t mode);
fanspeed_t trumaAcToCommonFanSpeed(const uint8_t speed);
state_t trumaAcToCommon(TrumaProtocol *Truma_);
void trumaAcToString(TrumaProtocol *Truma_, char *buf, size_t cap);

#endif
