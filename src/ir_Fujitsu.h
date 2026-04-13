// Copyright 2017 Jonny Graham
// Copyright 2018-2022 David Conran
// Copyright 2021 siriuslzx
// Supports:
//   Brand: Fujitsu,  Model: AR-RAH2E remote (ARRAH2E)
//   Brand: Fujitsu,  Model: AR-DB1 remote (ARDB1)
//   Brand: Fujitsu,  Model: AR-REB1E remote (ARREB1E)
//   Brand: Fujitsu General,  Model: AR-JW2 remote (ARJW2)
//   Brand: Fujitsu,  Model: AR-RY4 remote (ARRY4)
//   Brand: Fujitsu,  Model: AR-REW4E remote (ARREW4E)

#ifndef IR_FUJITSU_H_
#define IR_FUJITSU_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    struct {
      uint8_t longcode[kFujitsuAcStateLength];
      uint8_t shortcode[kFujitsuAcStateLengthShort];
    };
    struct {
      uint64_t           :16;
      uint64_t            :4;
      uint64_t Id         :2;
      uint64_t            :2;
      uint64_t            :16;
      uint64_t Cmd        :8;
      uint64_t RestLength :8;
      uint64_t Protocol   :8;
      uint64_t Power      :1;
      uint64_t Fahrenheit :1;
      uint64_t Temp       :6;
      uint64_t Mode       :3;
      uint64_t Clean      :1;
      uint64_t TimerType  :2;
      uint64_t            :2;
      uint64_t Fan    :3;
      uint64_t        :1;
      uint64_t Swing  :2;
      uint64_t        :2;
      uint64_t OffTimer       :11;
      uint64_t OffTimerEnable :1;
      uint64_t OnTimer        :11;
      uint64_t OnTimerEnable  :1;
      uint64_t              :3;
      uint64_t Filter       :1;
      uint64_t              :1;
      uint64_t unknown      :1;
      uint64_t              :1;
      uint64_t OutsideQuiet :1;
    };
  };

  uint8_t fujitsu_cmd;
  fujitsu_ac_remote_model_t fujitsu_model;
  uint8_t fujitsu_state_length;
  uint8_t fujitsu_state_length_short;
  bool fujitsu_rawstatemodified;
} FujitsuProtocol;

#define kFujitsuAcModeAuto   0x0
#define kFujitsuAcModeCool   0x1
#define kFujitsuAcModeDry    0x2
#define kFujitsuAcModeFan    0x3
#define kFujitsuAcModeHeat   0x4

#define kFujitsuAcCmdStayOn            0x00
#define kFujitsuAcCmdTurnOn            0x01
#define kFujitsuAcCmdTurnOff           0x02
#define kFujitsuAcCmdEcono             0x09
#define kFujitsuAcCmdPowerful          0x39
#define kFujitsuAcCmdStepVert          0x6C
#define kFujitsuAcCmdToggleSwingVert   0x6D
#define kFujitsuAcCmdStepHoriz         0x79
#define kFujitsuAcCmdToggleSwingHoriz  0x7A

#define kFujitsuAcFanAuto   0x00
#define kFujitsuAcFanHigh   0x01
#define kFujitsuAcFanMed    0x02
#define kFujitsuAcFanLow    0x03
#define kFujitsuAcFanQuiet  0x04

#define kFujitsuAcMinHeat     10
#define kFujitsuAcMinTemp     16
#define kFujitsuAcMaxTemp     30
#define kFujitsuAcTempOffsetC kFujitsuAcMinTemp
#define kFujitsuAcMinHeatF    50
#define kFujitsuAcMinTempF    60
#define kFujitsuAcMaxTempF    88
#define kFujitsuAcTempOffsetF 44

#define kFujitsuAcSwingOff   0x00
#define kFujitsuAcSwingVert  0x01
#define kFujitsuAcSwingHoriz 0x02
#define kFujitsuAcSwingBoth  0x03

#define kFujitsuAcStopTimers  0b00
#define kFujitsuAcSleepTimer  0b01
#define kFujitsuAcOffTimer    0b10
#define kFujitsuAcOnTimer     0b11
#define kFujitsuAcTimerMax    (12 * 60)

void sendFujitsuAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat);
bool decodeFujitsuAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);

void IRFujitsuAC(ir_send_ctx_t *sctx, FujitsuProtocol *Fujitsu_, const uint16_t pin,
                 const fujitsu_ac_remote_model_t model,
                 const bool inverted, const bool use_modulation);
