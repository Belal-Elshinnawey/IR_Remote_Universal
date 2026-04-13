// Copyright 2016-2022 David Conran
// Supports:
//   Brand: Ultimate,  Model: Heat Pump
//   Brand: EKOKAI,  Model: A/C
//   Brand: Gree,  Model: YAA1FBF remote
//   Brand: Gree,  Model: YB1F2F remote
//   Brand: Gree,  Model: YX1F2F remote (YX1FSF)

#ifndef IR_GREE_H_
#define IR_GREE_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t remote_state[kGreeStateLength];
    struct {

      uint8_t Mode      :3;
      uint8_t Power     :1;
      uint8_t Fan       :2;
      uint8_t SwingAuto :1;
      uint8_t Sleep     :1;

      uint8_t Temp        :4;
      uint8_t TimerHalfHr :1;
      uint8_t TimerTensHr :2;
      uint8_t TimerEnabled:1;

      uint8_t TimerHours:4;
      uint8_t Turbo     :1;
      uint8_t Light     :1;
      uint8_t ModelA    :1;
      uint8_t Xfan      :1;

      uint8_t pad3_a          :2;
      uint8_t TempExtraDegreeF:1;
      uint8_t UseFahrenheit   :1;
      uint8_t unknown1        :4;

      uint8_t SwingV      :4;
      uint8_t SwingH      :3;
      uint8_t pad4_a      :1;

      uint8_t DisplayTemp :2;
      uint8_t IFeel       :1;
      uint8_t unknown2    :3;
      uint8_t WiFi        :1;
      uint8_t pad5_a      :1;

      uint8_t pad6        :8;

      uint8_t pad7_a      :2;
      uint8_t Econo       :1;
      uint8_t pad7_b      :1;
      uint8_t Sum         :4;
    };
  };
  gree_ac_remote_model_t _model;
} GreeProtocol;

#define kGreeAuto   0
#define kGreeCool   1
#define kGreeDry    2
#define kGreeFan    3
#define kGreeHeat   4
#define kGreeEcono  5

#define kGreeFanAuto 0
#define kGreeFanMin  1
#define kGreeFanMed  2
#define kGreeFanMax  3

#define kGreeMinTempC  16
#define kGreeMaxTempC  30
#define kGreeMinTempF  61
#define kGreeMaxTempF  86
#define kGreeTimerMax  (24 * 60)

#define kGreeSwingLastPos    0x0
#define kGreeSwingAuto       0x1
#define kGreeSwingUp         0x2
#define kGreeSwingMiddleUp   0x3
#define kGreeSwingMiddle     0x4
#define kGreeSwingMiddleDown 0x5
#define kGreeSwingDown       0x6
#define kGreeSwingDownAuto   0x7
#define kGreeSwingMiddleAuto 0x9
#define kGreeSwingUpAuto     0xB

#define kGreeSwingHOff       0x0
#define kGreeSwingHAuto      0x1
#define kGreeSwingHMaxLeft   0x2
#define kGreeSwingHLeft      0x3
#define kGreeSwingHMiddle    0x4
#define kGreeSwingHRight     0x5
#define kGreeSwingHMaxRight  0x6

#define kGreeDisplayTempOff     0x0
#define kGreeDisplayTempSet     0x1
#define kGreeDisplayTempInside  0x2
#define kGreeDisplayTempOutside 0x3

void sendGree(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
              const uint16_t repeat);
void sendGree64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat);
bool decodeGree(decode_results* results, uint16_t offset,
                const uint16_t nbits, const bool strict);

void greeAcStateReset(GreeProtocol *Gree_);
void greeAcSend(ir_send_ctx_t *sctx, GreeProtocol *Gree_, const uint16_t repeat);
void greeAcBegin(void);
void greeAcOn(GreeProtocol *Gree_);
void greeAcOff(GreeProtocol *Gree_);
void greeAcSetModel(GreeProtocol *Gree_, const gree_ac_remote_model_t model);
gree_ac_remote_model_t greeAcGetModel(GreeProtocol *Gree_);
void greeAcSetPower(GreeProtocol *Gree_, const bool on);
bool greeAcGetPower(GreeProtocol *Gree_);
void greeAcSetTemp(GreeProtocol *Gree_, const uint8_t temp, const bool fahrenheit);
uint8_t greeAcGetTemp(GreeProtocol *Gree_);
void greeAcSetUseFahrenheit(GreeProtocol *Gree_, const bool on);
bool greeAcGetUseFahrenheit(GreeProtocol *Gree_);
void greeAcSetFan(GreeProtocol *Gree_, const uint8_t speed);
uint8_t greeAcGetFan(GreeProtocol *Gree_);
void greeAcSetMode(GreeProtocol *Gree_, const uint8_t new_mode);
uint8_t greeAcGetMode(GreeProtocol *Gree_);
void greeAcSetLight(GreeProtocol *Gree_, const bool on);
bool greeAcGetLight(GreeProtocol *Gree_);
void greeAcSetXFan(GreeProtocol *Gree_, const bool on);
bool greeAcGetXFan(GreeProtocol *Gree_);
void greeAcSetSleep(GreeProtocol *Gree_, const bool on);
bool greeAcGetSleep(GreeProtocol *Gree_);
void greeAcSetTurbo(GreeProtocol *Gree_, const bool on);
bool greeAcGetTurbo(GreeProtocol *Gree_);
void greeAcSetEcono(GreeProtocol *Gree_, const bool on);
bool greeAcGetEcono(GreeProtocol *Gree_);
void greeAcSetIFeel(GreeProtocol *Gree_, const bool on);
bool greeAcGetIFeel(GreeProtocol *Gree_);
void greeAcSetWiFi(GreeProtocol *Gree_, const bool on);
bool greeAcGetWiFi(GreeProtocol *Gree_);
void greeAcSetSwingVertical(GreeProtocol *Gree_, const bool automatic, const uint8_t position);
bool greeAcGetSwingVerticalAuto(GreeProtocol *Gree_);
uint8_t greeAcGetSwingVerticalPosition(GreeProtocol *Gree_);
void greeAcSetSwingHorizontal(GreeProtocol *Gree_, const uint8_t position);
uint8_t greeAcGetSwingHorizontal(GreeProtocol *Gree_);
uint16_t greeAcGetTimer(GreeProtocol *Gree_);
void greeAcSetTimer(GreeProtocol *Gree_, const uint16_t minutes);
void greeAcSetDisplayTempSource(GreeProtocol *Gree_, const uint8_t mode);
uint8_t greeAcGetDisplayTempSource(GreeProtocol *Gree_);
uint8_t greeAcConvertMode(const opmode_t mode);
uint8_t greeAcConvertFan(const fanspeed_t speed);
uint8_t greeAcConvertSwingV(const swingv_t swingv);
uint8_t greeAcConvertSwingH(const swingh_t swingh);
opmode_t greeAcToCommonMode(const uint8_t mode);
fanspeed_t greeAcToCommonFanSpeed(const uint8_t speed);
swingv_t greeAcToCommonSwingV(const uint8_t pos);
swingh_t greeAcToCommonSwingH(const uint8_t pos);
state_t greeAcToCommon(GreeProtocol *Gree_);
void greeAcGetRaw(GreeProtocol *Gree_, uint8_t *output);
void greeAcSetRaw(GreeProtocol *Gree_, const uint8_t new_code[]);
bool greeAcValidChecksum(const uint8_t state[], const uint16_t length);
void greeAcToString(GreeProtocol *Gree_, char *buf, size_t cap);
uint8_t greeCalcBlockChecksum(const uint8_t *block, const uint16_t length);

#endif
