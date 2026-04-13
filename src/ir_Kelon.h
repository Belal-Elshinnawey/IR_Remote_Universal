// Copyright 2021 Davide Depau
// Supports:
//   Brand: Kelon,    Model: ON/OFF 9000-12000 (KELON)
//   Brand: Kelon,    Model: DG11R2-01 remote (KELON168)
//   Brand: Kelon,    Model: AST-09UW4RVETG00A A/C (KELON168)
//   Brand: Hisense,  Model: AST-09UW4RVETG00A A/C (KELON168)

#ifndef IR_KELON_H_
#define IR_KELON_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint64_t raw;
    struct {
      uint8_t preamble[2];
      uint8_t Fan               :2;
      uint8_t PowerToggle       :1;
      uint8_t SleepEnabled      :1;
      uint8_t DehumidifierGrade :3;
      uint8_t SwingVToggle      :1;
      uint8_t Mode              :3;
      uint8_t TimerEnabled      :1;
      uint8_t Temperature       :4;
      uint8_t TimerHalfHour     :1;
      uint8_t TimerHours        :6;
      uint8_t SmartModeEnabled  :1;
      uint8_t pad1              :4;
      uint8_t SuperCoolEnabled1 :1;
      uint8_t pad2              :2;
      uint8_t SuperCoolEnabled2 :1;
    };
  };
  uint8_t previousMode;
  uint8_t previousTemp;
  uint8_t previousFan;
} KelonProtocol;

#define kKelonModeHeat   0
#define kKelonModeSmart  1
#define kKelonModeCool   2
#define kKelonModeDry    3
#define kKelonModeFan    4

#define kKelonFanAuto    0

#define kKelonFanMin     1
#define kKelonFanMedium  2
#define kKelonFanMax     3

#define kKelonDryGradeMin (-2)
#define kKelonDryGradeMax (+2)
#define kKelonMinTemp     18
#define kKelonMaxTemp     32

void sendKelon(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
               const uint16_t repeat);
bool decodeKelon(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);
void sendKelon168(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat);
bool decodeKelon168(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

void kelonAcStateReset(KelonProtocol *Kelon_);
void kelonAcSend(ir_send_ctx_t *sctx, KelonProtocol *Kelon_, const uint16_t repeat);
void kelonAcEnsurePower(ir_send_ctx_t *sctx, KelonProtocol *Kelon_, const bool on);
void kelonAcBegin(void);
void kelonAcSetTogglePower(KelonProtocol *Kelon_, const bool toggle);
bool kelonAcGetTogglePower(KelonProtocol *Kelon_);
void kelonAcSetTemp(KelonProtocol *Kelon_, const uint8_t degrees);
uint8_t kelonAcGetTemp(KelonProtocol *Kelon_);
void kelonAcSetFan(KelonProtocol *Kelon_, const uint8_t speed);
uint8_t kelonAcGetFan(KelonProtocol *Kelon_);
void kelonAcSetDryGrade(KelonProtocol *Kelon_, const int8_t grade);
int8_t kelonAcGetDryGrade(KelonProtocol *Kelon_);
void kelonAcSetMode(KelonProtocol *Kelon_, const uint8_t mode);
uint8_t kelonAcGetMode(KelonProtocol *Kelon_);
void kelonAcSetToggleSwingVertical(KelonProtocol *Kelon_, const bool toggle);
bool kelonAcGetToggleSwingVertical(KelonProtocol *Kelon_);
void kelonAcSetSleep(KelonProtocol *Kelon_, const bool on);
bool kelonAcGetSleep(KelonProtocol *Kelon_);
void kelonAcSetSupercool(KelonProtocol *Kelon_, const bool on);
bool kelonAcGetSupercool(KelonProtocol *Kelon_);
void kelonAcSetTimer(KelonProtocol *Kelon_, const uint16_t mins);
uint16_t kelonAcGetTimer(KelonProtocol *Kelon_);
void kelonAcSetTimerEnabled(KelonProtocol *Kelon_, const bool on);
bool kelonAcGetTimerEnabled(KelonProtocol *Kelon_);
uint64_t kelonAcGetRaw(KelonProtocol *Kelon_);
void kelonAcSetRaw(KelonProtocol *Kelon_, const uint64_t new_code);
uint8_t kelonAcConvertMode(const opmode_t mode);
uint8_t kelonAcConvertFan(const fanspeed_t fan);
opmode_t kelonAcToCommonMode(const uint8_t mode);
fanspeed_t kelonAcToCommonFanSpeed(const uint8_t speed);
state_t kelonAcToCommon(KelonProtocol *Kelon_, const state_t *prev);
void kelonAcToString(KelonProtocol *Kelon_, char *buf, size_t cap);

#endif
