// Copyright 2018 David Conran
#ifndef IR_PANASONIC_H_
#define IR_PANASONIC_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

#ifndef kPanasonicFreq
#define kPanasonicFreq              36700
#endif
#ifndef kPanasonicAcExcess
#define kPanasonicAcExcess              0
#endif
#ifndef kPanasonicAcTolerance
#define kPanasonicAcTolerance          40
#endif

#define kPanasonicAcAuto             0
#define kPanasonicAcDry              2
#define kPanasonicAcCool             3
#define kPanasonicAcHeat             4
#define kPanasonicAcFan              6

#define kPanasonicAcFanMin           0
#define kPanasonicAcFanLow           1
#define kPanasonicAcFanMed           2
#define kPanasonicAcFanHigh          3
#define kPanasonicAcFanMax           4
#define kPanasonicAcFanAuto          7
#define kPanasonicAcFanDelta         3

#define kPanasonicAcPowerOffset      0
#define kPanasonicAcTempOffset       1
#define kPanasonicAcTempSize         5
#define kPanasonicAcMinTemp         16
#define kPanasonicAcMaxTemp         30
#define kPanasonicAcFanModeTemp     27

#define kPanasonicAcQuietOffset           0
#define kPanasonicAcPowerfulOffset        5

#define kPanasonicAcQuietCkpOffset        kPanasonicAcPowerfulOffset
#define kPanasonicAcPowerfulCkpOffset     kPanasonicAcQuietOffset

#define kPanasonicAcSwingVHighest   0x1
#define kPanasonicAcSwingVHigh      0x2
#define kPanasonicAcSwingVMiddle    0x3
#define kPanasonicAcSwingVLow       0x4
#define kPanasonicAcSwingVLowest    0x5
#define kPanasonicAcSwingVAuto      0xF

#define kPanasonicAcSwingHMiddle    0x6
#define kPanasonicAcSwingHFullLeft  0x9
#define kPanasonicAcSwingHLeft      0xA
#define kPanasonicAcSwingHRight     0xB
#define kPanasonicAcSwingHFullRight 0xC
#define kPanasonicAcSwingHAuto      0xD

#ifndef kPanasonicAcChecksumInit
#define kPanasonicAcChecksumInit    0xF4
#endif
#define kPanasonicAcOnTimerOffset      1
#define kPanasonicAcOffTimerOffset     2
#define kPanasonicAcTimeSize          11
#define kPanasonicAcTimeOverflowSize   3
#define kPanasonicAcTimeMax       (23 * 60 + 59)
#define kPanasonicAcTimeSpecial    0x600

#define kPanasonicAcIonFilterByte     22
#define kPanasonicAcIonFilterOffset    0

typedef struct {
  union {
    uint8_t remote_state[kPanasonicAcStateLength];
    struct {
      uint8_t raw[kPanasonicAcStateLength];
    };
  };

  uint8_t _swingh;
  uint8_t _temp;
  panasonic_ac_remote_model_t _model;
} PanasonicProtocol;

#define kPanasonicAc32Fan    1
#define kPanasonicAc32Cool   2
#define kPanasonicAc32Dry    3
#define kPanasonicAc32Heat   4
#define kPanasonicAc32Auto   6

#define kPanasonicAc32FanMin   2
#define kPanasonicAc32FanLow   3
#define kPanasonicAc32FanMed   4
#define kPanasonicAc32FanHigh  5
#define kPanasonicAc32FanMax   6
#define kPanasonicAc32FanAuto  0xF
#define kPanasonicAc32SwingVAuto 0x7

#define kPanasonicAc32KnownGood  0x0AF136FCu

typedef union {
  uint32_t raw;
  struct {

    uint8_t pad0a       :3;
    uint8_t SwingH      :1;
    uint8_t SwingV      :3;
    uint8_t pad0b       :1;

    uint8_t pad1        :8;

    uint8_t Temp        :4;
    uint8_t Fan         :4;

    uint8_t Mode        :3;
    uint8_t PowerToggle :1;
    uint8_t pad3        :4;
  };
} PanasonicAc32Protocol;

