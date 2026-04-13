// Copyright 2020-2021 David Conran
#ifndef IR_SANYO_H_
#define IR_SANYO_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[9];
  struct {

    uint8_t :8;

    uint8_t Temp :5;
    uint8_t      :3;

    uint8_t SensorTemp :5;
    uint8_t Sensor     :1;
    uint8_t Beep       :1;
    uint8_t            :1;

    uint8_t OffHour :4;
    uint8_t         :4;

    uint8_t Fan      :2;
    uint8_t OffTimer :1;
    uint8_t          :1;
    uint8_t Mode     :3;
    uint8_t          :1;

    uint8_t SwingV :3;
    uint8_t        :3;
    uint8_t Power  :2;

    uint8_t       :3;
    uint8_t Sleep :1;
    uint8_t       :4;

    uint8_t :8;

    uint8_t Sum :8;
  };
} SanyoProtocol;

typedef union {
  uint8_t raw[11];
  struct {

    uint8_t                  :8;
    uint8_t                  :8;

    uint8_t Fan              :2;
    uint8_t                  :2;
    uint8_t Mode             :3;
    uint8_t Power            :1;

    uint8_t Temp             :5;
    uint8_t Filter           :1;
    uint8_t SwingV           :1;
    uint8_t                  :1;

    uint8_t ClockSecs        :8;

    uint8_t ClockMins        :8;

    uint8_t ClockHrs         :8;

    uint8_t                  :8;
    uint8_t                  :8;
    uint8_t                  :8;

    uint8_t                  :3;
    uint8_t Turbo            :1;
    uint8_t EnableStartTimer :1;
    uint8_t EnableStopTimer  :1;
    uint8_t Sleep            :1;
    uint8_t                  :1;
  };
} SanyoAc88Protocol;

#define kSanyoAcTempMin   16
#define kSanyoAcTempMax   30
#define kSanyoAcTempDelta 4
#define kSanyoAcHourMax   15

#define kSanyoAcHeat 1
#define kSanyoAcCool 2
#define kSanyoAcDry  3
#define kSanyoAcAuto 4

#define kSanyoAcFanAuto   0
#define kSanyoAcFanHigh   1
#define kSanyoAcFanLow    2
#define kSanyoAcFanMedium 3

#define kSanyoAcPowerOff 0x1
#define kSanyoAcPowerOn  0x2

#define kSanyoAcSwingVAuto        0
#define kSanyoAcSwingVLowest      2
#define kSanyoAcSwingVLow         3
#define kSanyoAcSwingVLowerMiddle 4
#define kSanyoAcSwingVUpperMiddle 5
#define kSanyoAcSwingVHigh        6
#define kSanyoAcSwingVHighest     7

#define kSanyoAc88Auto     0
#define kSanyoAc88FeelCool 1
#define kSanyoAc88Cool     2
#define kSanyoAc88FeelHeat 3
#define kSanyoAc88Heat     4
#define kSanyoAc88Fan      5

#define kSanyoAc88TempMin 10
#define kSanyoAc88TempMax 30

#define kSanyoAc88FanAuto   0
#define kSanyoAc88FanLow    1
#define kSanyoAc88FanMedium 2
#define kSanyoAc88FanHigh   3

#define kSanyoAc88ExtraTolerance  5
#define kSanyoAc152ExtraTolerance 13