void fujitsuAcSetModel(FujitsuProtocol *Fujitsu_,
                       const fujitsu_ac_remote_model_t model);
fujitsu_ac_remote_model_t fujitsuAcGetModel(FujitsuProtocol *Fujitsu_);
void fujitsuAcStateReset(FujitsuProtocol *Fujitsu_);
void fujitsuAcSend(ir_send_ctx_t *sctx, FujitsuProtocol *Fujitsu_, const uint16_t repeat);
void fujitsuAcBegin(void);
void fujitsuAcStepHoriz(FujitsuProtocol *Fujitsu_);
void fujitsuAcToggleSwingHoriz(FujitsuProtocol *Fujitsu_, const bool update);
void fujitsuAcStepVert(FujitsuProtocol *Fujitsu_);
void fujitsuAcToggleSwingVert(FujitsuProtocol *Fujitsu_, const bool update);
void fujitsuAcSetCmd(FujitsuProtocol *Fujitsu_, const uint8_t cmd);
uint8_t fujitsuAcGetCmd(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetTemp(FujitsuProtocol *Fujitsu_, const float temp,
                      const bool useCelsius);
float fujitsuAcGetTemp(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetFanSpeed(FujitsuProtocol *Fujitsu_, const uint8_t fan);
uint8_t fujitsuAcGetFanSpeed(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetMode(FujitsuProtocol *Fujitsu_, const uint8_t mode);
uint8_t fujitsuAcGetMode(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetSwing(FujitsuProtocol *Fujitsu_, const uint8_t mode);
uint8_t fujitsuAcGetSwing(FujitsuProtocol *Fujitsu_);
void fujitsuAcGetRaw(FujitsuProtocol *Fujitsu_, uint8_t *output);
bool fujitsuAcSetRaw(FujitsuProtocol *Fujitsu_, const uint8_t newState[],
                     const uint16_t length);
uint8_t fujitsuAcGetStateLength(FujitsuProtocol *Fujitsu_);
bool fujitsuAcValidChecksum(uint8_t* state, const uint16_t length);
bool fujitsuAcIsLongCode(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetPower(FujitsuProtocol *Fujitsu_, const bool on);
void fujitsuAcOff(FujitsuProtocol *Fujitsu_);
void fujitsuAcOn(FujitsuProtocol *Fujitsu_);
bool fujitsuAcGetPower(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetClean(FujitsuProtocol *Fujitsu_, const bool on);
bool fujitsuAcGetClean(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetFilter(FujitsuProtocol *Fujitsu_, const bool on);
bool fujitsuAcGetFilter(FujitsuProtocol *Fujitsu_);
void fujitsuAcSet10CHeat(FujitsuProtocol *Fujitsu_, const bool on);
bool fujitsuAcGet10CHeat(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetOutsideQuiet(FujitsuProtocol *Fujitsu_, const bool on);
bool fujitsuAcGetOutsideQuiet(FujitsuProtocol *Fujitsu_);
uint8_t fujitsuAcGetTimerType(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetTimerType(FujitsuProtocol *Fujitsu_, const uint8_t timertype);
uint16_t fujitsuAcGetOnTimer(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetOnTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins);
uint16_t fujitsuAcGetOffSleepTimer(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetOffTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins);
void fujitsuAcSetSleepTimer(FujitsuProtocol *Fujitsu_, const uint16_t nr_mins);
void fujitsuAcSetId(FujitsuProtocol *Fujitsu_, const uint8_t num);
uint8_t fujitsuAcGetId(FujitsuProtocol *Fujitsu_);
void fujitsuAcSetCelsius(FujitsuProtocol *Fujitsu_, const bool on);
bool fujitsuAcGetCelsius(FujitsuProtocol *Fujitsu_);
uint8_t fujitsuAcConvertMode(const opmode_t mode);
uint8_t fujitsuAcConvertFan(fanspeed_t speed);
opmode_t fujitsuAcToCommonMode(const uint8_t mode);
fanspeed_t fujitsuAcToCommonFanSpeed(const uint8_t speed);
state_t fujitsuAcToCommon(FujitsuProtocol *Fujitsu_, const state_t *prev);
void fujitsuAcToString(FujitsuProtocol *Fujitsu_, char *buf, size_t cap);

#endif