void sendPanasonic64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);
void sendPanasonic(ir_send_ctx_t *sctx, const uint16_t address, const uint32_t data,
                   const uint16_t nbits, const uint16_t repeat);
uint64_t encodePanasonic(const uint16_t manufacturer,
                         const uint8_t device,
                         const uint8_t subdevice,
                         const uint8_t function);
bool decodePanasonic(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict,
                     const uint32_t manufacturer);
void sendPanasonicAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                     const uint16_t repeat);
bool decodePanasonicAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);
void sendPanasonicAC32(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                       const uint16_t repeat);
bool decodePanasonicAC32(decode_results *results, uint16_t offset,
                         const uint16_t nbits, const bool strict);

void panasonicAcStateReset(PanasonicProtocol *Panasonic_);
void panasonicAcBegin(void);
void panasonicAcSend(ir_send_ctx_t *sctx, PanasonicProtocol *Panasonic_, const uint16_t repeat);
void panasonicAcOn(PanasonicProtocol *Panasonic_);
void panasonicAcOff(PanasonicProtocol *Panasonic_);
void panasonicAcSetPower(PanasonicProtocol *Panasonic_, const bool on);
bool panasonicAcGetPower(PanasonicProtocol *Panasonic_);
void panasonicAcSetTemp(PanasonicProtocol *Panasonic_, const uint8_t temp,
                        const bool remember);
uint8_t panasonicAcGetTemp(PanasonicProtocol *Panasonic_);
void panasonicAcSetFan(PanasonicProtocol *Panasonic_, const uint8_t fan);
uint8_t panasonicAcGetFan(PanasonicProtocol *Panasonic_);
void panasonicAcSetMode(PanasonicProtocol *Panasonic_, const uint8_t mode);
uint8_t panasonicAcGetMode(PanasonicProtocol *Panasonic_);
void panasonicAcSetRaw(PanasonicProtocol *Panasonic_, const uint8_t state[]);
void panasonicAcGetRaw(PanasonicProtocol *Panasonic_, uint8_t *output);
bool panasonicAcValidChecksum(const uint8_t *state, const uint16_t length);
uint8_t panasonicAcCalcChecksum(const uint8_t *state, const uint16_t length);
void panasonicAcSetQuiet(PanasonicProtocol *Panasonic_, const bool on);
bool panasonicAcGetQuiet(PanasonicProtocol *Panasonic_);
void panasonicAcSetPowerful(PanasonicProtocol *Panasonic_, const bool on);
bool panasonicAcGetPowerful(PanasonicProtocol *Panasonic_);
void panasonicAcSetIon(PanasonicProtocol *Panasonic_, const bool on);
bool panasonicAcGetIon(PanasonicProtocol *Panasonic_);
void panasonicAcSetModel(PanasonicProtocol *Panasonic_,
                         const panasonic_ac_remote_model_t model);
panasonic_ac_remote_model_t panasonicAcGetModel(PanasonicProtocol *Panasonic_);
void panasonicAcSetSwingVertical(PanasonicProtocol *Panasonic_,
                                 const uint8_t elevation);
uint8_t panasonicAcGetSwingVertical(PanasonicProtocol *Panasonic_);
void panasonicAcSetSwingHorizontal(PanasonicProtocol *Panasonic_,
                                   const uint8_t direction);
uint8_t panasonicAcGetSwingHorizontal(PanasonicProtocol *Panasonic_);
uint16_t panasonicAcEncodeTime(const uint8_t hours, const uint8_t mins);
uint16_t panasonicAcGetClock(PanasonicProtocol *Panasonic_);
void panasonicAcSetClock(PanasonicProtocol *Panasonic_,
                         const uint16_t mins_since_midnight);
