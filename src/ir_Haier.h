// Copyright 2018-2021 crankyoldgit
// Supports:
//   Brand: Haier,  Model: HSU07-HEA03 remote (HAIER_AC)
//   Brand: Haier,  Model: YR-W02 remote (HAIER_AC_YRW02)
//   Brand: Haier,  Model: HSU-09HMC203 A/C (HAIER_AC_YRW02)
//   Brand: Haier,  Model: V9014557 M47 8D remote (HAIER_AC176)
//   Brand: Mabe,   Model: MMI18HDBWCA6MI8 A/C (HAIER_AC176)
//   Brand: Mabe,   Model: V12843 HJ200223 remote (HAIER_AC176)
//   Brand: Daichi, Model: D-H A/C (HAIER_AC176)
//   Brand: Haier,  Model: KFR-26GW/83@UI-Ge A/C (HAIER_AC160)

#ifndef IR_HAIER_H_
#define IR_HAIER_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t remote_state[kHaierACStateLength];
  struct {

    uint8_t Prefix;

    uint8_t Command:4;
    uint8_t Temp   :4;

    uint8_t CurrHours:5;
    uint8_t unknown  :1;
    uint8_t SwingV   :2;

    uint8_t CurrMins:6;
    uint8_t OffTimer:1;
    uint8_t OnTimer :1;

    uint8_t OffHours:5;
    uint8_t Health  :1;
    uint8_t pad4    :2;

    uint8_t OffMins:6;
    uint8_t Fan    :2;

    uint8_t OnHours:5;
    uint8_t Mode   :3;

    uint8_t OnMins:6;
    uint8_t Sleep :1;
    uint8_t pad7  :1;

    uint8_t Sum;
  };
} HaierProtocol;

typedef union {
  uint8_t raw[kHaierAC176StateLength];
  struct {

    uint8_t Model       :8;

    uint8_t SwingV      :4;
    uint8_t Temp        :4;

    uint8_t pad2_a      :5;
    uint8_t SwingH      :3;

    uint8_t pad3_a      :1;
    uint8_t Health      :1;
    uint8_t pad3_b      :3;
    uint8_t TimerMode   :3;

    uint8_t pad4_a      :6;
    uint8_t Power       :1;
    uint8_t pad4_b      :1;

    uint8_t OffTimerHrs :5;
    uint8_t Fan         :3;

    uint8_t OffTimerMins:6;
    uint8_t Turbo       :1;
    uint8_t Quiet       :1;

    uint8_t OnTimerHrs  :5;
    uint8_t Mode        :3;

    uint8_t OnTimerMins :6;
    uint8_t pad8_a      :1;
    uint8_t Sleep       :1;

    uint8_t pad9        :8;

    uint8_t ExtraDegreeF :1;
    uint8_t pad10_a      :4;
    uint8_t UseFahrenheit:1;
    uint8_t pad10_b      :2;

    uint8_t pad11       :8;

    uint8_t Button      :5;
    uint8_t Lock        :1;
    uint8_t pad12       :2;

    uint8_t Sum         :8;

    uint8_t Prefix2     :8;

    uint8_t pad15       :8;

    uint8_t pad16       :6;
    uint8_t Fan2        :2;

    uint8_t pad17       :8;
    uint8_t pad18       :8;
    uint8_t pad19       :8;
    uint8_t pad20       :8;

    uint8_t Sum2        :8;
  };
} HaierAc176Protocol;

typedef union {
  uint8_t raw[kHaierAC160StateLength];
  struct {

    uint8_t Model       :8;

    uint8_t SwingV      :4;
    uint8_t Temp        :4;

    uint8_t pad2_a      :5;
    uint8_t SwingH      :3;

    uint8_t pad3_a      :1;
    uint8_t Health      :1;
    uint8_t pad3_b      :3;
    uint8_t TimerMode   :3;

    uint8_t pad4_a      :6;
    uint8_t Power       :1;
    uint8_t AuxHeating  :1;

    uint8_t OffTimerHrs :5;
    uint8_t Fan         :3;

    uint8_t OffTimerMins:6;
    uint8_t Turbo       :1;
    uint8_t Quiet       :1;

    uint8_t OnTimerHrs  :5;
    uint8_t Mode        :3;

    uint8_t OnTimerMins :6;
    uint8_t pad8_a      :1;
    uint8_t Sleep       :1;

    uint8_t pad9        :8;

    uint8_t ExtraDegreeF :1;
    uint8_t pad10_a      :3;
    uint8_t Clean        :1;
    uint8_t UseFahrenheit:1;
    uint8_t pad10_b      :2;

    uint8_t pad11       :8;

    uint8_t Button      :5;
    uint8_t Lock        :1;
    uint8_t pad12       :2;

    uint8_t Sum         :8;

    uint8_t Prefix     :8;

    uint8_t pad15_a     :6;
    uint8_t Clean2      :1;
    uint8_t pad15_b     :1;

    uint8_t pad16_a     :5;
    uint8_t Fan2        :3;

    uint8_t pad17       :8;
    uint8_t pad18       :8;

    uint8_t Sum2        :8;
  };
} HaierAc160Protocol;

