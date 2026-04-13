// Copyright 2017 Schmolders
// Supports:
//   Brand: Argo,  Model: Ulisse 13 DCI Mobile Split A/C

#ifndef IR_ARGO_H_
#define IR_ARGO_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kArgoStateLength];
  struct {

    uint64_t          :8;

    uint64_t          :8;

    uint64_t          :3;
    uint64_t Mode     :3;
    uint64_t Temp     :5;
    uint64_t Fan      :2;
    uint64_t RoomTemp :5;
    uint64_t Flap     :3;
    uint64_t          :3;

    uint64_t          :8;

    uint64_t          :8;

    uint64_t          :3;
    uint64_t          :5;

    uint32_t          :6;
    uint32_t          :1;
    uint32_t          :1;

    uint32_t          :1;
    uint32_t          :1;
    uint32_t Night    :1;
    uint32_t Max      :1;
    uint32_t          :1;
    uint32_t Power    :1;
    uint32_t          :1;
    uint32_t iFeel    :1;

    uint32_t          :2;
    uint32_t Sum      :8;
    uint32_t          :6;
  };
  uint8_t flap_mode;
  uint8_t heat_mode;
  uint8_t cool_mode;
}ArgoProtocol;

#define kArgoHeatBit   0b00100000

#define kArgoCool      0b000
#define kArgoDry       0b001
#define kArgoAuto      0b010
#define kArgoOff       0b011
#define kArgoHeat      0b100
#define kArgoHeatAuto  0b101
#define kArgoHeatBlink 0b110

#define kArgoFanAuto 0
#define kArgoFan1    1
#define kArgoFan2    2
#define kArgoFan3    3

#define kArgoTempDelta   4
#define kArgoMaxRoomTemp 35
#define kArgoMinTemp     10
#define kArgoMaxTemp     32

#define kArgoFlapAuto 0
#define kArgoFlap1    1
#define kArgoFlap2    2
#define kArgoFlap3    3
#define kArgoFlap4    4
#define kArgoFlap5    5
#define kArgoFlap6    6
#define kArgoFlapFull 7

  void IRArgoAC(ir_send_ctx_t *sctx, ArgoProtocol *Argo_, const uint16_t pin, const bool inverted,
                const bool use_modulation);
  void argoSend(ir_send_ctx_t *sctx, ArgoProtocol *Argo_, const uint16_t repeat);
  void argoSendSensorTemp(ir_send_ctx_t *sctx, const uint8_t temp, const uint16_t repeat);
  void argoBegin(void);
  void argoOn(ArgoProtocol *Argo_);
  void argoOff(ArgoProtocol *Argo_);

  void argoSetPower(ArgoProtocol *Argo_, const bool on);
  bool argoGetPower(ArgoProtocol *Argo_);

  void argoSetTemp(ArgoProtocol *Argo_, const uint8_t degrees);
  uint8_t argoGetTemp(ArgoProtocol *Argo_);

  void argoSetFan(ArgoProtocol *Argo_, const uint8_t fan);
  uint8_t argoGetFan(ArgoProtocol *Argo_);

  void argoSetFlap(ArgoProtocol *Argo_, const uint8_t flap);
  uint8_t argoGetFlap(ArgoProtocol *Argo_);

  void argoSetMode(ArgoProtocol *Argo_, const uint8_t mode);
  uint8_t argoGetMode(ArgoProtocol *Argo_);

  void argoSetMax(ArgoProtocol *Argo_, const bool on);
  bool argoGetMax(ArgoProtocol *Argo_);

  void argoSetNight(ArgoProtocol *Argo_, const bool on);
  bool argoGetNight(ArgoProtocol *Argo_);

  void argoSetiFeel(ArgoProtocol *Argo_, const bool on);
  bool argoGetiFeel(ArgoProtocol *Argo_);

  void argoSetTime(void);
  void argoSetRoomTemp(ArgoProtocol *Argo_, const uint8_t degrees);
  uint8_t argoGetRoomTemp(ArgoProtocol *Argo_);

  void argoGetRaw(ArgoProtocol *Argo_, uint8_t *output);
  void argoSetRaw(ArgoProtocol *Argo_, const uint8_t state[]);
  uint8_t argoCalcChecksum(const uint8_t state[], const uint16_t length);
  bool argoValidChecksum(const uint8_t state[], const uint16_t length);
  uint8_t argoConvertMode(const opmode_t mode);
  uint8_t argoConvertFan(const fanspeed_t speed);
  uint8_t argoConvertSwingV(const swingv_t position);
  opmode_t argoToCommonMode(const uint8_t mode);
  fanspeed_t argoToCommonFanSpeed(const uint8_t speed);
  state_t argoToCommon(ArgoProtocol *Argo_);
  void argoToString(ArgoProtocol *Argo_, char *buf, size_t cap);

  void argoStateReset(ArgoProtocol *Argo_);
  void argoChecksum(ArgoProtocol *Argo_);

#endif
