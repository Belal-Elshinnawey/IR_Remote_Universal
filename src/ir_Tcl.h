// Copyright 2019, 2021 David Conran
// C port of ir_Tcl.h for the IR_Remote_Refactor project.
#ifndef IR_TCL_H_
#define IR_TCL_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t raw[kTcl112AcStateLength];
    struct {

      uint8_t                 :8;
      uint8_t                 :8;
      uint8_t                 :8;

      uint8_t MsgType         :2;
      uint8_t                 :6;

      uint8_t                 :8;

      uint8_t                 :2;
      uint8_t Power           :1;
      uint8_t OffTimerEnabled :1;
      uint8_t OnTimerEnabled  :1;
      uint8_t Quiet           :1;
      uint8_t Light           :1;
      uint8_t Econo           :1;

      uint8_t Mode            :4;
      uint8_t Health          :1;
      uint8_t Turbo           :1;
      uint8_t                 :2;

      uint8_t Temp            :4;
      uint8_t                 :4;

      uint8_t Fan             :3;
      uint8_t SwingV          :3;
      uint8_t TimerIndicator  :1;
      uint8_t                 :1;

      uint8_t                 :1;
      uint8_t OffTimer        :6;
      uint8_t                 :1;

      uint8_t                 :1;
      uint8_t OnTimer         :6;
      uint8_t                 :1;

      uint8_t                 :8;

      uint8_t                 :3;
      uint8_t SwingH          :1;
      uint8_t                 :1;
      uint8_t HalfDegree      :1;
      uint8_t                 :1;
      uint8_t isTcl           :1;

      uint8_t Sum             :8;
    };
  };
  bool quiet_prev;
  bool quiet;
  bool quiet_explictly_set;
} Tcl112Protocol;

#define kTcl112AcTimerResolution  20U
#define kTcl112AcTimerMax        720U

#define kTcl112AcHeat            1
#define kTcl112AcDry             2
#define kTcl112AcCool            3
#define kTcl112AcFan             7
#define kTcl112AcAuto            8

#define kTcl112AcFanAuto         0b000
#define kTcl112AcFanMin          0b001
#define kTcl112AcFanLow          0b010
#define kTcl112AcFanMed          0b011
#define kTcl112AcFanHigh         0b101
#define kTcl112AcFanNight        kTcl112AcFanMin
#define kTcl112AcFanQuiet        kTcl112AcFanMin

#define kTcl112AcTempMax         31.0f
#define kTcl112AcTempMin         16.0f

#define kTcl112AcSwingVOff       0b000
#define kTcl112AcSwingVHighest   0b001
#define kTcl112AcSwingVHigh      0b010
#define kTcl112AcSwingVMiddle    0b011
#define kTcl112AcSwingVLow       0b100
#define kTcl112AcSwingVLowest    0b101
#define kTcl112AcSwingVOn        0b111

#define kTcl112AcNormal          0b01
#define kTcl112AcSpecial         0b10

void sendTcl112Ac(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat);
void sendTcl96Ac(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat);
bool decodeTcl96Ac(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

void tcl112AcStateReset(Tcl112Protocol *Tcl112_);
void tcl112AcBegin(void);
void tcl112AcSend(ir_send_ctx_t *sctx, Tcl112Protocol *Tcl112_, const uint16_t repeat);
void tcl112AcGetRaw(Tcl112Protocol *Tcl112_, uint8_t *output);
void tcl112AcSetRaw(Tcl112Protocol *Tcl112_, const uint8_t *new_code, const uint16_t length);
uint8_t tcl112AcCalcChecksum(const uint8_t *state, const uint16_t length);
bool tcl112AcValidChecksum(const uint8_t *state, const uint16_t length);
bool tcl112AcIsTcl(const uint8_t *state);
tcl_ac_remote_model_t tcl112AcGetModel(Tcl112Protocol *Tcl112_);
void tcl112AcSetModel(Tcl112Protocol *Tcl112_, const tcl_ac_remote_model_t model);
void tcl112AcOn(Tcl112Protocol *Tcl112_);
void tcl112AcOff(Tcl112Protocol *Tcl112_);
void tcl112AcSetPower(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetPower(Tcl112Protocol *Tcl112_);
void tcl112AcSetTemp(Tcl112Protocol *Tcl112_, const float celsius);
float tcl112AcGetTemp(Tcl112Protocol *Tcl112_);
void tcl112AcSetMode(Tcl112Protocol *Tcl112_, const uint8_t mode);
uint8_t tcl112AcGetMode(Tcl112Protocol *Tcl112_);
void tcl112AcSetFan(Tcl112Protocol *Tcl112_, const uint8_t speed);
uint8_t tcl112AcGetFan(Tcl112Protocol *Tcl112_);
void tcl112AcSetEcono(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetEcono(Tcl112Protocol *Tcl112_);
void tcl112AcSetHealth(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetHealth(Tcl112Protocol *Tcl112_);
void tcl112AcSetLight(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetLight(Tcl112Protocol *Tcl112_);
void tcl112AcSetSwingHorizontal(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetSwingHorizontal(Tcl112Protocol *Tcl112_);
void tcl112AcSetSwingVertical(Tcl112Protocol *Tcl112_, const uint8_t setting);
uint8_t tcl112AcGetSwingVertical(Tcl112Protocol *Tcl112_);
void tcl112AcSetTurbo(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetTurbo(Tcl112Protocol *Tcl112_);
void tcl112AcSetQuiet(Tcl112Protocol *Tcl112_, const bool on);
bool tcl112AcGetQuiet(Tcl112Protocol *Tcl112_, const bool def);
uint16_t tcl112AcGetOnTimer(Tcl112Protocol *Tcl112_);
void tcl112AcSetOnTimer(Tcl112Protocol *Tcl112_, const uint16_t mins);
uint16_t tcl112AcGetOffTimer(Tcl112Protocol *Tcl112_);
void tcl112AcSetOffTimer(Tcl112Protocol *Tcl112_, const uint16_t mins);
uint8_t tcl112AcConvertMode(const opmode_t mode);
uint8_t tcl112AcConvertFan(const fanspeed_t speed);
uint8_t tcl112AcConvertSwingV(const swingv_t position);
opmode_t tcl112AcToCommonMode(const uint8_t mode);
fanspeed_t tcl112AcToCommonFanSpeed(const uint8_t speed);
swingv_t tcl112AcToCommonSwingV(const uint8_t setting);
state_t tcl112AcToCommon(Tcl112Protocol *Tcl112_, const state_t *prev);
void tcl112AcToString(Tcl112Protocol *Tcl112_, char *buf, size_t cap);

#endif
