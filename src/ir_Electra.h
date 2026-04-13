// Copyright 2019-2021 David Conran
// Supports:
//   Brand: AUX,  Model: KFR-35GW/BpNFW=3 A/C
//   Brand: Electra,  Model: Classic INV 17 / AXW12DCS A/C
//   Brand: Frigidaire,  Model: FGPC102AB1 A/C

#ifndef IR_ELECTRA_H_
#define IR_ELECTRA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kElectraAcStateLength];
  struct {
    uint8_t         :8;
    uint8_t SwingV  :3;
    uint8_t Temp    :5;
    uint8_t         :5;
    uint8_t SwingH  :3;
    uint8_t              :6;
    uint8_t SensorUpdate :1;
    uint8_t              :1;
    uint8_t         :5;
    uint8_t Fan     :3;
    uint8_t         :6;
    uint8_t Turbo   :1;
    uint8_t         :1;
    uint8_t         :3;
    uint8_t IFeel   :1;
    uint8_t         :1;
    uint8_t Mode    :3;
    uint8_t SensorTemp :8;
    uint8_t         :8;
    uint8_t         :2;
    uint8_t Clean   :1;
    uint8_t         :2;
    uint8_t Power   :1;
    uint8_t         :2;
    uint8_t         :8;
    uint8_t LightToggle :8;
    uint8_t Sum     :8;
  };
} ElectraProtocol;

#define kElectraAcMinTemp            16
#define kElectraAcMaxTemp            32
#define kElectraAcTempDelta          8
#define kElectraAcSwingOn            0b000
#define kElectraAcSwingOff           0b111
#define kElectraAcFanAuto            0b101
#define kElectraAcFanLow             0b011
#define kElectraAcFanMed             0b010
#define kElectraAcFanHigh            0b001
#define kElectraAcAuto               0b000
#define kElectraAcCool               0b001
#define kElectraAcDry                0b010
#define kElectraAcHeat               0b100
#define kElectraAcFan                0b110
#define kElectraAcLightToggleOn      0x15
#define kElectraAcLightToggleMask    0x11
#define kElectraAcLightToggleOff     0x08
#define kElectraAcSensorTempDelta    0x4A
#define kElectraAcSensorMinTemp      0
#define kElectraAcSensorMaxTemp      50

void sendElectraAC(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                   const uint16_t repeat);
bool decodeElectraAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);

void IRElectraAc(ir_send_ctx_t *sctx, ElectraProtocol *Electra_, const uint16_t pin, const bool inverted,
                 const bool use_modulation);
void electraAcStateReset(ElectraProtocol *Electra_);
void electraAcSend(ir_send_ctx_t *sctx, ElectraProtocol *Electra_, const uint16_t repeat);
void electraAcBegin(void);
void electraAcOn(ElectraProtocol *Electra_);
void electraAcOff(ElectraProtocol *Electra_);
void electraAcSetPower(ElectraProtocol *Electra_, const bool on);
bool electraAcGetPower(ElectraProtocol *Electra_);
void electraAcSetMode(ElectraProtocol *Electra_, const uint8_t mode);
uint8_t electraAcGetMode(ElectraProtocol *Electra_);
void electraAcSetTemp(ElectraProtocol *Electra_, const uint8_t temp);
uint8_t electraAcGetTemp(ElectraProtocol *Electra_);
void electraAcSetFan(ElectraProtocol *Electra_, const uint8_t speed);
uint8_t electraAcGetFan(ElectraProtocol *Electra_);
void electraAcSetSwingV(ElectraProtocol *Electra_, const bool on);
bool electraAcGetSwingV(ElectraProtocol *Electra_);
void electraAcSetSwingH(ElectraProtocol *Electra_, const bool on);
bool electraAcGetSwingH(ElectraProtocol *Electra_);
void electraAcSetClean(ElectraProtocol *Electra_, const bool on);
bool electraAcGetClean(ElectraProtocol *Electra_);
void electraAcSetLightToggle(ElectraProtocol *Electra_, const bool on);
bool electraAcGetLightToggle(ElectraProtocol *Electra_);
void electraAcSetTurbo(ElectraProtocol *Electra_, const bool on);
bool electraAcGetTurbo(ElectraProtocol *Electra_);
void electraAcSetIFeel(ElectraProtocol *Electra_, const bool on);
bool electraAcGetIFeel(ElectraProtocol *Electra_);
void electraAcSetSensorUpdate(ElectraProtocol *Electra_, const bool on);
bool electraAcGetSensorUpdate(ElectraProtocol *Electra_);
void electraAcSetSensorTemp(ElectraProtocol *Electra_, const uint8_t temp);
uint8_t electraAcGetSensorTemp(ElectraProtocol *Electra_);
void electraAcGetRaw(ElectraProtocol *Electra_, uint8_t *output);
void electraAcSetRaw(ElectraProtocol *Electra_, const uint8_t new_code[], const uint16_t length);
bool electraAcValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t electraAcCalcChecksum(const uint8_t state[], const uint16_t length);
void electraAcToString(ElectraProtocol *Electra_, char *buf, size_t cap);
uint8_t electraAcConvertMode(const opmode_t mode);
uint8_t electraAcConvertFan(const fanspeed_t speed);
opmode_t electraAcToCommonMode(const uint8_t mode);
fanspeed_t electraAcToCommonFanSpeed(const uint8_t speed);
state_t electraAcToCommon(ElectraProtocol *Electra_);

#endif
