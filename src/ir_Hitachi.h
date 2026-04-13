// Copyright 2018-2020 David Conran
#ifndef IR_HITACHI_H_
#define IR_HITACHI_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t raw[kHitachiAcStateLength];
    struct {

      uint8_t pad0[10];

      uint8_t Mode  :8;

      uint8_t Temp  :8;

      uint8_t       :8;

      uint8_t Fan   :8;

      uint8_t         :7;
      uint8_t SwingV  :1;

      uint8_t         :7;
      uint8_t SwingH  :1;

      uint8_t       :8;

      uint8_t Power :1;
      uint8_t       :7;

      uint8_t pad1[9];

      uint8_t Sum   :8;
    };
  };

  uint8_t previoustemp;
} HitachiProtocol;

typedef struct {
  union {
    uint8_t raw[kHitachiAc424StateLength];
    struct {

    uint8_t pad0[11];

    uint8_t Button  :8;

    uint8_t       :8;

    uint8_t       :2;
    uint8_t Temp  :6;

    uint8_t pad1[11];

    uint8_t Mode  :4;
    uint8_t Fan   :4;

    uint8_t       :8;

    uint8_t       :4;
    uint8_t Power :1;
    uint8_t       :3;

    uint8_t pad2[7];

    uint8_t SwingH  :3;
    uint8_t         :5;

    uint8_t         :8;

    uint8_t         :5;
    uint8_t SwingV  :1;
    uint8_t         :2;
    };
  };

  uint8_t previoustemp;
} Hitachi424Protocol;

typedef union {
  uint8_t raw[kHitachiAc1StateLength];
  struct {

    uint8_t pad[3];

    uint8_t        :6;
    uint8_t Model  :2;

    uint8_t        :8;

    uint8_t Fan    :4;
    uint8_t Mode   :4;

    uint8_t        :2;
    uint8_t Temp   :5;
    uint8_t        :1;

    uint8_t OffTimerLow :8;

    uint8_t OffTimerHigh :8;

    uint8_t OnTimerLow :8;

    uint8_t OnTimerHigh :8;

    uint8_t SwingToggle  :1;
    uint8_t Sleep        :3;
    uint8_t PowerToggle  :1;
    uint8_t Power        :1;
    uint8_t SwingV       :1;
    uint8_t SwingH       :1;

    uint8_t Sum :8;
  };
} Hitachi1Protocol;

typedef union {
  uint8_t raw[kHitachiAc264StateLength];
  struct {
    uint8_t pad0[11];
    uint8_t Button  :8;
    uint8_t         :8;
    uint8_t         :2;
    uint8_t Temp    :6;
    uint8_t         :8;
    uint8_t pad1[10];
    uint8_t Mode    :4;
    uint8_t Fan     :4;
    uint8_t         :8;
    uint8_t         :4;
    uint8_t Power   :1;
    uint8_t         :3;
    uint8_t         :8;
    uint8_t pad2[4];
  };
} HitachiAC264Protocol;

typedef union {
  uint8_t raw[kHitachiAc296StateLength];
  struct {

    uint8_t pad0[13];

    uint8_t                    :2;
    uint8_t Temp               :5;
    uint8_t                    :1;
    uint8_t                    :8;

    uint8_t                    :8;
    uint8_t                    :8;

    uint8_t OffTimerLow        :8;
    uint8_t                    :8;
    uint8_t OffTimerHigh       :8;
    uint8_t                    :8;
    uint8_t OnTimerLow         :8;
    uint8_t                    :8;
    uint8_t OnTimerHigh        :4;
    uint8_t OffTimerActive     :1;
    uint8_t OnTimerActive      :1;
    uint8_t                    :2;
    uint8_t                    :8;

    uint8_t Mode               :4;
    uint8_t Fan                :3;
    uint8_t                    :1;
    uint8_t                    :8;

    uint8_t                    :4;
    uint8_t Power              :1;
    uint8_t                    :2;
    uint8_t TimerActive        :1;
    uint8_t                    :8;

    uint8_t pad1[6];

    uint8_t                    :4;
    uint8_t Humidity           :4;
    uint8_t                    :8;
  };
} HitachiAC296Protocol;

