// Copyright 2020 David Conran
// Supports:
//   Brand: Delonghi,  Model: PAC A95

#ifndef IR_DELONGHI_H_
#define IR_DELONGHI_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint64_t raw;
    struct {
      uint8_t           :8;
      uint8_t Temp      :5;
      uint8_t Fan       :2;
      uint8_t Fahrenheit:1;
      uint8_t Power     :1;
      uint8_t Mode      :3;
      uint8_t Boost     :1;
      uint8_t Sleep     :1;
      uint8_t           :2;
      uint8_t OnTimer   :1;
      uint8_t OnHours   :5;
      uint8_t           :2;
      uint8_t OnMins    :6;
      uint8_t           :2;
      uint8_t OffTimer  :1;
      uint8_t OffHours  :5;
      uint8_t           :2;
      uint8_t OffMins   :6;
      uint8_t           :2;
      uint8_t Sum       :8;
    };
  };
  uint8_t saved_temp;
  uint8_t saved_temp_units;
} DelonghiProtocol;

#define kDelonghiAcTempMinC       18
#define kDelonghiAcTempMaxC       32
#define kDelonghiAcTempMinF       64
#define kDelonghiAcTempMaxF       90
#define kDelonghiAcTempAutoDryMode 0
#define kDelonghiAcTempFanMode    0b00110
#define kDelonghiAcFanAuto        0b00
#define kDelonghiAcFanHigh        0b01
#define kDelonghiAcFanMedium      0b10
#define kDelonghiAcFanLow         0b11
#define kDelonghiAcCool           0b000
#define kDelonghiAcDry            0b001
#define kDelonghiAcFan            0b010
#define kDelonghiAcAuto           0b100
#define kDelonghiAcTimerMax       (23 * 60 + 59)
#define kDelonghiAcChecksumOffset 56

void sendDelonghiAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                    const uint16_t repeat);
bool decodeDelonghiAc(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);

void IRDelonghiAc(ir_send_ctx_t *sctx, DelonghiProtocol *Delonghi_, const uint16_t pin,
                  const bool inverted, const bool use_modulation);
void delonghiAcStateReset(DelonghiProtocol *Delonghi_);
void delonghiAcSend(ir_send_ctx_t *sctx, DelonghiProtocol *Delonghi_, const uint16_t repeat);
void delonghiAcBegin(void);
uint8_t delonghiAcCalcChecksum(const uint64_t state);
bool delonghiAcValidChecksum(const uint64_t state);
void delonghiAcSetPower(DelonghiProtocol *Delonghi_, const bool on);
bool delonghiAcGetPower(DelonghiProtocol *Delonghi_);
void delonghiAcOn(DelonghiProtocol *Delonghi_);
void delonghiAcOff(DelonghiProtocol *Delonghi_);
void delonghiAcSetTempUnit(DelonghiProtocol *Delonghi_, const bool fahrenheit);
bool delonghiAcGetTempUnit(DelonghiProtocol *Delonghi_);
void delonghiAcSetTemp(DelonghiProtocol *Delonghi_, const uint8_t degrees,
                       const bool fahrenheit, const bool force);
uint8_t delonghiAcGetTemp(DelonghiProtocol *Delonghi_);
void delonghiAcSetFan(DelonghiProtocol *Delonghi_, const uint8_t speed);
uint8_t delonghiAcGetFan(DelonghiProtocol *Delonghi_);
void delonghiAcSetMode(DelonghiProtocol *Delonghi_, const uint8_t mode);
uint8_t delonghiAcGetMode(DelonghiProtocol *Delonghi_);
void delonghiAcSetBoost(DelonghiProtocol *Delonghi_, const bool on);
bool delonghiAcGetBoost(DelonghiProtocol *Delonghi_);
void delonghiAcSetSleep(DelonghiProtocol *Delonghi_, const bool on);
bool delonghiAcGetSleep(DelonghiProtocol *Delonghi_);
void delonghiAcSetOnTimerEnabled(DelonghiProtocol *Delonghi_, const bool on);
bool delonghiAcGetOnTimerEnabled(DelonghiProtocol *Delonghi_);
void delonghiAcSetOnTimer(DelonghiProtocol *Delonghi_,
                          const uint16_t nr_of_mins);
uint16_t delonghiAcGetOnTimer(DelonghiProtocol *Delonghi_);
void delonghiAcSetOffTimerEnabled(DelonghiProtocol *Delonghi_, const bool on);
bool delonghiAcGetOffTimerEnabled(DelonghiProtocol *Delonghi_);
void delonghiAcSetOffTimer(DelonghiProtocol *Delonghi_,
                           const uint16_t nr_of_mins);
uint16_t delonghiAcGetOffTimer(DelonghiProtocol *Delonghi_);
uint64_t delonghiAcGetRaw(DelonghiProtocol *Delonghi_);
void delonghiAcSetRaw(DelonghiProtocol *Delonghi_, const uint64_t state);
uint8_t delonghiAcConvertMode(const opmode_t mode);
uint8_t delonghiAcConvertFan(const fanspeed_t speed);
opmode_t delonghiAcToCommonMode(const uint8_t mode);
fanspeed_t delonghiAcToCommonFanSpeed(const uint8_t speed);
state_t delonghiAcToCommon(DelonghiProtocol *Delonghi_);
void delonghiAcToString(DelonghiProtocol *Delonghi_, char *buf, size_t cap);

#endif
