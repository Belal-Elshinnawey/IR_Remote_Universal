// Copyright 2018 David Conran
// Supports:
//   Brand: Beko, Model: RG57K7(B)/BGEF Remote
//   Brand: Midea, Model: RG52D/BGE Remote
//   Brand: Toshiba, Model: RAS-M10YKV-E A/C
//   Brand: Bosch, Model: RG36B4/BGE remote

#ifndef IR_COOLIX_H_
#define IR_COOLIX_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

#define kCoolixCool 0
#define kCoolixDry  1
#define kCoolixAuto 2
#define kCoolixHeat 3
#define kCoolixFan  4

#define kCoolixFanMin        0b100
#define kCoolixFanMed        0b010
#define kCoolixFanMax        0b001
#define kCoolixFanAuto       0b101
#define kCoolixFanAuto0      0b000
#define kCoolixFanZoneFollow 0b110
#define kCoolixFanFixed      0b111

#define kCoolixTempMin    17
#define kCoolixTempMax    30
#define kCoolixTempRange  (kCoolixTempMax - kCoolixTempMin + 1)
#define kCoolixFanTempCode 0b1110
#define kCoolixSensorTempMax        30
#define kCoolixSensorTempIgnoreCode 0b11111

#define kCoolixOff           0xB27BE0
#define kCoolixSwing         0xB26BE0
#define kCoolixSwingH        0xB5F5A2
#define kCoolixSwingV        0xB20FE0
#define kCoolixSleep         0xB2E003
#define kCoolixTurbo         0xB5F5A2
#define kCoolixLed           0xB5F5A5
#define kCoolixClean         0xB5F5AA
#define kCoolixCmdFan        0xB2BFE4
#define kCoolixDefaultState  0xB21FC8

extern const uint8_t kCoolixTempMap[kCoolixTempRange];

typedef struct {
  union {
    uint32_t raw;
    struct {
      uint32_t            :1;
      uint32_t ZoneFollow1:1;
      uint32_t Mode       :2;
      uint32_t Temp       :4;
      uint32_t SensorTemp :5;
      uint32_t Fan        :3;
      uint32_t            :3;
      uint32_t ZoneFollow2:1;
      uint32_t            :4;
    };
  };

  uint32_t saved_raw;

  bool powerFlag;
  bool turboFlag;
  bool ledFlag;
  bool cleanFlag;
  bool sleepFlag;
  bool swingFlag;
  uint8_t savedFan;
} CoolixProtocol;

void sendCOOLIX(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeCOOLIX(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);
void sendCoolix48(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat);
bool decodeCoolix48(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

void IRCoolixAc(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                const bool use_modulation);
void coolixStateReset(CoolixProtocol *Coolix_);
void coolixSend(ir_send_ctx_t *sctx, CoolixProtocol *Coolix_, const uint16_t repeat);
void coolixBegin(void);
void coolixOn(CoolixProtocol *Coolix_);
void coolixOff(CoolixProtocol *Coolix_);
void coolixSetPower(CoolixProtocol *Coolix_, const bool on);
bool coolixGetPower(CoolixProtocol *Coolix_);
void coolixSetTemp(CoolixProtocol *Coolix_, const uint8_t temp);
uint8_t coolixGetTemp(CoolixProtocol *Coolix_);
void coolixSetSensorTemp(CoolixProtocol *Coolix_, const uint8_t temp);
uint8_t coolixGetSensorTemp(CoolixProtocol *Coolix_);
void coolixClearSensorTemp(CoolixProtocol *Coolix_);
void coolixSetFan(CoolixProtocol *Coolix_, const uint8_t speed,
                  const bool modecheck);
uint8_t coolixGetFan(CoolixProtocol *Coolix_);
void coolixSetMode(CoolixProtocol *Coolix_, const uint8_t mode);
uint8_t coolixGetMode(CoolixProtocol *Coolix_);
void coolixSetSwing(CoolixProtocol *Coolix_);
bool coolixGetSwing(CoolixProtocol *Coolix_);
void coolixSetSwingVStep(CoolixProtocol *Coolix_);
bool coolixGetSwingVStep(CoolixProtocol *Coolix_);
void coolixSetSleep(CoolixProtocol *Coolix_);
bool coolixGetSleep(CoolixProtocol *Coolix_);
void coolixSetTurbo(CoolixProtocol *Coolix_);
bool coolixGetTurbo(CoolixProtocol *Coolix_);
void coolixSetLed(CoolixProtocol *Coolix_);
bool coolixGetLed(CoolixProtocol *Coolix_);
void coolixSetClean(CoolixProtocol *Coolix_);
bool coolixGetClean(CoolixProtocol *Coolix_);
bool coolixGetZoneFollow(CoolixProtocol *Coolix_);
uint32_t coolixGetRaw(CoolixProtocol *Coolix_);
void coolixSetRaw(CoolixProtocol *Coolix_, const uint32_t new_code);
uint8_t coolixConvertMode(const opmode_t mode);
uint8_t coolixConvertFan(const fanspeed_t speed);
opmode_t coolixToCommonMode(const uint8_t mode);
fanspeed_t coolixToCommonFanSpeed(const uint8_t speed);
state_t coolixToCommon(CoolixProtocol *Coolix_, const state_t *prev);
void coolixToString(CoolixProtocol *Coolix_, char *buf, size_t cap);

#endif