uint16_t panasonicAcGetOnTimer(PanasonicProtocol *Panasonic_);
void panasonicAcSetOnTimer(PanasonicProtocol *Panasonic_,
                           const uint16_t mins_since_midnight,
                           const bool enable);
void panasonicAcCancelOnTimer(PanasonicProtocol *Panasonic_);
bool panasonicAcIsOnTimerEnabled(PanasonicProtocol *Panasonic_);
uint16_t panasonicAcGetOffTimer(PanasonicProtocol *Panasonic_);
void panasonicAcSetOffTimer(PanasonicProtocol *Panasonic_,
                            const uint16_t mins_since_midnight,
                            const bool enable);
void panasonicAcCancelOffTimer(PanasonicProtocol *Panasonic_);
bool panasonicAcIsOffTimerEnabled(PanasonicProtocol *Panasonic_);
uint8_t panasonicAcConvertMode(const opmode_t mode);
uint8_t panasonicAcConvertFan(const fanspeed_t speed);
uint8_t panasonicAcConvertSwingV(const swingv_t position);
uint8_t panasonicAcConvertSwingH(const swingh_t position);
opmode_t panasonicAcToCommonMode(const uint8_t mode);
fanspeed_t panasonicAcToCommonFanSpeed(const uint8_t speed);
swingv_t panasonicAcToCommonSwingV(const uint8_t pos);
swingh_t panasonicAcToCommonSwingH(const uint8_t pos);
state_t panasonicAcToCommon(PanasonicProtocol *Panasonic_);
void panasonicAcToString(PanasonicProtocol *Panasonic_, char *buf, size_t cap);

void panasonicAc32StateReset(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32Begin(void);
void panasonicAc32Send(ir_send_ctx_t *sctx, PanasonicAc32Protocol *PanasonicAc32_,
                       const uint16_t repeat);
void panasonicAc32SetPowerToggle(PanasonicAc32Protocol *PanasonicAc32_,
                                 const bool on);
bool panasonicAc32GetPowerToggle(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32SetTemp(PanasonicAc32Protocol *PanasonicAc32_,
                          const uint8_t temp);
uint8_t panasonicAc32GetTemp(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32SetFan(PanasonicAc32Protocol *PanasonicAc32_,
                         const uint8_t fan);
uint8_t panasonicAc32GetFan(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32SetMode(PanasonicAc32Protocol *PanasonicAc32_,
                          const uint8_t mode);
uint8_t panasonicAc32GetMode(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32SetRaw(PanasonicAc32Protocol *PanasonicAc32_,
                         const uint32_t state);
uint32_t panasonicAc32GetRaw(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32SetSwingVertical(PanasonicAc32Protocol *PanasonicAc32_,
                                   const uint8_t pos);
uint8_t panasonicAc32GetSwingVertical(PanasonicAc32Protocol *PanasonicAc32_);
void panasonicAc32SetSwingHorizontal(PanasonicAc32Protocol *PanasonicAc32_,
                                     const bool on);
bool panasonicAc32GetSwingHorizontal(PanasonicAc32Protocol *PanasonicAc32_);
uint8_t panasonicAc32ConvertMode(const opmode_t mode);
uint8_t panasonicAc32ConvertFan(const fanspeed_t speed);
uint8_t panasonicAc32ConvertSwingV(const swingv_t position);
opmode_t panasonicAc32ToCommonMode(const uint8_t mode);
fanspeed_t panasonicAc32ToCommonFanSpeed(const uint8_t speed);
swingv_t panasonicAc32ToCommonSwingV(const uint8_t pos);
state_t panasonicAc32ToCommon(PanasonicAc32Protocol *PanasonicAc32_,
                              const state_t *prev);
void panasonicAc32ToString(PanasonicAc32Protocol *PanasonicAc32_,
                           char *buf, size_t cap);

#endif