void sendSanyoLC7461(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);
bool decodeSanyoLC7461(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);
void sendSanyoAc(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                 const uint16_t repeat);
bool decodeSanyoAc(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);
void sendSanyoAc88(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                   const uint16_t repeat);
bool decodeSanyoAc88(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);
void sendSanyoAc152(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
bool decodeSanyoAc152(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);

void sanyoAcStateReset(SanyoProtocol *Sanyo_);
void sanyoAcBegin(void);
void sanyoAcSend(ir_send_ctx_t *sctx, SanyoProtocol *Sanyo_, const uint16_t repeat);
void sanyoAcGetRaw(SanyoProtocol *Sanyo_, uint8_t *output);
void sanyoAcSetRaw(SanyoProtocol *Sanyo_, const uint8_t newState[]);
uint8_t sanyoAcCalcChecksum(const uint8_t state[], const uint16_t length);
bool sanyoAcValidChecksum(const uint8_t state[], const uint16_t length);
void sanyoAcOn(SanyoProtocol *Sanyo_);
void sanyoAcOff(SanyoProtocol *Sanyo_);
void sanyoAcSetPower(SanyoProtocol *Sanyo_, const bool on);
bool sanyoAcGetPower(SanyoProtocol *Sanyo_);
uint8_t sanyoAcGetMode(SanyoProtocol *Sanyo_);
void sanyoAcSetMode(SanyoProtocol *Sanyo_, const uint8_t mode);
void sanyoAcSetTemp(SanyoProtocol *Sanyo_, const uint8_t degrees);
uint8_t sanyoAcGetTemp(SanyoProtocol *Sanyo_);
void sanyoAcSetSensorTemp(SanyoProtocol *Sanyo_, const uint8_t degrees);
uint8_t sanyoAcGetSensorTemp(SanyoProtocol *Sanyo_);
void sanyoAcSetFan(SanyoProtocol *Sanyo_, const uint8_t speed);
uint8_t sanyoAcGetFan(SanyoProtocol *Sanyo_);
uint8_t sanyoAcGetSwingV(SanyoProtocol *Sanyo_);
void sanyoAcSetSwingV(SanyoProtocol *Sanyo_, const uint8_t setting);
void sanyoAcSetSleep(SanyoProtocol *Sanyo_, const bool on);
bool sanyoAcGetSleep(SanyoProtocol *Sanyo_);
void sanyoAcSetSensor(SanyoProtocol *Sanyo_, const bool location);
bool sanyoAcGetSensor(SanyoProtocol *Sanyo_);
void sanyoAcSetBeep(SanyoProtocol *Sanyo_, const bool on);
bool sanyoAcGetBeep(SanyoProtocol *Sanyo_);
uint16_t sanyoAcGetOffTimer(SanyoProtocol *Sanyo_);
void sanyoAcSetOffTimer(SanyoProtocol *Sanyo_, const uint16_t mins);
uint8_t sanyoAcConvertMode(const opmode_t mode);
uint8_t sanyoAcConvertFan(const fanspeed_t speed);
uint8_t sanyoAcConvertSwingV(const swingv_t position);
opmode_t sanyoAcToCommonMode(const uint8_t mode);
fanspeed_t sanyoAcToCommonFanSpeed(const uint8_t speed);
swingv_t sanyoAcToCommonSwingV(const uint8_t setting);
state_t sanyoAcToCommon(SanyoProtocol *Sanyo_);
void sanyoAcToString(SanyoProtocol *Sanyo_, char *buf, size_t cap);

void sanyoAc88StateReset(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88Begin(void);
void sanyoAc88Send(ir_send_ctx_t *sctx, SanyoAc88Protocol *SanyoAc88_, const uint16_t repeat);
void sanyoAc88GetRaw(SanyoAc88Protocol *SanyoAc88_, uint8_t *output);
void sanyoAc88SetRaw(SanyoAc88Protocol *SanyoAc88_, const uint8_t newState[]);
void sanyoAc88On(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88Off(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetPower(SanyoAc88Protocol *SanyoAc88_, const bool on);
bool sanyoAc88GetPower(SanyoAc88Protocol *SanyoAc88_);
uint8_t sanyoAc88GetMode(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetMode(SanyoAc88Protocol *SanyoAc88_, const uint8_t mode);
void sanyoAc88SetTemp(SanyoAc88Protocol *SanyoAc88_, const uint8_t degrees);
uint8_t sanyoAc88GetTemp(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetFan(SanyoAc88Protocol *SanyoAc88_, const uint8_t speed);
uint8_t sanyoAc88GetFan(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetSwingV(SanyoAc88Protocol *SanyoAc88_, const bool on);
bool sanyoAc88GetSwingV(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetTurbo(SanyoAc88Protocol *SanyoAc88_, const bool on);
bool sanyoAc88GetTurbo(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetFilter(SanyoAc88Protocol *SanyoAc88_, const bool on);
bool sanyoAc88GetFilter(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetSleep(SanyoAc88Protocol *SanyoAc88_, const bool on);
bool sanyoAc88GetSleep(SanyoAc88Protocol *SanyoAc88_);
uint16_t sanyoAc88GetClock(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88SetClock(SanyoAc88Protocol *SanyoAc88_,
                       const uint16_t mins_since_midnight);
uint8_t sanyoAc88ConvertMode(const opmode_t mode);
uint8_t sanyoAc88ConvertFan(const fanspeed_t speed);
opmode_t sanyoAc88ToCommonMode(const uint8_t mode);
fanspeed_t sanyoAc88ToCommonFanSpeed(const uint8_t speed);
state_t sanyoAc88ToCommon(SanyoAc88Protocol *SanyoAc88_);
void sanyoAc88ToString(SanyoAc88Protocol *SanyoAc88_, char *buf, size_t cap);

#endif
