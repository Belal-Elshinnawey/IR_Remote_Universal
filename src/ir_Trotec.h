// Copyright 2017 stufisher
// Copyright 2019 crankyoldgit
#ifndef IR_TROTEC_H_
#define IR_TROTEC_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kTrotecStateLength];
  struct {

    uint8_t Intro1:8;

    uint8_t Intro2:8;

    uint8_t Mode  :2;
    uint8_t       :1;
    uint8_t Power :1;
    uint8_t Fan   :2;
    uint8_t       :2;

    uint8_t Temp  :4;
    uint8_t       :3;
    uint8_t Sleep :1;

    uint8_t       :8;

    uint8_t       :6;
    uint8_t Timer :1;
    uint8_t       :1;

    uint8_t Hours :8;

    uint8_t       :8;

    uint8_t Sum   :8;
  };
} TrotecProtocol;

typedef union {
  uint8_t raw[kTrotecStateLength];
  struct {

    uint8_t Intro    :8;

    uint8_t SwingV   :1;
    uint8_t Power    :1;
    uint8_t          :1;
    uint8_t TimerSet :1;
    uint8_t TempC    :4;

    uint8_t TimerHrs :4;
    uint8_t          :4;

    uint8_t TempF    :5;
    uint8_t          :3;

    uint8_t          :8;

    uint8_t          :8;

    uint8_t Mode     :2;
    uint8_t          :2;
    uint8_t Fan      :2;
    uint8_t          :2;

    uint8_t          :7;
    uint8_t Celsius  :1;

    uint8_t Sum      :8;
  };
} Trotec3550Protocol;

#define kTrotecIntro1   0x12
#define kTrotecIntro2   0x34

#define kTrotecAuto     0
#define kTrotecCool     1
#define kTrotecDry      2
#define kTrotecFan      3

#define kTrotecFanLow   1
#define kTrotecFanMed   2
#define kTrotecFanHigh  3

#define kTrotecMinTemp  18
#define kTrotecDefTemp  25
#define kTrotecMaxTemp  32

#define kTrotecMaxTimer 23

#define kTrotec3550MinTempC   16
#define kTrotec3550MaxTempC   30
#define kTrotec3550MinTempF   59
#define kTrotec3550MaxTempF   86

#define kTrotec3550TimerMax   (8 * 60)

void sendTrotec(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat);
bool decodeTrotec(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);
void sendTrotec3550(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
bool decodeTrotec3550(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);

void IRTrotecESP(ir_send_ctx_t *sctx, TrotecProtocol *Trotec_, const uint16_t pin,
                 const bool inverted, const bool use_modulation);
void trotecStateReset(TrotecProtocol *Trotec_);
void trotecBegin(void);
void trotecSend(ir_send_ctx_t *sctx, TrotecProtocol *Trotec_, const uint16_t repeat);
void trotecOn(TrotecProtocol *Trotec_);
void trotecOff(TrotecProtocol *Trotec_);
void trotecSetPower(TrotecProtocol *Trotec_, const bool on);
bool trotecGetPower(TrotecProtocol *Trotec_);
void trotecSetTemp(TrotecProtocol *Trotec_, const uint8_t celsius);
uint8_t trotecGetTemp(TrotecProtocol *Trotec_);
void trotecSetSpeed(TrotecProtocol *Trotec_, const uint8_t fan);
uint8_t trotecGetSpeed(TrotecProtocol *Trotec_);
void trotecSetFan(TrotecProtocol *Trotec_, const uint8_t fan);
uint8_t trotecGetFan(TrotecProtocol *Trotec_);
uint8_t trotecGetMode(TrotecProtocol *Trotec_);
void trotecSetMode(TrotecProtocol *Trotec_, const uint8_t mode);
bool trotecGetSleep(TrotecProtocol *Trotec_);
void trotecSetSleep(TrotecProtocol *Trotec_, const bool on);
uint8_t trotecGetTimer(TrotecProtocol *Trotec_);
void trotecSetTimer(TrotecProtocol *Trotec_, const uint8_t timer);
void trotecGetRaw(TrotecProtocol *Trotec_, uint8_t *output);
void trotecSetRaw(TrotecProtocol *Trotec_, const uint8_t *state);
bool trotecValidChecksum(const uint8_t *state, const uint16_t length);
uint8_t trotecCalcChecksum(const uint8_t *state, const uint16_t length);
uint8_t trotecConvertMode(const opmode_t mode);
uint8_t trotecConvertFan(const fanspeed_t speed);
opmode_t trotecToCommonMode(const uint8_t mode);
fanspeed_t trotecToCommonFanSpeed(const uint8_t speed);
state_t trotecToCommon(TrotecProtocol *Trotec_);
void trotecToString(TrotecProtocol *Trotec_, char *buf, size_t cap);

void IRTrotec3550(ir_send_ctx_t *sctx, Trotec3550Protocol *Trotec3550_, const uint16_t pin,
                  const bool inverted, const bool use_modulation);
void trotec3550StateReset(Trotec3550Protocol *Trotec3550_);
void trotec3550Begin(void);
void trotec3550Send(ir_send_ctx_t *sctx, Trotec3550Protocol *Trotec3550_, const uint16_t repeat);
void trotec3550On(Trotec3550Protocol *Trotec3550_);
void trotec3550Off(Trotec3550Protocol *Trotec3550_);
void trotec3550SetPower(Trotec3550Protocol *Trotec3550_, const bool on);
bool trotec3550GetPower(Trotec3550Protocol *Trotec3550_);
void trotec3550SetTemp(Trotec3550Protocol *Trotec3550_, const uint8_t degrees,
                       const bool celsius);
uint8_t trotec3550GetTemp(Trotec3550Protocol *Trotec3550_);
void trotec3550SetTempUnit(Trotec3550Protocol *Trotec3550_, const bool celsius);
bool trotec3550GetTempUnit(Trotec3550Protocol *Trotec3550_);
void trotec3550SetFan(Trotec3550Protocol *Trotec3550_, const uint8_t fan);
uint8_t trotec3550GetFan(Trotec3550Protocol *Trotec3550_);
uint8_t trotec3550GetMode(Trotec3550Protocol *Trotec3550_);
void trotec3550SetMode(Trotec3550Protocol *Trotec3550_, const uint8_t mode);
bool trotec3550GetSwingV(Trotec3550Protocol *Trotec3550_);
void trotec3550SetSwingV(Trotec3550Protocol *Trotec3550_, const bool on);
uint16_t trotec3550GetTimer(Trotec3550Protocol *Trotec3550_);
void trotec3550SetTimer(Trotec3550Protocol *Trotec3550_, const uint16_t mins);
void trotec3550GetRaw(Trotec3550Protocol *Trotec3550_, uint8_t *output);
void trotec3550SetRaw(Trotec3550Protocol *Trotec3550_, const uint8_t *state);
bool trotec3550ValidChecksum(const uint8_t *state, const uint16_t length);
uint8_t trotec3550CalcChecksum(const uint8_t *state, const uint16_t length);
uint8_t trotec3550ConvertMode(const opmode_t mode);
uint8_t trotec3550ConvertFan(const fanspeed_t speed);
opmode_t trotec3550ToCommonMode(const uint8_t mode);
fanspeed_t trotec3550ToCommonFanSpeed(const uint8_t speed);
state_t trotec3550ToCommon(Trotec3550Protocol *Trotec3550_);
void trotec3550ToString(Trotec3550Protocol *Trotec3550_, char *buf, size_t cap);

#endif
