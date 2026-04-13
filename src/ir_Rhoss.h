// Copyright 2021 Tom Rosenback
// Supports:
//   Brand: Rhoss, Model: Idrowall MPCV 20-30-35-40

#ifndef IR_RHOSS_H_
#define IR_RHOSS_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t remote_state[12];
  struct {

    uint8_t       :8;

    uint8_t Temp  :4;
    uint8_t       :4;

    uint8_t       :8;

    uint8_t       :8;

    uint8_t Fan   :2;
    uint8_t       :2;
    uint8_t Mode  :4;

    uint8_t Swing :1;
    uint8_t       :5;
    uint8_t Power :2;

    uint8_t       :8;

    uint8_t       :8;

    uint8_t       :8;

    uint8_t       :8;

    uint8_t       :8;

    uint8_t Sum   :8;
  };
} RhossProtocol;

#define kRhossFanAuto   0x0
#define kRhossFanMin    0x1
#define kRhossFanMed    0x2
#define kRhossFanMax    0x3

#define kRhossModeHeat  0x1
#define kRhossModeCool  0x2
#define kRhossModeDry   0x3
#define kRhossModeFan   0x4
#define kRhossModeAuto  0x5

#define kRhossTempMin   16
#define kRhossTempMax   30

#define kRhossPowerOn   0x2
#define kRhossPowerOff  0x1

#define kRhossSwingOn   0x1
#define kRhossSwingOff  0x0

#define kRhossDefaultFan   kRhossFanAuto
#define kRhossDefaultMode  kRhossModeCool
#define kRhossDefaultTemp  21
#define kRhossDefaultPower false
#define kRhossDefaultSwing false

void sendRhoss(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
               const uint16_t repeat);
bool decodeRhoss(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);

void rhossAcStateReset(RhossProtocol *Rhoss_);
void rhossAcSend(ir_send_ctx_t *sctx, RhossProtocol *Rhoss_, const uint16_t repeat);
void rhossAcBegin(void);
uint8_t rhossAcCalcChecksum(const uint8_t state[], const uint16_t length);
bool rhossAcValidChecksum(const uint8_t state[], const uint16_t length);
void rhossAcSetPower(RhossProtocol *Rhoss_, const bool state);
bool rhossAcGetPower(RhossProtocol *Rhoss_);
void rhossAcOn(RhossProtocol *Rhoss_);
void rhossAcOff(RhossProtocol *Rhoss_);
void rhossAcSetTemp(RhossProtocol *Rhoss_, const uint8_t temp);
uint8_t rhossAcGetTemp(RhossProtocol *Rhoss_);
void rhossAcSetFan(RhossProtocol *Rhoss_, const uint8_t speed);
uint8_t rhossAcGetFan(RhossProtocol *Rhoss_);
void rhossAcSetSwing(RhossProtocol *Rhoss_, const bool state);
uint8_t rhossAcGetSwing(RhossProtocol *Rhoss_);
void rhossAcSetMode(RhossProtocol *Rhoss_, const uint8_t mode);
uint8_t rhossAcGetMode(RhossProtocol *Rhoss_);
void rhossAcGetRaw(RhossProtocol *Rhoss_, uint8_t *output);
void rhossAcSetRaw(RhossProtocol *Rhoss_, const uint8_t state[]);
uint8_t rhossAcConvertMode(const opmode_t mode);
uint8_t rhossAcConvertFan(const fanspeed_t speed);
opmode_t rhossAcToCommonMode(const uint8_t mode);
fanspeed_t rhossAcToCommonFanSpeed(const uint8_t speed);
state_t rhossAcToCommon(RhossProtocol *Rhoss_);
void rhossAcToString(RhossProtocol *Rhoss_, char *buf, size_t cap);

#endif
