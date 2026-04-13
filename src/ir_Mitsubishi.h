// Copyright 2009 Ken Shirriff
// Copyright 2017-2021 David Conran
// Copyright 2019 Mark Kuchel
#ifndef IR_MITSUBISHI_H_
#define IR_MITSUBISHI_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kMitsubishiACStateLength];
  struct {

    uint8_t pad0[5];

    uint8_t              :5;
    uint8_t Power        :1;
    uint8_t              :2;

    uint8_t              :3;
    uint8_t Mode         :3;
    uint8_t ISee         :1;
    uint8_t              :1;

    uint8_t Temp         :4;
    uint8_t HalfDegree   :1;
    uint8_t              :3;

    uint8_t              :4;
    uint8_t WideVane     :4;

    uint8_t Fan          :3;
    uint8_t Vane         :3;
    uint8_t VaneBit      :1;
    uint8_t FanAuto      :1;

    uint8_t Clock        :8;

    uint8_t StopClock    :8;

    uint8_t StartClock   :8;

    uint8_t Timer        :3;
    uint8_t WeeklyTimer  :1;
    uint8_t              :4;

    uint8_t              :5;
    uint8_t Ecocool      :1;
    uint8_t              :2;

    uint8_t DirectIndirect:2;
    uint8_t AbsenseDetect :1;
    uint8_t              :2;
    uint8_t iSave10C     :1;
    uint8_t              :2;

    uint8_t              :1;
    uint8_t NaturalFlow  :1;
    uint8_t              :1;
    uint8_t VaneLeft     :3;
    uint8_t              :2;

    uint8_t Sum          :8;
  };
} MitsubishiProtocol;

typedef union {
  uint8_t raw[kMitsubishi136StateLength];
  struct {

    uint8_t pad[5];

    uint8_t              :6;
    uint8_t Power        :1;
    uint8_t              :1;

    uint8_t Mode         :3;
    uint8_t              :1;
    uint8_t Temp         :4;

    uint8_t              :1;
    uint8_t Fan          :2;
    uint8_t              :1;
    uint8_t SwingV       :4;
  };
} Mitsubishi136Protocol;

typedef union {
  uint8_t raw[kMitsubishi112StateLength];
  struct {

    uint8_t pad0[5];

    uint8_t              :2;
    uint8_t Power        :1;
    uint8_t              :5;

    uint8_t Mode         :3;
    uint8_t              :5;

    uint8_t Temp         :4;
    uint8_t              :4;

    uint8_t Fan          :3;
    uint8_t SwingV       :3;
    uint8_t              :2;

    uint8_t pad1[3];

    uint8_t              :2;
    uint8_t SwingH       :4;
    uint8_t              :2;

    uint8_t Sum          :8;
  };
} Mitsubishi112Protocol;

#define kMitsubishiAcAuto              0b100
#define kMitsubishiAcCool              0b011
#define kMitsubishiAcDry               0b010
#define kMitsubishiAcHeat              0b001
#define kMitsubishiAcFan               0b111
#define kMitsubishiAcFanAuto           0
#define kMitsubishiAcFanMax            5
#define kMitsubishiAcFanRealMax        4
#define kMitsubishiAcFanSilent         6
#define kMitsubishiAcFanQuiet          kMitsubishiAcFanSilent
#define kMitsubishiAcMinTemp           16.0f
#define kMitsubishiAcMaxTemp           31.0f
#define kMitsubishiAcVaneAuto          0b000
#define kMitsubishiAcVaneHighest       0b001
#define kMitsubishiAcVaneHigh          0b010
#define kMitsubishiAcVaneMiddle        0b011
#define kMitsubishiAcVaneLow           0b100
#define kMitsubishiAcVaneLowest        0b101
#define kMitsubishiAcVaneSwing         0b111
#define kMitsubishiAcVaneAutoMove      kMitsubishiAcVaneSwing
#define kMitsubishiAcWideVaneLeftMax   0b0001
#define kMitsubishiAcWideVaneLeft      0b0010
#define kMitsubishiAcWideVaneMiddle    0b0011
#define kMitsubishiAcWideVaneRight     0b0100
#define kMitsubishiAcWideVaneRightMax  0b0101
#define kMitsubishiAcWideVaneWide      0b0110
#define kMitsubishiAcWideVaneAuto      0b1000
#define kMitsubishiAcDirectOff         0b00
#define kMitsubishiAcIndirect          0b01
#define kMitsubishiAcDirect            0b11
#define kMitsubishiAcNoTimer           0
#define kMitsubishiAcStartTimer        5
#define kMitsubishiAcStopTimer         3
#define kMitsubishiAcStartStopTimer    7

