// Copyright 2021 David Conran (crankyoldgit)
// Supports:
//   Brand: Airton,  Model: SMVH09B-2A2A3NH ref. 409730 A/C
//   Brand: Airton,  Model: RD1A1 remote

#ifndef IR_AIRTON_H_
#define IR_AIRTON_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint64_t raw;
  struct {

    uint16_t Header   :16;

    uint8_t Mode      :3;
    uint8_t Power     :1;
    uint8_t Fan       :3;
    uint8_t Turbo     :1;

    uint8_t Temp      :4;
    uint8_t           :4;

    uint8_t SwingV    :1;
    uint8_t           :7;

    uint8_t Econo     :1;
    uint8_t Sleep     :1;
    uint8_t NotAutoOn :1;
    uint8_t           :1;
    uint8_t HeatOn    :1;
    uint8_t           :1;
    uint8_t Health    :1;
    uint8_t Light     :1;

    uint8_t Sum       :8;
  };
}AirtonProtocol;

#define kAirtonAuto    0
#define kAirtonCool    1
#define kAirtonDry     2
#define kAirtonFan     3
#define kAirtonHeat    4

#define kAirtonFanAuto 0
#define kAirtonFanMin  1
#define kAirtonFanLow  2
#define kAirtonFanMed  3
#define kAirtonFanHigh 4
#define kAirtonFanMax  5

#define kAirtonMinTemp 16
#define kAirtonMaxTemp 25

  void IRAirtonAc(ir_send_ctx_t *sctx, AirtonProtocol *Airton_, const uint16_t pin, const bool inverted,
                  const bool use_modulation);
  void airtonStateReset(AirtonProtocol *Airton_);
  void airtonSend(ir_send_ctx_t *sctx, AirtonProtocol *Airton_, const uint16_t repeat);
  void airtonBegin(void);
  void airtonOn(AirtonProtocol *Airton_);
  void airtonOff(AirtonProtocol *Airton_);
  void airtonSetPower(AirtonProtocol *Airton_, const bool on);
  bool airtonGetPower(AirtonProtocol *Airton_);
  void airtonSetTemp(AirtonProtocol *Airton_, const uint8_t degrees);
  uint8_t airtonGetTemp(AirtonProtocol *Airton_);
  void airtonSetFan(AirtonProtocol *Airton_, const uint8_t speed);
  uint8_t airtonGetFan(AirtonProtocol *Airton_);
  void airtonSetMode(AirtonProtocol *Airton_, const uint8_t mode);
  uint8_t airtonGetMode(AirtonProtocol *Airton_);
  uint64_t airtonGetRaw(AirtonProtocol *Airton_);
  void airtonSetRaw(AirtonProtocol *Airton_, const uint64_t state);
  void airtonSetLight(AirtonProtocol *Airton_, const bool on);
  bool airtonGetLight(AirtonProtocol *Airton_);
  void airtonSetEcono(AirtonProtocol *Airton_, const bool on);
  bool airtonGetEcono(AirtonProtocol *Airton_);
  void airtonSetTurbo(AirtonProtocol *Airton_, const bool on);
  bool airtonGetTurbo(AirtonProtocol *Airton_);
  void airtonSetHealth(AirtonProtocol *Airton_, const bool on);
  bool airtonGetHealth(AirtonProtocol *Airton_);
  void airtonSetSleep(AirtonProtocol *Airton_, const bool on);
  bool airtonGetSleep(AirtonProtocol *Airton_);
  void airtonSetSwingV(AirtonProtocol *Airton_, const bool on);
  bool airtonGetSwingV(AirtonProtocol *Airton_);
  bool airtonValidChecksum(const uint64_t data);
  uint8_t airtonCalcChecksum(const uint64_t data);
  uint8_t airtonConvertMode(const opmode_t mode);
  uint8_t airtonConvertFan(const fanspeed_t speed);
  opmode_t airtonToCommonMode(const uint8_t mode);
  fanspeed_t airtonToCommonFanSpeed(const uint8_t speed);
  state_t airtonToCommon(AirtonProtocol *Airton_);
  void airtonToString(AirtonProtocol *Airton_, char *buf, size_t cap);

  void airtonChecksum(AirtonProtocol *Airton_);

#endif