#define kHitachiAcFreqHz    38000
#define kHitachiAcAuto      2
#define kHitachiAcHeat      3
#define kHitachiAcCool      4
#define kHitachiAcDry       5
#define kHitachiAcFan       0xC
#define kHitachiAcFanAuto   1
#define kHitachiAcFanLow    2
#define kHitachiAcFanMed    3
#define kHitachiAcFanHigh   5
#define kHitachiAcMinTemp   16
#define kHitachiAcMaxTemp   32
#define kHitachiAcAutoTemp  23

#define kHitachiAc424ButtonPowerMode 0x13
#define kHitachiAc424ButtonFan       0x42
#define kHitachiAc424ButtonTempDown  0x43
#define kHitachiAc424ButtonTempUp    0x44
#define kHitachiAc424ButtonSwingV    0x81
#define kHitachiAc424ButtonSwingH    0x8C
#define kHitachiAc344ButtonPowerMode kHitachiAc424ButtonPowerMode
#define kHitachiAc344ButtonFan       kHitachiAc424ButtonFan
#define kHitachiAc344ButtonTempDown  kHitachiAc424ButtonTempDown
#define kHitachiAc344ButtonTempUp    kHitachiAc424ButtonTempUp
#define kHitachiAc344ButtonSwingV    kHitachiAc424ButtonSwingV
#define kHitachiAc344ButtonSwingH    kHitachiAc424ButtonSwingH

#define kHitachiAc424MinTemp 16
#define kHitachiAc424MaxTemp 32
#define kHitachiAc344MinTemp kHitachiAc424MinTemp
#define kHitachiAc344MaxTemp kHitachiAc424MaxTemp
#define kHitachiAc424FanTemp 27

#define kHitachiAc424Fan  1
#define kHitachiAc424Cool 3
#define kHitachiAc424Dry  5
#define kHitachiAc424Heat 6
#define kHitachiAc344Fan  kHitachiAc424Fan
#define kHitachiAc344Cool kHitachiAc424Cool
#define kHitachiAc344Dry  kHitachiAc424Dry
#define kHitachiAc344Heat kHitachiAc424Heat

#define kHitachiAc424FanMin    1
#define kHitachiAc424FanLow    2
#define kHitachiAc424FanMedium 3
#define kHitachiAc424FanHigh   4
#define kHitachiAc424FanAuto   5
#define kHitachiAc424FanMax    6
#define kHitachiAc424FanMaxDry 2
#define kHitachiAc344FanMin    kHitachiAc424FanMin
#define kHitachiAc344FanLow    kHitachiAc424FanLow
#define kHitachiAc344FanMedium kHitachiAc424FanMedium
#define kHitachiAc344FanHigh   kHitachiAc424FanHigh
#define kHitachiAc344FanAuto   kHitachiAc424FanAuto
#define kHitachiAc344FanMax    kHitachiAc424FanMax

#define kHitachiAc344SwingHAuto     0
#define kHitachiAc344SwingHRightMax 1
#define kHitachiAc344SwingHRight    2
#define kHitachiAc344SwingHMiddle   3
#define kHitachiAc344SwingHLeft     4
#define kHitachiAc344SwingHLeftMax  5

#define kHitachiAc1Model_A 0b10
#define kHitachiAc1Model_B 0b01

#define kHitachiAc1Dry     0b0010
#define kHitachiAc1Fan     0b0100
#define kHitachiAc1Cool    0b0110
#define kHitachiAc1Heat    0b1001
#define kHitachiAc1Auto    0b1110
#define kHitachiAc1FanAuto 1
#define kHitachiAc1FanHigh 2
#define kHitachiAc1FanMed  4
#define kHitachiAc1FanLow  8