#define kMitsubishi136PowerByte        5
#define kMitsubishi136MinTemp          17
#define kMitsubishi136MaxTemp          30
#define kMitsubishi136Fan              0b000
#define kMitsubishi136Cool             0b001
#define kMitsubishi136Heat             0b010
#define kMitsubishi136Auto             0b011
#define kMitsubishi136Dry              0b101
#define kMitsubishi136SwingVLowest     0b0000
#define kMitsubishi136SwingVLow        0b0001
#define kMitsubishi136SwingVHigh       0b0010
#define kMitsubishi136SwingVHighest    0b0011
#define kMitsubishi136SwingVAuto       0b1100
#define kMitsubishi136FanMin           0b00
#define kMitsubishi136FanLow           0b01
#define kMitsubishi136FanMed           0b10
#define kMitsubishi136FanMax           0b11
#define kMitsubishi136FanQuiet         kMitsubishi136FanMin

#define kMitsubishi112Cool             0b011
#define kMitsubishi112Heat             0b001
#define kMitsubishi112Auto             0b111
#define kMitsubishi112Dry              0b010
#define kMitsubishi112MinTemp          16
#define kMitsubishi112MaxTemp          31
#define kMitsubishi112FanMin           0b010
#define kMitsubishi112FanLow           0b011
#define kMitsubishi112FanMed           0b101
#define kMitsubishi112FanMax           0b000
#define kMitsubishi112FanQuiet         kMitsubishi112FanMin
#define kMitsubishi112SwingVLowest     0b101
#define kMitsubishi112SwingVLow        0b100
#define kMitsubishi112SwingVMiddle     0b011
#define kMitsubishi112SwingVHigh       0b010
#define kMitsubishi112SwingVHighest    0b001
#define kMitsubishi112SwingVAuto       0b111
#define kMitsubishi112SwingHLeftMax    0b0001
#define kMitsubishi112SwingHLeft       0b0010
#define kMitsubishi112SwingHMiddle     0b0011
#define kMitsubishi112SwingHRight      0b0100
#define kMitsubishi112SwingHRightMax   0b0101
#define kMitsubishi112SwingHWide       0b1000
#define kMitsubishi112SwingHAuto       0b1100

