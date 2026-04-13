// Copyright 2020 David Conran

// Supports:
//   Brand: Airwell,  Model: RC08W remote
//   Brand: Airwell,  Model: RC04 remote
//   Brand: Airwell,  Model: DLS 21 DCI R410 AW A/C

#ifndef IR_AIRWELL_H_
#define IR_AIRWELL_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint64_t raw;
  struct {
    uint64_t            :19;
    uint64_t Temp       :4;
    uint64_t            :5;
    uint64_t Fan        :2;
    uint64_t Mode       :3;
    uint64_t PowerToggle:1;
    uint64_t            :0;
  };
}AirwellProtocol;

#define kAirwellKnownGoodState 0x140500002ULL

#define kAirwellMinTemp 16
#define kAirwellMaxTemp 30

#define kAirwellFanLow    0
#define kAirwellFanMedium 1
#define kAirwellFanHigh   2
#define kAirwellFanAuto   3

#define kAirwellCool 1
#define kAirwellHeat 2
#define kAirwellAuto 3
#define kAirwellDry  4
#define kAirwellFan  5

  void IRAirwellAc(ir_send_ctx_t *sctx, AirwellProtocol *Airwell_, const uint16_t pin,
                   const bool inverted, const bool use_modulation);
  void airwellStateReset(AirwellProtocol *Airwell_);
  void airwellSend(ir_send_ctx_t *sctx, AirwellProtocol *Airwell_, const uint16_t repeat);
  void airwellBegin(void);
  void airwellSetPowerToggle(AirwellProtocol *Airwell_, const bool on);
  bool airwellGetPowerToggle(AirwellProtocol *Airwell_);
  void airwellSetTemp(AirwellProtocol *Airwell_, const uint8_t temp);
  uint8_t airwellGetTemp(AirwellProtocol *Airwell_);
  void airwellSetFan(AirwellProtocol *Airwell_, const uint8_t speed);
  uint8_t airwellGetFan(AirwellProtocol *Airwell_);
  void airwellSetMode(AirwellProtocol *Airwell_, const uint8_t mode);
  uint8_t airwellGetMode(AirwellProtocol *Airwell_);
  uint64_t airwellGetRaw(AirwellProtocol *Airwell_);
  void airwellSetRaw(AirwellProtocol *Airwell_, const uint64_t state);
  uint8_t airwellConvertMode(const opmode_t mode);
  uint8_t airwellConvertFan(const fanspeed_t speed);
  opmode_t airwellToCommonMode(const uint8_t mode);
  fanspeed_t airwellToCommonFanSpeed(const uint8_t speed);
  state_t airwellToCommon(AirwellProtocol *Airwell_, const state_t *prev);
  void airwellToString(AirwellProtocol *Airwell_, char *buf, size_t cap);

#endif
