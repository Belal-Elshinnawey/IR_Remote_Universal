// Copyright 2020 David Conran (crankyoldgit)
// Copyright 2020 manj9501
#ifndef IR_VOLTAS_H_
#define IR_VOLTAS_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
  uint8_t raw[10];
  struct {

    uint8_t SwingH         :1;
    uint8_t SwingHChange   :7;

    uint8_t Mode           :4;
    uint8_t                :1;
    uint8_t FanSpeed       :3;

    uint8_t SwingV         :3;
    uint8_t Wifi           :1;
    uint8_t                :1;
    uint8_t Turbo          :1;
    uint8_t Sleep          :1;
    uint8_t Power          :1;

    uint8_t Temp           :4;
    uint8_t                :2;
    uint8_t Econo          :1;
    uint8_t TempSet        :1;

    uint8_t OnTimerMins    :6;
    uint8_t                :1;
    uint8_t OnTimer12Hr    :1;

    uint8_t OffTimerMins   :6;
    uint8_t                :1;
    uint8_t OffTimer12Hr   :1;

    uint8_t                :8;

    uint8_t OnTimerHrs     :4;
    uint8_t OffTimerHrs    :4;

    uint8_t                :5;
    uint8_t Light          :1;
    uint8_t OffTimerEnable :1;
    uint8_t OnTimerEnable  :1;

    uint8_t Checksum       :8;
  };
  };

  voltas_ac_remote_model_t model;
} VoltasProtocol;

#define kVoltasFan           0x1
#define kVoltasHeat          0x2
#define kVoltasDry           0x4
#define kVoltasCool          0x8
#define kVoltasMinTemp       16
#define kVoltasDryTemp       24
#define kVoltasMaxTemp       30
#define kVoltasFanHigh       0x1
#define kVoltasFanMed        0x2
#define kVoltasFanLow        0x4
#define kVoltasFanAuto       0x7
#define kVoltasSwingHChange   0x7D
#define kVoltasSwingHNoChange 0x19

void sendVoltas(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat);
bool decodeVoltas(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);

void voltasStateReset(VoltasProtocol *Voltas_);
void voltasBegin(void);
void voltasSend(ir_send_ctx_t *sctx, VoltasProtocol *Voltas_, const uint16_t repeat);
void voltasGetRaw(VoltasProtocol *Voltas_, uint8_t *output);
void voltasSetRaw(VoltasProtocol *Voltas_, const uint8_t new_code[]);
uint8_t voltasCalcChecksum(const uint8_t state[], const uint16_t length);
bool voltasValidChecksum(const uint8_t state[], const uint16_t length);
void voltasSetModel(VoltasProtocol *Voltas_,
                    const voltas_ac_remote_model_t model);
voltas_ac_remote_model_t voltasGetModel(VoltasProtocol *Voltas_, const bool raw);
void voltasSetPower(VoltasProtocol *Voltas_, const bool on);
bool voltasGetPower(VoltasProtocol *Voltas_);
void voltasOn(VoltasProtocol *Voltas_);
void voltasOff(VoltasProtocol *Voltas_);
void voltasSetWifi(VoltasProtocol *Voltas_, const bool on);
bool voltasGetWifi(VoltasProtocol *Voltas_);
void voltasSetTemp(VoltasProtocol *Voltas_, const uint8_t temp);
uint8_t voltasGetTemp(VoltasProtocol *Voltas_);
void voltasSetFan(VoltasProtocol *Voltas_, const uint8_t speed);
uint8_t voltasGetFan(VoltasProtocol *Voltas_);
void voltasSetMode(VoltasProtocol *Voltas_, const uint8_t mode);
uint8_t voltasGetMode(VoltasProtocol *Voltas_);
void voltasSetSwingH(VoltasProtocol *Voltas_, const bool on);
bool voltasGetSwingH(VoltasProtocol *Voltas_);
void voltasSetSwingHChange(VoltasProtocol *Voltas_, const bool on);
bool voltasGetSwingHChange(VoltasProtocol *Voltas_);
void voltasSetSwingV(VoltasProtocol *Voltas_, const bool on);
bool voltasGetSwingV(VoltasProtocol *Voltas_);
void voltasSetEcono(VoltasProtocol *Voltas_, const bool on);
bool voltasGetEcono(VoltasProtocol *Voltas_);
void voltasSetLight(VoltasProtocol *Voltas_, const bool on);
bool voltasGetLight(VoltasProtocol *Voltas_);
void voltasSetTurbo(VoltasProtocol *Voltas_, const bool on);
bool voltasGetTurbo(VoltasProtocol *Voltas_);
void voltasSetSleep(VoltasProtocol *Voltas_, const bool on);
bool voltasGetSleep(VoltasProtocol *Voltas_);
uint16_t voltasGetOnTime(VoltasProtocol *Voltas_);
void voltasSetOnTime(VoltasProtocol *Voltas_, const uint16_t nr_of_mins);
uint16_t voltasGetOffTime(VoltasProtocol *Voltas_);
void voltasSetOffTime(VoltasProtocol *Voltas_, const uint16_t nr_of_mins);
uint8_t voltasConvertMode(const opmode_t mode);
uint8_t voltasConvertFan(const fanspeed_t speed);
opmode_t voltasToCommonMode(const uint8_t mode);
fanspeed_t voltasToCommonFanSpeed(const uint8_t speed);
state_t voltasToCommon(VoltasProtocol *Voltas_, const state_t *prev);
void voltasToString(VoltasProtocol *Voltas_, char *buf, size_t cap);

#endif