#define kHaierAcPrefix          0xA5

#define kHaierAcMinTemp         16
#define kHaierAcDefTemp         25
#define kHaierAcMaxTemp         30
#define kHaierAcCmdOff          0x0
#define kHaierAcCmdOn           0x1
#define kHaierAcCmdMode         0x2
#define kHaierAcCmdFan          0x3
#define kHaierAcCmdTempUp       0x6
#define kHaierAcCmdTempDown     0x7
#define kHaierAcCmdSleep        0x8
#define kHaierAcCmdTimerSet     0x9
#define kHaierAcCmdTimerCancel  0xA
#define kHaierAcCmdHealth       0xC
#define kHaierAcCmdSwing        0xD

#define kHaierAcSwingVOff       0x0
#define kHaierAcSwingVUp        0x1
#define kHaierAcSwingVDown      0x2
#define kHaierAcSwingVChg       0x3

#define kHaierAcAuto            0
#define kHaierAcCool            1
#define kHaierAcDry             2
#define kHaierAcHeat            3
#define kHaierAcFan             4

#define kHaierAcFanAuto         0
#define kHaierAcFanLow          1
#define kHaierAcFanMed          2
#define kHaierAcFanHigh         3

#define kHaierAcMaxTime         ((23 * 60) + 59)

#define kHaierAcSleepBit        0x40

#define kHaierAcYrw02MinTempC   16
#define kHaierAcYrw02MaxTempC   30
#define kHaierAcYrw02MinTempF   60
#define kHaierAcYrw02MaxTempF   86
#define kHaierAcYrw02DefTempC   25

#define kHaierAcYrw02ModelA     0xA6
#define kHaierAcYrw02ModelB     0x59
#define kHaierAc176Prefix       0xB7
#define kHaierAc160Prefix       0xB5

#define kHaierAcYrw02SwingVOff    0x0
#define kHaierAcYrw02SwingVTop    0x1
#define kHaierAcYrw02SwingVMiddle 0x2
#define kHaierAcYrw02SwingVBottom 0x3
#define kHaierAcYrw02SwingVDown   0xA
#define kHaierAcYrw02SwingVAuto   0xC

#define kHaierAc160SwingVOff     0x0
#define kHaierAc160SwingVTop     0x1
#define kHaierAc160SwingVHighest 0x2
#define kHaierAc160SwingVHigh    0x4
#define kHaierAc160SwingVMiddle  0x6
#define kHaierAc160SwingVLow     0x8
#define kHaierAc160SwingVLowest  0x3
#define kHaierAc160SwingVAuto    0xC

#define kHaierAcYrw02SwingHMiddle   0x0
#define kHaierAcYrw02SwingHLeftMax  0x3
#define kHaierAcYrw02SwingHLeft     0x4
#define kHaierAcYrw02SwingHRight    0x5
#define kHaierAcYrw02SwingHRightMax 0x6
#define kHaierAcYrw02SwingHAuto     0x7

#define kHaierAcYrw02FanHigh 0x1
#define kHaierAcYrw02FanMed  0x2
#define kHaierAcYrw02FanLow  0x3
#define kHaierAcYrw02FanAuto 0x5

#define kHaierAcYrw02Auto 0x0
#define kHaierAcYrw02Cool 0x1
#define kHaierAcYrw02Dry  0x2
#define kHaierAcYrw02Heat 0x4
#define kHaierAcYrw02Fan  0x6