#define kHitachiAc1TempSize   5
#define kHitachiAc1TempDelta  7
#define kHitachiAc1TempAuto   25
#define kHitachiAc1TimerSize  16
#define kHitachiAc1SleepOff   0b000
#define kHitachiAc1Sleep1     0b001
#define kHitachiAc1Sleep2     0b010
#define kHitachiAc1Sleep3     0b011
#define kHitachiAc1Sleep4     0b100
#ifndef kHitachiAc1ChecksumStartByte
#define kHitachiAc1ChecksumStartByte 5
#endif

#define kHitachiAc264ButtonPowerMode kHitachiAc424ButtonPowerMode
#define kHitachiAc264ButtonFan       kHitachiAc424ButtonFan
#define kHitachiAc264ButtonTempDown  kHitachiAc424ButtonTempDown
#define kHitachiAc264ButtonTempUp    kHitachiAc424ButtonTempUp
#define kHitachiAc264ButtonSwingV    kHitachiAc424ButtonSwingV
#define kHitachiAc264MinTemp         kHitachiAc424MinTemp
#define kHitachiAc264MaxTemp         kHitachiAc424MaxTemp
#define kHitachiAc264Fan             kHitachiAc424Fan
#define kHitachiAc264Cool            kHitachiAc424Cool
#define kHitachiAc264Dry             kHitachiAc424Dry
#define kHitachiAc264Heat            kHitachiAc424Heat
#define kHitachiAc264FanMin          kHitachiAc424FanMin
#define kHitachiAc264FanLow          kHitachiAc424FanMin
#define kHitachiAc264FanMedium       kHitachiAc424FanMedium
#define kHitachiAc264FanHigh         kHitachiAc424FanHigh
#define kHitachiAc264FanAuto         kHitachiAc424FanAuto

#define kHitachiAc296Cool                0b0011
#define kHitachiAc296DryCool             0b0100
#define kHitachiAc296Dehumidify          0b0101
#define kHitachiAc296Heat                0b0110
#define kHitachiAc296Auto                0b0111
#define kHitachiAc296AutoDehumidifying   0b1001
#define kHitachiAc296QuickLaundry        0b1010
#define kHitachiAc296CondensationControl 0b1100

#define kHitachiAc296FanSilent 0b001
#define kHitachiAc296FanLow    0b010
#define kHitachiAc296FanMedium 0b011
#define kHitachiAc296FanHigh   0b100
#define kHitachiAc296FanAuto   0b101

#define kHitachiAc296TempAuto 1
#define kHitachiAc296MinTemp  16
#define kHitachiAc296MaxTemp  31
#define kHitachiAc296PowerOn  1
#define kHitachiAc296PowerOff 0

void sendHitachiAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat);
void sendHitachiAC1(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
void sendHitachiAC2(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
void sendHitachiAc344(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat);
void sendHitachiAc264(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat);
void sendHitachiAc296(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                      const uint16_t repeat);
void sendHitachiAc424(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                      const uint16_t repeat);
void sendHitachiAc3(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                    const uint16_t repeat);

bool decodeHitachiAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict,
                     const bool MSBfirst);
bool decodeHitachiAc424(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict);
bool decodeHitachiAc3(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);
bool decodeHitachiAc296(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict);

void IRHitachiAc(ir_send_ctx_t *sctx, HitachiProtocol *Hitachi_, const uint16_t pin,
                 const bool inverted, const bool use_modulation);
void hitachiAcStateReset(HitachiProtocol *Hitachi_);
void hitachiAcSend(ir_send_ctx_t *sctx, HitachiProtocol *Hitachi_, const uint16_t repeat);
void hitachiAcBegin(void);
void hitachiAcOn(HitachiProtocol *Hitachi_);
void hitachiAcOff(HitachiProtocol *Hitachi_);
void hitachiAcSetPower(HitachiProtocol *Hitachi_, const bool on);
bool hitachiAcGetPower(HitachiProtocol *Hitachi_);
void hitachiAcSetTemp(HitachiProtocol *Hitachi_, const uint8_t temp);
uint8_t hitachiAcGetTemp(HitachiProtocol *Hitachi_);
void hitachiAcSetFan(HitachiProtocol *Hitachi_, const uint8_t speed);
uint8_t hitachiAcGetFan(HitachiProtocol *Hitachi_);
void hitachiAcSetMode(HitachiProtocol *Hitachi_, const uint8_t mode);
uint8_t hitachiAcGetMode(HitachiProtocol *Hitachi_);
void hitachiAcSetSwingVertical(HitachiProtocol *Hitachi_, const bool on);
bool hitachiAcGetSwingVertical(HitachiProtocol *Hitachi_);
void hitachiAcSetSwingHorizontal(HitachiProtocol *Hitachi_, const bool on);
bool hitachiAcGetSwingHorizontal(HitachiProtocol *Hitachi_);
void hitachiAcGetRaw(HitachiProtocol *Hitachi_, uint8_t *output);
void hitachiAcSetRaw(HitachiProtocol *Hitachi_, const uint8_t new_code[],
                     const uint16_t length);
bool hitachiAcValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t hitachiAcCalcChecksum(const uint8_t state[], const uint16_t length);
uint8_t hitachiAcConvertMode(const opmode_t mode);
uint8_t hitachiAcConvertFan(const fanspeed_t speed);
opmode_t hitachiAcToCommonMode(const uint8_t mode);
fanspeed_t hitachiAcToCommonFanSpeed(const uint8_t speed);
state_t hitachiAcToCommon(HitachiProtocol *Hitachi_);
void hitachiAcToString(HitachiProtocol *Hitachi_, char *buf, size_t cap);

void IRHitachiAc1(ir_send_ctx_t *sctx, Hitachi1Protocol *Hitachi1_, const uint16_t pin,
                  const bool inverted, const bool use_modulation);
void hitachiAc1StateReset(Hitachi1Protocol *Hitachi1_);
void hitachiAc1Send(ir_send_ctx_t *sctx, Hitachi1Protocol *Hitachi1_, const uint16_t repeat);
void hitachiAc1Begin(void);
void hitachiAc1On(Hitachi1Protocol *Hitachi1_);
void hitachiAc1Off(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetModel(Hitachi1Protocol *Hitachi1_,
                        const hitachi_ac1_remote_model_t model);
hitachi_ac1_remote_model_t hitachiAc1GetModel(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetPower(Hitachi1Protocol *Hitachi1_, const bool on);
bool hitachiAc1GetPower(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetPowerToggle(Hitachi1Protocol *Hitachi1_, const bool on);
bool hitachiAc1GetPowerToggle(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetTemp(Hitachi1Protocol *Hitachi1_, const uint8_t temp);
uint8_t hitachiAc1GetTemp(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetFan(Hitachi1Protocol *Hitachi1_, const uint8_t speed,
                      const bool force);
uint8_t hitachiAc1GetFan(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetMode(Hitachi1Protocol *Hitachi1_, const uint8_t mode);
uint8_t hitachiAc1GetMode(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetSwingToggle(Hitachi1Protocol *Hitachi1_, const bool toggle);
bool hitachiAc1GetSwingToggle(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetSwingV(Hitachi1Protocol *Hitachi1_, const bool on);
bool hitachiAc1GetSwingV(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetSwingH(Hitachi1Protocol *Hitachi1_, const bool on);
bool hitachiAc1GetSwingH(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetSleep(Hitachi1Protocol *Hitachi1_, const uint8_t mode);
uint8_t hitachiAc1GetSleep(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetOnTimer(Hitachi1Protocol *Hitachi1_, const uint16_t mins);
uint16_t hitachiAc1GetOnTimer(Hitachi1Protocol *Hitachi1_);
void hitachiAc1SetOffTimer(Hitachi1Protocol *Hitachi1_, const uint16_t mins);
uint16_t hitachiAc1GetOffTimer(Hitachi1Protocol *Hitachi1_);
void hitachiAc1GetRaw(Hitachi1Protocol *Hitachi1_, uint8_t *output);
void hitachiAc1SetRaw(Hitachi1Protocol *Hitachi1_, const uint8_t new_code[],
                      const uint16_t length);
bool hitachiAc1ValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t hitachiAc1CalcChecksum(const uint8_t state[], const uint16_t length);
uint8_t hitachiAc1ConvertMode(const opmode_t mode);
uint8_t hitachiAc1ConvertFan(const fanspeed_t speed);
opmode_t hitachiAc1ToCommonMode(const uint8_t mode);
fanspeed_t hitachiAc1ToCommonFanSpeed(const uint8_t speed);
state_t hitachiAc1ToCommon(Hitachi1Protocol *Hitachi1_);
void hitachiAc1ToString(Hitachi1Protocol *Hitachi1_, char *buf, size_t cap);

void IRHitachiAc424(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t pin,
                    const bool inverted, const bool use_modulation);
void hitachiAc424StateReset(Hitachi424Protocol *Hitachi424_);
void hitachiAc424Send(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t repeat);
void hitachiAc424Begin(void);
void hitachiAc424On(Hitachi424Protocol *Hitachi424_);
void hitachiAc424Off(Hitachi424Protocol *Hitachi424_);
void hitachiAc424SetPower(Hitachi424Protocol *Hitachi424_, const bool on);
bool hitachiAc424GetPower(Hitachi424Protocol *Hitachi424_);
void hitachiAc424SetTemp(Hitachi424Protocol *Hitachi424_, const uint8_t temp,
                         bool setPrevious);
uint8_t hitachiAc424GetTemp(Hitachi424Protocol *Hitachi424_);
void hitachiAc424SetFan(Hitachi424Protocol *Hitachi424_, const uint8_t speed);
uint8_t hitachiAc424GetFan(Hitachi424Protocol *Hitachi424_);
uint8_t hitachiAc424GetButton(Hitachi424Protocol *Hitachi424_);
void hitachiAc424SetButton(Hitachi424Protocol *Hitachi424_,
                           const uint8_t button);
void hitachiAc424SetSwingVToggle(Hitachi424Protocol *Hitachi424_,
                                 const bool on);
bool hitachiAc424GetSwingVToggle(Hitachi424Protocol *Hitachi424_);
void hitachiAc424SetMode(Hitachi424Protocol *Hitachi424_, const uint8_t mode);
uint8_t hitachiAc424GetMode(Hitachi424Protocol *Hitachi424_);
void hitachiAc424GetRaw(Hitachi424Protocol *Hitachi424_, uint8_t *output);
void hitachiAc424SetRaw(Hitachi424Protocol *Hitachi424_,
                        const uint8_t new_code[], const uint16_t length);
uint8_t hitachiAc424ConvertMode(const opmode_t mode);
uint8_t hitachiAc424ConvertFan(const fanspeed_t speed);
opmode_t hitachiAc424ToCommonMode(const uint8_t mode);
fanspeed_t hitachiAc424ToCommonFanSpeed(const uint8_t speed);
state_t hitachiAc424ToCommon(Hitachi424Protocol *Hitachi424_);
void hitachiAc424ToString(Hitachi424Protocol *Hitachi424_, char *buf, size_t cap);
void hitachiAc424ToStringInner(Hitachi424Protocol *Hitachi424_,
                               char *buf, size_t cap);

typedef struct {
  uint8_t raw[kHitachiAc3StateLength];
} Hitachi3Protocol;

void IRHitachiAc3(ir_send_ctx_t *sctx, Hitachi3Protocol *Hitachi3_, const uint16_t pin,
                  const bool inverted, const bool use_modulation);
void hitachiAc3StateReset(Hitachi3Protocol *Hitachi3_);
void hitachiAc3Send(ir_send_ctx_t *sctx, Hitachi3Protocol *Hitachi3_, const uint16_t repeat);
void hitachiAc3Begin(void);
void hitachiAc3GetRaw(Hitachi3Protocol *Hitachi3_, uint8_t *output);
void hitachiAc3SetRaw(Hitachi3Protocol *Hitachi3_, const uint8_t new_code[],
                      const uint16_t length);
bool hitachiAc3HasInvertedStates(const uint8_t state[], const uint16_t length);

void IRHitachiAc344(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t pin,
                    const bool inverted, const bool use_modulation);
void hitachiAc344StateReset(Hitachi424Protocol *Hitachi424_);
void hitachiAc344SetRaw(Hitachi424Protocol *Hitachi424_,
                        const uint8_t new_code[], const uint16_t length);
state_t hitachiAc344ToCommon(Hitachi424Protocol *Hitachi424_);
void hitachiAc344Send(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t repeat);
void hitachiAc344SetSwingV(Hitachi424Protocol *Hitachi424_, const bool on);
bool hitachiAc344GetSwingV(Hitachi424Protocol *Hitachi424_);
void hitachiAc344SetSwingH(Hitachi424Protocol *Hitachi424_,
                           const uint8_t position);
uint8_t hitachiAc344GetSwingH(Hitachi424Protocol *Hitachi424_);
uint8_t hitachiAc344ConvertSwingH(const swingh_t position);
swingh_t hitachiAc344ToCommonSwingH(const uint8_t pos);
void hitachiAc344ToString(Hitachi424Protocol *Hitachi424_, char *buf, size_t cap);

void IRHitachiAc264(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t pin,
                    const bool inverted, const bool use_modulation);
void hitachiAc264StateReset(Hitachi424Protocol *Hitachi424_);
void hitachiAc264SetRaw(Hitachi424Protocol *Hitachi424_,
                        const uint8_t new_code[], const uint16_t length);
void hitachiAc264SetFan(Hitachi424Protocol *Hitachi424_, const uint8_t speed);
uint8_t hitachiAc264ConvertFan(const fanspeed_t speed);
fanspeed_t hitachiAc264ToCommonFanSpeed(const uint8_t speed);
state_t hitachiAc264ToCommon(Hitachi424Protocol *Hitachi424_);
void hitachiAc264Send(ir_send_ctx_t *sctx, Hitachi424Protocol *Hitachi424_, const uint16_t repeat);
void hitachiAc264ToString(Hitachi424Protocol *Hitachi424_, char *buf, size_t cap);

void IRHitachiAc296(ir_send_ctx_t *sctx, HitachiAC296Protocol *Hitachi296_, const uint16_t pin,
                    const bool inverted, const bool use_modulation);
void hitachiAc296StateReset(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296Send(ir_send_ctx_t *sctx, HitachiAC296Protocol *Hitachi296_,
                      const uint16_t repeat);
void hitachiAc296Begin(void);
void hitachiAc296On(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296Off(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296SetPower(HitachiAC296Protocol *Hitachi296_, const bool on);
bool hitachiAc296GetPower(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296SetTemp(HitachiAC296Protocol *Hitachi296_,
                         const uint8_t temp);
uint8_t hitachiAc296GetTemp(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296SetFan(HitachiAC296Protocol *Hitachi296_,
                        const uint8_t speed);
uint8_t hitachiAc296GetFan(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296SetMode(HitachiAC296Protocol *Hitachi296_,
                         const uint8_t mode);
uint8_t hitachiAc296GetMode(HitachiAC296Protocol *Hitachi296_);
bool hitachiAc296HasInvertedStates(const uint8_t state[], const uint16_t length);
void hitachiAc296GetRaw(HitachiAC296Protocol *Hitachi296_, uint8_t *output);
void hitachiAc296SetRaw(HitachiAC296Protocol *Hitachi296_,
                        const uint8_t new_code[], const uint16_t length);
uint8_t hitachiAc296ConvertMode(const opmode_t mode);
uint8_t hitachiAc296ConvertFan(const fanspeed_t speed);
opmode_t hitachiAc296ToCommonMode(const uint8_t mode);
fanspeed_t hitachiAc296ToCommonFanSpeed(const uint8_t speed);
state_t hitachiAc296ToCommon(HitachiAC296Protocol *Hitachi296_);
void hitachiAc296ToString(HitachiAC296Protocol *Hitachi296_, char *buf, size_t cap);

#endif