void IRMitsubishiAC(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                    const bool use_modulation);
void mitsubishiAcStateReset(MitsubishiProtocol *Mitsubishi_);
bool mitsubishiAcValidChecksum(const uint8_t *data);
void mitsubishiAcSend(ir_send_ctx_t *sctx, MitsubishiProtocol *Mitsubishi_, const uint16_t repeat);
void mitsubishiAcBegin(void);
void mitsubishiAcOn(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcOff(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetPower(MitsubishiProtocol *Mitsubishi_, const bool on);
bool mitsubishiAcGetPower(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetTemp(MitsubishiProtocol *Mitsubishi_, const float degrees);
float mitsubishiAcGetTemp(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetFan(MitsubishiProtocol *Mitsubishi_, const uint8_t speed);
uint8_t mitsubishiAcGetFan(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetMode(MitsubishiProtocol *Mitsubishi_, const uint8_t mode);
uint8_t mitsubishiAcGetMode(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetISave10C(MitsubishiProtocol *Mitsubishi_, const bool state);
bool mitsubishiAcGetISave10C(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetISee(MitsubishiProtocol *Mitsubishi_, const bool state);
bool mitsubishiAcGetISee(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetDirectIndirect(MitsubishiProtocol *Mitsubishi_, const uint8_t position);
uint8_t mitsubishiAcGetDirectIndirect(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetEcocool(MitsubishiProtocol *Mitsubishi_, const bool state);
bool mitsubishiAcGetEcocool(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetAbsenseDetect(MitsubishiProtocol *Mitsubishi_, const bool state);
bool mitsubishiAcGetAbsenseDetect(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetNaturalFlow(MitsubishiProtocol *Mitsubishi_, const bool state);
bool mitsubishiAcGetNaturalFlow(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetVane(MitsubishiProtocol *Mitsubishi_, const uint8_t position);
uint8_t mitsubishiAcGetVane(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetVaneLeft(MitsubishiProtocol *Mitsubishi_, const uint8_t position);
uint8_t mitsubishiAcGetVaneLeft(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetWideVane(MitsubishiProtocol *Mitsubishi_, const uint8_t position);
uint8_t mitsubishiAcGetWideVane(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcGetRaw(MitsubishiProtocol *Mitsubishi_, uint8_t *output);
void mitsubishiAcSetRaw(MitsubishiProtocol *Mitsubishi_, const uint8_t *data);
uint8_t mitsubishiAcGetClock(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetClock(MitsubishiProtocol *Mitsubishi_, const uint8_t clock);
uint8_t mitsubishiAcGetStartClock(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetStartClock(MitsubishiProtocol *Mitsubishi_, const uint8_t clock);
uint8_t mitsubishiAcGetStopClock(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetStopClock(MitsubishiProtocol *Mitsubishi_, const uint8_t clock);
uint8_t mitsubishiAcGetTimer(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetTimer(MitsubishiProtocol *Mitsubishi_, const uint8_t timer);
bool mitsubishiAcGetWeeklyTimerEnabled(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcSetWeeklyTimerEnabled(MitsubishiProtocol *Mitsubishi_, const bool on);
uint8_t mitsubishiAcConvertMode(const opmode_t mode);
uint8_t mitsubishiAcConvertFan(const fanspeed_t speed);
uint8_t mitsubishiAcConvertSwingV(const swingv_t position);
uint8_t mitsubishiAcConvertSwingH(const swingh_t position);
opmode_t mitsubishiAcToCommonMode(const uint8_t mode);
fanspeed_t mitsubishiAcToCommonFanSpeed(const uint8_t speed);
swingv_t mitsubishiAcToCommonSwingV(const uint8_t pos);
swingh_t mitsubishiAcToCommonSwingH(const uint8_t pos);
state_t mitsubishiAcToCommon(MitsubishiProtocol *Mitsubishi_);
void mitsubishiAcToString(MitsubishiProtocol *Mitsubishi_, char *buf, size_t cap);

void IRMitsubishi136(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                     const bool use_modulation);
void mitsubishi136StateReset(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136Send(ir_send_ctx_t *sctx, Mitsubishi136Protocol *Mitsubishi136_, const uint16_t repeat);
void mitsubishi136Begin(void);
bool mitsubishi136ValidChecksum(const uint8_t *data, const uint16_t len);
void mitsubishi136On(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136Off(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136SetPower(Mitsubishi136Protocol *Mitsubishi136_, const bool on);
bool mitsubishi136GetPower(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136SetTemp(Mitsubishi136Protocol *Mitsubishi136_, const uint8_t degrees);
uint8_t mitsubishi136GetTemp(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136SetFan(Mitsubishi136Protocol *Mitsubishi136_, const uint8_t speed);
uint8_t mitsubishi136GetFan(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136SetMode(Mitsubishi136Protocol *Mitsubishi136_, const uint8_t mode);
uint8_t mitsubishi136GetMode(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136SetSwingV(Mitsubishi136Protocol *Mitsubishi136_, const uint8_t position);
uint8_t mitsubishi136GetSwingV(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136SetQuiet(Mitsubishi136Protocol *Mitsubishi136_, const bool on);
bool mitsubishi136GetQuiet(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136GetRaw(Mitsubishi136Protocol *Mitsubishi136_, uint8_t *output);
void mitsubishi136SetRaw(Mitsubishi136Protocol *Mitsubishi136_, const uint8_t *data);
uint8_t mitsubishi136ConvertMode(const opmode_t mode);
uint8_t mitsubishi136ConvertFan(const fanspeed_t speed);
uint8_t mitsubishi136ConvertSwingV(const swingv_t position);
opmode_t mitsubishi136ToCommonMode(const uint8_t mode);
fanspeed_t mitsubishi136ToCommonFanSpeed(const uint8_t speed);
swingv_t mitsubishi136ToCommonSwingV(const uint8_t pos);
state_t mitsubishi136ToCommon(Mitsubishi136Protocol *Mitsubishi136_);
void mitsubishi136ToString(Mitsubishi136Protocol *Mitsubishi136_, char *buf, size_t cap);

void IRMitsubishi112(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                     const bool use_modulation);
void mitsubishi112StateReset(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112Send(ir_send_ctx_t *sctx, Mitsubishi112Protocol *Mitsubishi112_, const uint16_t repeat);
void mitsubishi112Begin(void);
void mitsubishi112On(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112Off(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetPower(Mitsubishi112Protocol *Mitsubishi112_, const bool on);
bool mitsubishi112GetPower(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetTemp(Mitsubishi112Protocol *Mitsubishi112_, const uint8_t degrees);
uint8_t mitsubishi112GetTemp(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetFan(Mitsubishi112Protocol *Mitsubishi112_, const uint8_t speed);
uint8_t mitsubishi112GetFan(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetMode(Mitsubishi112Protocol *Mitsubishi112_, const uint8_t mode);
uint8_t mitsubishi112GetMode(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetSwingV(Mitsubishi112Protocol *Mitsubishi112_, const uint8_t position);
uint8_t mitsubishi112GetSwingV(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetSwingH(Mitsubishi112Protocol *Mitsubishi112_, const uint8_t position);
uint8_t mitsubishi112GetSwingH(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112SetQuiet(Mitsubishi112Protocol *Mitsubishi112_, const bool on);
bool mitsubishi112GetQuiet(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112GetRaw(Mitsubishi112Protocol *Mitsubishi112_, uint8_t *output);
void mitsubishi112SetRaw(Mitsubishi112Protocol *Mitsubishi112_, const uint8_t *data);
uint8_t mitsubishi112ConvertMode(const opmode_t mode);
uint8_t mitsubishi112ConvertFan(const fanspeed_t speed);
uint8_t mitsubishi112ConvertSwingV(const swingv_t position);
uint8_t mitsubishi112ConvertSwingH(const swingh_t position);
opmode_t mitsubishi112ToCommonMode(const uint8_t mode);
fanspeed_t mitsubishi112ToCommonFanSpeed(const uint8_t speed);
swingv_t mitsubishi112ToCommonSwingV(const uint8_t pos);
swingh_t mitsubishi112ToCommonSwingH(const uint8_t pos);
state_t mitsubishi112ToCommon(Mitsubishi112Protocol *Mitsubishi112_);
void mitsubishi112ToString(Mitsubishi112Protocol *Mitsubishi112_, char *buf, size_t cap);

#endif
