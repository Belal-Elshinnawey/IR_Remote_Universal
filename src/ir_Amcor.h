// Copyright 2019 David Conran

// Supports:
//   Brand: Amcor,  Model: ADR-853H A/C
//   Brand: Amcor,  Model: TAC-495 remote
//   Brand: Amcor,  Model: TAC-444 remote

#ifndef IR_AMCOR_H_
#define IR_AMCOR_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kAmcorStateLength];
  struct {

    uint8_t       :8;

    uint8_t Mode  :3;
    uint8_t       :1;
    uint8_t Fan   :3;
    uint8_t       :1;

    uint8_t       :1;
    uint8_t Temp  :6;
    uint8_t       :1;

    uint8_t       :8;

    uint8_t       :8;

    uint8_t       :4;
    uint8_t Power :4;

    uint8_t Max   :2;
    uint8_t       :4;
    uint8_t Vent  :2;

    uint8_t Sum   :8;
  };
}AmcorProtocol;

#define kAmcorFanMin  0b001
#define kAmcorFanMed  0b010
#define kAmcorFanMax  0b011
#define kAmcorFanAuto 0b100

#define kAmcorCool 0b001
#define kAmcorHeat 0b010
#define kAmcorFan  0b011
#define kAmcorDry  0b100
#define kAmcorAuto 0b101

#define kAmcorMinTemp 12
#define kAmcorMaxTemp 32

#define kAmcorPowerOn  0b0011
#define kAmcorPowerOff 0b1100

#define kAmcorMax 0b11

#define kAmcorVentOn 0b11

  void IRAmcorAc(ir_send_ctx_t *sctx, AmcorProtocol *Amcor_, const uint16_t pin, const bool inverted,
                 const bool use_modulation);
  void amcorStateReset(AmcorProtocol *Amcor_);
  void amcorSend(ir_send_ctx_t *sctx, AmcorProtocol *Amcor_, const uint16_t repeat);
  void amcorBegin(void);
  uint8_t amcorCalcChecksum(const uint8_t state[], const uint16_t length);
  bool amcorValidChecksum(const uint8_t state[], const uint16_t length);
  void amcorSetPower(AmcorProtocol *Amcor_, const bool state);
  bool amcorGetPower(AmcorProtocol *Amcor_);
  void amcorOn(AmcorProtocol *Amcor_);
  void amcorOff(AmcorProtocol *Amcor_);
  void amcorSetTemp(AmcorProtocol *Amcor_, const uint8_t temp);
  uint8_t amcorGetTemp(AmcorProtocol *Amcor_);
  void amcorSetMax(AmcorProtocol *Amcor_, const bool on);
  bool amcorGetMax(AmcorProtocol *Amcor_);
  void amcorSetFan(AmcorProtocol *Amcor_, const uint8_t speed);
  uint8_t amcorGetFan(AmcorProtocol *Amcor_);
  void amcorSetMode(AmcorProtocol *Amcor_, const uint8_t mode);
  uint8_t amcorGetMode(AmcorProtocol *Amcor_);
  void amcorGetRaw(AmcorProtocol *Amcor_, uint8_t *output);
  void amcorSetRaw(AmcorProtocol *Amcor_, const uint8_t state[]);
  uint8_t amcorConvertMode(const opmode_t mode);
  uint8_t amcorConvertFan(const fanspeed_t speed);
  opmode_t amcorToCommonMode(const uint8_t mode);
  fanspeed_t amcorToCommonFanSpeed(const uint8_t speed);
  state_t amcorToCommon(AmcorProtocol *Amcor_);
  void amcorToString(AmcorProtocol *Amcor_, char *buf, size_t cap);

  void amcorChecksum(AmcorProtocol *Amcor_);

#endif
