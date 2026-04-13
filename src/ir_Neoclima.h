// Copyright 2019 David Conran
// Supports:
//   Brand: Neoclima,  Model: NS-09AHTI A/C
//   Brand: Neoclima,  Model: ZH/TY-01 remote
//   Brand: Soleus Air,  Model: TTWM1-10-01 A/C
//   Brand: Soleus Air,  Model: ZCF/TL-05 remote

#ifndef IR_NEOCLIMA_H_
#define IR_NEOCLIMA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t remote_state[kNeoclimaStateLength];
  struct {

    uint8_t       :8;

    uint8_t       :1;
    uint8_t CHeat :1;
    uint8_t Ion   :1;
    uint8_t       :5;

    uint8_t       :8;

    uint8_t Light :1;
    uint8_t       :1;
    uint8_t Hold  :1;
    uint8_t Turbo :1;
    uint8_t Econo :1;
    uint8_t       :1;
    uint8_t Eye   :1;
    uint8_t       :1;

    uint8_t       :8;

    uint8_t Button  :5;
    uint8_t         :2;
    uint8_t Fresh   :1;

    uint8_t         :8;

    uint8_t Sleep   :1;
    uint8_t Power   :1;
    uint8_t SwingV  :2;
    uint8_t SwingH  :1;
    uint8_t Fan     :2;
    uint8_t UseFah  :1;

    uint8_t Follow  :8;

    uint8_t Temp  :5;
    uint8_t Mode  :3;

    uint8_t     :8;

    uint8_t Sum :8;
  };
} NeoclimaProtocol;

#define kNeoclimaButtonPower    0x00
#define kNeoclimaButtonMode     0x01
#define kNeoclimaButtonTempUp   0x02
#define kNeoclimaButtonTempDown 0x03
#define kNeoclimaButtonSwing    0x04
#define kNeoclimaButtonFanSpeed 0x05
#define kNeoclimaButtonAirFlow  0x07
#define kNeoclimaButtonHold     0x08
#define kNeoclimaButtonSleep    0x09
#define kNeoclimaButtonTurbo    0x0A
#define kNeoclimaButtonLight    0x0B
#define kNeoclimaButtonEcono    0x0D
#define kNeoclimaButtonEye      0x0E
#define kNeoclimaButtonFollow   0x13
#define kNeoclimaButtonIon      0x14
#define kNeoclimaButtonFresh    0x15
#define kNeoclimaButton8CHeat   0x1D
#define kNeoclimaButtonTempUnit 0x1E

#define kNeoclimaSwingVOn  0x1
#define kNeoclimaSwingVOff 0x2

#define kNeoclimaFanAuto 0x0
#define kNeoclimaFanHigh 0x1
#define kNeoclimaFanMed  0x2
#define kNeoclimaFanLow  0x3

#define kNeoclimaFollowMe 0x5D

#define kNeoclimaMinTempC 16
#define kNeoclimaMaxTempC 32
#define kNeoclimaMinTempF 61
#define kNeoclimaMaxTempF 90

#define kNeoclimaAuto 0x0
#define kNeoclimaCool 0x1
#define kNeoclimaDry  0x2
#define kNeoclimaFan  0x3
#define kNeoclimaHeat 0x4

void sendNeoclima(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat);
bool decodeNeoclima(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

void neoclimaAcStateReset(NeoclimaProtocol *Neoclima_);
void neoclimaAcSend(ir_send_ctx_t *sctx, NeoclimaProtocol *Neoclima_, const uint16_t repeat);
void neoclimaAcBegin(void);
void neoclimaAcSetButton(NeoclimaProtocol *Neoclima_, const uint8_t button);
uint8_t neoclimaAcGetButton(NeoclimaProtocol *Neoclima_);
void neoclimaAcOn(NeoclimaProtocol *Neoclima_);
void neoclimaAcOff(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetPower(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetPower(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetMode(NeoclimaProtocol *Neoclima_, const uint8_t mode);
uint8_t neoclimaAcGetMode(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetTemp(NeoclimaProtocol *Neoclima_, const uint8_t temp,
                       const bool celsius);
uint8_t neoclimaAcGetTemp(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetFan(NeoclimaProtocol *Neoclima_, const uint8_t speed);
uint8_t neoclimaAcGetFan(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetSwingV(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetSwingV(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetSwingH(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetSwingH(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetSleep(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetSleep(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetTurbo(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetTurbo(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetEcono(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetEcono(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetFresh(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetFresh(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetHold(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetHold(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetIon(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetIon(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetLight(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetLight(NeoclimaProtocol *Neoclima_);
void neoclimaAcSet8CHeat(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGet8CHeat(NeoclimaProtocol *Neoclima_);
void neoclimaAcSetEye(NeoclimaProtocol *Neoclima_, const bool on);
bool neoclimaAcGetEye(NeoclimaProtocol *Neoclima_);
bool neoclimaAcGetTempUnits(NeoclimaProtocol *Neoclima_);
bool neoclimaAcGetFollow(NeoclimaProtocol *Neoclima_);
void neoclimaAcGetRaw(NeoclimaProtocol *Neoclima_, uint8_t *output);
void neoclimaAcSetRaw(NeoclimaProtocol *Neoclima_, const uint8_t new_code[],
                      const uint16_t length);
bool neoclimaAcValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t neoclimaAcCalcChecksum(const uint8_t state[], const uint16_t length);
uint8_t neoclimaAcConvertMode(const opmode_t mode);
uint8_t neoclimaAcConvertFan(const fanspeed_t speed);
opmode_t neoclimaAcToCommonMode(const uint8_t mode);
fanspeed_t neoclimaAcToCommonFanSpeed(const uint8_t speed);
state_t neoclimaAcToCommon(NeoclimaProtocol *Neoclima_);
void neoclimaAcToString(NeoclimaProtocol *Neoclima_, char *buf, size_t cap);

#endif