#define kHaierAcYrw02ButtonTempUp   0x00
#define kHaierAcYrw02ButtonTempDown 0x01
#define kHaierAcYrw02ButtonSwingV   0x02
#define kHaierAcYrw02ButtonSwingH   0x03
#define kHaierAcYrw02ButtonFan      0x04
#define kHaierAcYrw02ButtonPower    0x05
#define kHaierAcYrw02ButtonMode     0x06
#define kHaierAcYrw02ButtonHealth   0x07
#define kHaierAcYrw02ButtonTurbo    0x08
#define kHaierAcYrw02ButtonSleep    0x0B
#define kHaierAcYrw02ButtonTimer    0x10
#define kHaierAcYrw02ButtonLock     0x14
#define kHaierAc160ButtonLight      0x15
#define kHaierAc160ButtonAuxHeating 0x16
#define kHaierAc160ButtonClean      0x19
#define kHaierAcYrw02ButtonCFAB     0x1A

#define kHaierAcYrw02NoTimers       0x0
#define kHaierAcYrw02OffTimer       0x1
#define kHaierAcYrw02OnTimer        0x2
#define kHaierAcYrw02OnThenOffTimer 0x4
#define kHaierAcYrw02OffThenOnTimer 0x5

void sendHaierAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat);
void sendHaierACYRW02(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat);
void sendHaierAC176(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
void sendHaierAC160(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
bool decodeHaierAC(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);
bool decodeHaierACYRW02(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict);
bool decodeHaierAC176(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);
bool decodeHaierAC160(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);

void haierAcBegin(void);
void haierAcStateReset(HaierProtocol *Haier_);
void haierAcSend(ir_send_ctx_t *sctx, HaierProtocol *Haier_, const uint16_t repeat);
void haierAcSetCommand(HaierProtocol *Haier_, const uint8_t command);
uint8_t haierAcGetCommand(HaierProtocol *Haier_);
void haierAcSetTemp(HaierProtocol *Haier_, const uint8_t temp);
uint8_t haierAcGetTemp(HaierProtocol *Haier_);
void haierAcSetFan(HaierProtocol *Haier_, const uint8_t speed);
uint8_t haierAcGetFan(HaierProtocol *Haier_);
uint8_t haierAcGetMode(HaierProtocol *Haier_);
void haierAcSetMode(HaierProtocol *Haier_, const uint8_t mode);
bool haierAcGetSleep(HaierProtocol *Haier_);
void haierAcSetSleep(HaierProtocol *Haier_, const bool on);
bool haierAcGetHealth(HaierProtocol *Haier_);
void haierAcSetHealth(HaierProtocol *Haier_, const bool on);
int16_t haierAcGetOnTimer(HaierProtocol *Haier_);
void haierAcSetOnTimer(HaierProtocol *Haier_, const uint16_t mins);
int16_t haierAcGetOffTimer(HaierProtocol *Haier_);
void haierAcSetOffTimer(HaierProtocol *Haier_, const uint16_t mins);
void haierAcCancelTimers(HaierProtocol *Haier_);
uint16_t haierAcGetCurrTime(HaierProtocol *Haier_);
void haierAcSetCurrTime(HaierProtocol *Haier_, const uint16_t mins);
uint8_t haierAcGetSwingV(HaierProtocol *Haier_);
void haierAcSetSwingV(HaierProtocol *Haier_, const uint8_t state);
void haierAcGetRaw(HaierProtocol *Haier_, uint8_t *output);
void haierAcSetRaw(HaierProtocol *Haier_, const uint8_t new_code[]);
bool haierAcValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t haierAcConvertMode(const opmode_t mode);
uint8_t haierAcConvertFan(const fanspeed_t speed);
uint8_t haierAcConvertSwingV(const swingv_t position);
opmode_t haierAcToCommonMode(const uint8_t mode);
fanspeed_t haierAcToCommonFanSpeed(const uint8_t speed);
swingv_t haierAcToCommonSwingV(const uint8_t pos);
state_t haierAcToCommon(HaierProtocol *Haier_);
void haierAcToString(HaierProtocol *Haier_, char *buf, size_t cap);

void haierAc176Begin(void);
void haierAc176StateReset(HaierAc176Protocol *Haier176_);
void haierAc176Send(ir_send_ctx_t *sctx, HaierAc176Protocol *Haier176_, const uint16_t repeat);
void haierAc176SetModel(HaierAc176Protocol *Haier176_, const haier_ac176_remote_model_t model);
haier_ac176_remote_model_t haierAc176GetModel(HaierAc176Protocol *Haier176_);
void haierAc176SetButton(HaierAc176Protocol *Haier176_, const uint8_t button);
uint8_t haierAc176GetButton(HaierAc176Protocol *Haier176_);
void haierAc176SetUseFahrenheit(HaierAc176Protocol *Haier176_, const bool on);
bool haierAc176GetUseFahrenheit(HaierAc176Protocol *Haier176_);
void haierAc176SetTemp(HaierAc176Protocol *Haier176_, const uint8_t temp, const bool fahrenheit);
uint8_t haierAc176GetTemp(HaierAc176Protocol *Haier176_);
void haierAc176SetFan(HaierAc176Protocol *Haier176_, const uint8_t speed);
uint8_t haierAc176GetFan(HaierAc176Protocol *Haier176_);
uint8_t haierAc176GetMode(HaierAc176Protocol *Haier176_);
void haierAc176SetMode(HaierAc176Protocol *Haier176_, const uint8_t mode);
bool haierAc176GetPower(HaierAc176Protocol *Haier176_);
void haierAc176SetPower(HaierAc176Protocol *Haier176_, const bool on);
void haierAc176On(HaierAc176Protocol *Haier176_);
void haierAc176Off(HaierAc176Protocol *Haier176_);
bool haierAc176GetSleep(HaierAc176Protocol *Haier176_);
void haierAc176SetSleep(HaierAc176Protocol *Haier176_, const bool on);
bool haierAc176GetHealth(HaierAc176Protocol *Haier176_);
void haierAc176SetHealth(HaierAc176Protocol *Haier176_, const bool on);
bool haierAc176GetTurbo(HaierAc176Protocol *Haier176_);
void haierAc176SetTurbo(HaierAc176Protocol *Haier176_, const bool on);
bool haierAc176GetQuiet(HaierAc176Protocol *Haier176_);
void haierAc176SetQuiet(HaierAc176Protocol *Haier176_, const bool on);
uint8_t haierAc176GetSwingV(HaierAc176Protocol *Haier176_);
void haierAc176SetSwingV(HaierAc176Protocol *Haier176_, const uint8_t pos);
uint8_t haierAc176GetSwingH(HaierAc176Protocol *Haier176_);
void haierAc176SetSwingH(HaierAc176Protocol *Haier176_, const uint8_t pos);
uint8_t haierAc176GetSwing(HaierAc176Protocol *Haier176_);
void haierAc176SetSwing(HaierAc176Protocol *Haier176_, const uint8_t pos);
void haierAc176SetTimerMode(HaierAc176Protocol *Haier176_, const uint8_t setting);
uint8_t haierAc176GetTimerMode(HaierAc176Protocol *Haier176_);
void haierAc176SetOnTimer(HaierAc176Protocol *Haier176_, const uint16_t mins);
uint16_t haierAc176GetOnTimer(HaierAc176Protocol *Haier176_);
void haierAc176SetOffTimer(HaierAc176Protocol *Haier176_, const uint16_t mins);
uint16_t haierAc176GetOffTimer(HaierAc176Protocol *Haier176_);
bool haierAc176GetLock(HaierAc176Protocol *Haier176_);
void haierAc176SetLock(HaierAc176Protocol *Haier176_, const bool on);
void haierAc176GetRaw(HaierAc176Protocol *Haier176_, uint8_t *output);
void haierAc176SetRaw(HaierAc176Protocol *Haier176_, const uint8_t new_code[]);
bool haierAc176ValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t haierAc176ConvertMode(const opmode_t mode);
uint8_t haierAc176ConvertFan(const fanspeed_t speed);
uint8_t haierAc176ConvertSwingV(const swingv_t position);
uint8_t haierAc176ConvertSwingH(const swingh_t position);
opmode_t haierAc176ToCommonMode(const uint8_t mode);
fanspeed_t haierAc176ToCommonFanSpeed(const uint8_t speed);
swingv_t haierAc176ToCommonSwingV(const uint8_t pos);
swingh_t haierAc176ToCommonSwingH(const uint8_t pos);
bool haierAc176ToCommonTurbo(const uint8_t speed);
bool haierAc176ToCommonQuiet(const uint8_t speed);
state_t haierAc176ToCommon(HaierAc176Protocol *Haier176_);
void haierAc176ToString(HaierAc176Protocol *Haier176_, char *buf, size_t cap);

void haierAcYrw02StateReset(HaierAc176Protocol *Haier176_);
void haierAcYrw02Send(ir_send_ctx_t *sctx, HaierAc176Protocol *Haier176_, const uint16_t repeat);
void haierAcYrw02SetRaw(HaierAc176Protocol *Haier176_, const uint8_t new_code[]);
bool haierAcYrw02ValidChecksum(const uint8_t state[], const uint16_t length);

void haierAc160Begin(void);
void haierAc160StateReset(HaierAc160Protocol *Haier160_);
void haierAc160Send(ir_send_ctx_t *sctx, HaierAc160Protocol *Haier160_, const uint16_t repeat);
void haierAc160SetButton(HaierAc160Protocol *Haier160_, const uint8_t button);
uint8_t haierAc160GetButton(HaierAc160Protocol *Haier160_);
void haierAc160SetUseFahrenheit(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetUseFahrenheit(HaierAc160Protocol *Haier160_);
void haierAc160SetTemp(HaierAc160Protocol *Haier160_, const uint8_t temp, const bool fahrenheit);
uint8_t haierAc160GetTemp(HaierAc160Protocol *Haier160_);
void haierAc160SetFan(HaierAc160Protocol *Haier160_, const uint8_t speed);
uint8_t haierAc160GetFan(HaierAc160Protocol *Haier160_);
uint8_t haierAc160GetMode(HaierAc160Protocol *Haier160_);
void haierAc160SetMode(HaierAc160Protocol *Haier160_, const uint8_t mode);
bool haierAc160GetPower(HaierAc160Protocol *Haier160_);
void haierAc160SetPower(HaierAc160Protocol *Haier160_, const bool on);
void haierAc160On(HaierAc160Protocol *Haier160_);
void haierAc160Off(HaierAc160Protocol *Haier160_);
bool haierAc160GetSleep(HaierAc160Protocol *Haier160_);
void haierAc160SetSleep(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetClean(HaierAc160Protocol *Haier160_);
void haierAc160SetClean(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetLightToggle(HaierAc160Protocol *Haier160_);
void haierAc160SetLightToggle(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetTurbo(HaierAc160Protocol *Haier160_);
void haierAc160SetTurbo(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetQuiet(HaierAc160Protocol *Haier160_);
void haierAc160SetQuiet(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetAuxHeating(HaierAc160Protocol *Haier160_);
void haierAc160SetAuxHeating(HaierAc160Protocol *Haier160_, const bool on);
uint8_t haierAc160GetSwingV(HaierAc160Protocol *Haier160_);
void haierAc160SetSwingV(HaierAc160Protocol *Haier160_, const uint8_t pos);
void haierAc160SetTimerMode(HaierAc160Protocol *Haier160_, const uint8_t setting);
uint8_t haierAc160GetTimerMode(HaierAc160Protocol *Haier160_);
void haierAc160SetOnTimer(HaierAc160Protocol *Haier160_, const uint16_t mins);
uint16_t haierAc160GetOnTimer(HaierAc160Protocol *Haier160_);
void haierAc160SetOffTimer(HaierAc160Protocol *Haier160_, const uint16_t mins);
uint16_t haierAc160GetOffTimer(HaierAc160Protocol *Haier160_);
bool haierAc160GetLock(HaierAc160Protocol *Haier160_);
void haierAc160SetLock(HaierAc160Protocol *Haier160_, const bool on);
bool haierAc160GetHealth(HaierAc160Protocol *Haier160_);
void haierAc160SetHealth(HaierAc160Protocol *Haier160_, const bool on);
void haierAc160GetRaw(HaierAc160Protocol *Haier160_, uint8_t *output);
void haierAc160SetRaw(HaierAc160Protocol *Haier160_, const uint8_t new_code[]);
bool haierAc160ValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t haierAc160ConvertMode(const opmode_t mode);
uint8_t haierAc160ConvertFan(const fanspeed_t speed);
uint8_t haierAc160ConvertSwingV(const swingv_t position);
opmode_t haierAc160ToCommonMode(const uint8_t mode);
fanspeed_t haierAc160ToCommonFanSpeed(const uint8_t speed);
swingv_t haierAc160ToCommonSwingV(const uint8_t pos);
bool haierAc160ToCommonTurbo(const uint8_t speed);
bool haierAc160ToCommonQuiet(const uint8_t speed);
state_t haierAc160ToCommon(HaierAc160Protocol *Haier160_, const state_t *prev);
void haierAc160ToString(HaierAc160Protocol *Haier160_, char *buf, size_t cap);

#endif
