// Copyright 2018 David Conran
#ifndef IR_WHIRLPOOL_H_
#define IR_WHIRLPOOL_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t raw[21];
    struct {

      uint8_t pad0[2];

      uint8_t Fan     :2;
      uint8_t Power   :1;
      uint8_t Sleep   :1;
      uint8_t         :3;
      uint8_t Swing1  :1;

      uint8_t Mode  :3;
      uint8_t       :1;
      uint8_t Temp  :4;

      uint8_t       :8;

      uint8_t         :4;
      uint8_t Super1  :1;
      uint8_t         :2;
      uint8_t Super2  :1;

      uint8_t ClockHours  :5;
      uint8_t LightOff    :1;
      uint8_t             :2;

      uint8_t ClockMins       :6;
      uint8_t                 :1;
      uint8_t OffTimerEnabled :1;

      uint8_t OffHours  :5;
      uint8_t           :1;
      uint8_t Swing2    :1;
      uint8_t           :1;

      uint8_t OffMins         :6;
      uint8_t                 :1;
      uint8_t OnTimerEnabled  :1;

      uint8_t OnHours :5;
      uint8_t         :3;

      uint8_t OnMins  :6;
      uint8_t         :2;

      uint8_t       :8;

      uint8_t Sum1  :8;

      uint8_t       :8;

      uint8_t Cmd   :8;

      uint8_t pad1[2];

      uint8_t       :3;
      uint8_t J191  :1;
      uint8_t       :4;

      uint8_t       :8;

      uint8_t Sum2  :8;
    };
  };

  uint8_t desiredtemp;
} WhirlpoolProtocol;

#define kWhirlpoolAcChecksumByte1 13
#define kWhirlpoolAcChecksumByte2 (kWhirlpoolAcStateLength - 1)
#define kWhirlpoolAcHeat       0
#define kWhirlpoolAcAuto       1
#define kWhirlpoolAcCool       2
#define kWhirlpoolAcDry        3
#define kWhirlpoolAcFan        4
#define kWhirlpoolAcFanAuto    0
#define kWhirlpoolAcFanHigh    1
#define kWhirlpoolAcFanMedium  2
#define kWhirlpoolAcFanLow     3
#define kWhirlpoolAcMinTemp    18
#define kWhirlpoolAcMaxTemp    32
#define kWhirlpoolAcAutoTemp   23
#define kWhirlpoolAcCommandLight    0x00
#define kWhirlpoolAcCommandPower    0x01
#define kWhirlpoolAcCommandTemp     0x02
#define kWhirlpoolAcCommandSleep    0x03
#define kWhirlpoolAcCommandSuper    0x04
#define kWhirlpoolAcCommandOnTimer  0x05
#define kWhirlpoolAcCommandMode     0x06
#define kWhirlpoolAcCommandSwing    0x07
#define kWhirlpoolAcCommandIFeel    0x0D
#define kWhirlpoolAcCommandFanSpeed 0x11
#define kWhirlpoolAcCommand6thSense 0x17
#define kWhirlpoolAcCommandOffTimer 0x1D

void sendWhirlpoolAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                     const uint16_t repeat);
bool decodeWhirlpoolAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);

void whirlpoolAcStateReset(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcBegin(void);
void whirlpoolAcSend(ir_send_ctx_t *sctx, WhirlpoolProtocol *Whirlpool_, const uint16_t repeat,
                     const bool calcchecksum);
void whirlpoolAcGetRaw(WhirlpoolProtocol *Whirlpool_,
                       const bool calcchecksum, uint8_t *output);
void whirlpoolAcSetRaw(WhirlpoolProtocol *Whirlpool_,
                       const uint8_t new_code[], const uint16_t length);
bool whirlpoolAcValidChecksum(const uint8_t state[], const uint16_t length);
void whirlpoolAcSetPowerToggle(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcGetPowerToggle(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetSleep(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcGetSleep(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetSuper(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcGetSuper(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetTemp(WhirlpoolProtocol *Whirlpool_, const uint8_t temp);
uint8_t whirlpoolAcGetTemp(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetFan(WhirlpoolProtocol *Whirlpool_, const uint8_t speed);
uint8_t whirlpoolAcGetFan(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetMode(WhirlpoolProtocol *Whirlpool_, const uint8_t mode);
uint8_t whirlpoolAcGetMode(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetSwing(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcGetSwing(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetLight(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcGetLight(WhirlpoolProtocol *Whirlpool_);
uint16_t whirlpoolAcGetClock(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetClock(WhirlpoolProtocol *Whirlpool_,
                         const uint16_t minspastmidnight);
uint16_t whirlpoolAcGetOnTimer(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetOnTimer(WhirlpoolProtocol *Whirlpool_,
                           const uint16_t minspastmidnight);
void whirlpoolAcEnableOnTimer(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcIsOnTimerEnabled(WhirlpoolProtocol *Whirlpool_);
uint16_t whirlpoolAcGetOffTimer(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetOffTimer(WhirlpoolProtocol *Whirlpool_,
                            const uint16_t minspastmidnight);
void whirlpoolAcEnableOffTimer(WhirlpoolProtocol *Whirlpool_, const bool on);
bool whirlpoolAcIsOffTimerEnabled(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetCommand(WhirlpoolProtocol *Whirlpool_, const uint8_t code);
uint8_t whirlpoolAcGetCommand(WhirlpoolProtocol *Whirlpool_);
whirlpool_ac_remote_model_t whirlpoolAcGetModel(WhirlpoolProtocol *Whirlpool_);
void whirlpoolAcSetModel(WhirlpoolProtocol *Whirlpool_,
                         const whirlpool_ac_remote_model_t model);
uint8_t whirlpoolAcConvertMode(const opmode_t mode);
uint8_t whirlpoolAcConvertFan(const fanspeed_t speed);
opmode_t whirlpoolAcToCommonMode(const uint8_t mode);
fanspeed_t whirlpoolAcToCommonFanSpeed(const uint8_t speed);
state_t whirlpoolAcToCommon(WhirlpoolProtocol *Whirlpool_,
                            const state_t *prev);
void whirlpoolAcToString(WhirlpoolProtocol *Whirlpool_, char *buf, size_t cap);

#endif
