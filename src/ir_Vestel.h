// Copyright 2018 Erdem U. Altinyurt
// Copyright 2019 David Conran
#ifndef IR_VESTEL_H_
#define IR_VESTEL_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint64_t raw;
    struct {

      uint64_t Signature  :12;
      uint64_t CmdSum     :8;
      uint64_t Swing      :4;
      uint64_t TurboSleep :4;
      uint64_t            :8;
      uint64_t Temp       :4;
      uint64_t Fan        :4;
      uint64_t Mode       :3;
      uint64_t            :3;
      uint64_t Ion        :1;
      uint64_t            :1;
      uint64_t Power      :2;
      uint64_t UseCmd     :1;
    };
  };

  union {
    uint64_t time_raw;
    struct {
      uint64_t            :12;
      uint64_t TimeSum    :8;
      uint64_t OffTenMins :3;
      uint64_t OffHours   :5;
      uint64_t OnTenMins  :3;
      uint64_t OnHours    :5;
      uint64_t Hours      :5;
      uint64_t OnTimer    :1;
      uint64_t OffTimer   :1;
      uint64_t Timer      :1;
      uint64_t Minutes    :8;
    };
  };
} VestelProtocol;

#define kVestelAcHdrMark    3110
#define kVestelAcHdrSpace   9066
#define kVestelAcBitMark    520
#define kVestelAcOneSpace   1535
#define kVestelAcZeroSpace  480
#define kVestelAcTolerance  30

#define kVestelAcMinTempH   16
#define kVestelAcMinTempC   18
#define kVestelAcMaxTemp    30

#define kVestelAcAuto   0
#define kVestelAcCool   1
#define kVestelAcDry    2
#define kVestelAcFan    3
#define kVestelAcHeat   4

#define kVestelAcFanAuto     1
#define kVestelAcFanLow      5
#define kVestelAcFanMed      9
#define kVestelAcFanHigh     0xB
#define kVestelAcFanAutoCool 0xC
#define kVestelAcFanAutoHot  0xD

#define kVestelAcNormal  1
#define kVestelAcSleep   3
#define kVestelAcTurbo   7
#define kVestelAcIon     4
#define kVestelAcSwing   0xA

#define kVestelAcStateDefault     0x0F00D9001FEF201ULL
#define kVestelAcTimeStateDefault 0x201ULL

void sendVestelAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat);
bool decodeVestelAc(decode_results* results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

void vestelAcStateReset(VestelProtocol *Vestel_);
void vestelAcSend(ir_send_ctx_t *sctx, VestelProtocol *Vestel_, const uint16_t repeat);
void vestelAcBegin(void);
void vestelAcOn(VestelProtocol *Vestel_);
void vestelAcOff(VestelProtocol *Vestel_);
void vestelAcSetPower(VestelProtocol *Vestel_, const bool on);
bool vestelAcGetPower(VestelProtocol *Vestel_);
void vestelAcSetAuto(VestelProtocol *Vestel_, const int8_t autoLevel);
void vestelAcSetTimer(VestelProtocol *Vestel_, const uint16_t minutes);
uint16_t vestelAcGetTimer(VestelProtocol *Vestel_);
void vestelAcSetTime(VestelProtocol *Vestel_, const uint16_t minutes);
uint16_t vestelAcGetTime(VestelProtocol *Vestel_);
void vestelAcSetOnTimer(VestelProtocol *Vestel_, const uint16_t minutes);
uint16_t vestelAcGetOnTimer(VestelProtocol *Vestel_);
void vestelAcSetOffTimer(VestelProtocol *Vestel_, const uint16_t minutes);
uint16_t vestelAcGetOffTimer(VestelProtocol *Vestel_);
void vestelAcSetTemp(VestelProtocol *Vestel_, const uint8_t temp);
uint8_t vestelAcGetTemp(VestelProtocol *Vestel_);
void vestelAcSetFan(VestelProtocol *Vestel_, const uint8_t fan);
uint8_t vestelAcGetFan(VestelProtocol *Vestel_);
void vestelAcSetMode(VestelProtocol *Vestel_, const uint8_t mode);
uint8_t vestelAcGetMode(VestelProtocol *Vestel_);
void vestelAcSetRawBytes(VestelProtocol *Vestel_, const uint8_t* newState);
void vestelAcSetRaw(VestelProtocol *Vestel_, const uint64_t newState);
uint64_t vestelAcGetRaw(VestelProtocol *Vestel_);
bool vestelAcValidChecksum(const uint64_t state);
void vestelAcSetSwing(VestelProtocol *Vestel_, const bool on);
bool vestelAcGetSwing(VestelProtocol *Vestel_);
void vestelAcSetSleep(VestelProtocol *Vestel_, const bool on);
bool vestelAcGetSleep(VestelProtocol *Vestel_);
void vestelAcSetTurbo(VestelProtocol *Vestel_, const bool on);
bool vestelAcGetTurbo(VestelProtocol *Vestel_);
void vestelAcSetIon(VestelProtocol *Vestel_, const bool on);
bool vestelAcGetIon(VestelProtocol *Vestel_);
bool vestelAcIsTimeCommand(VestelProtocol *Vestel_);
bool vestelAcIsOnTimerActive(VestelProtocol *Vestel_);
void vestelAcSetOnTimerActive(VestelProtocol *Vestel_, const bool on);
bool vestelAcIsOffTimerActive(VestelProtocol *Vestel_);
void vestelAcSetOffTimerActive(VestelProtocol *Vestel_, const bool on);
bool vestelAcIsTimerActive(VestelProtocol *Vestel_);
void vestelAcSetTimerActive(VestelProtocol *Vestel_, const bool on);
uint8_t vestelAcCalcChecksum(const uint64_t state);
uint8_t vestelAcConvertMode(const opmode_t mode);
uint8_t vestelAcConvertFan(const fanspeed_t speed);
opmode_t vestelAcToCommonMode(const uint8_t mode);
fanspeed_t vestelAcToCommonFanSpeed(const uint8_t speed);
state_t vestelAcToCommon(VestelProtocol *Vestel_);
void vestelAcToString(VestelProtocol *Vestel_, char *buf, size_t cap);

#endif
