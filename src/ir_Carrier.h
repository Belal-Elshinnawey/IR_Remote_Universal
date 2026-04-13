// Copyright 2020-2022 David Conran
// Supports:
//   Brand: Carrier/Surrey,  Model: 42QG5A55970 remote
//   Brand: Carrier/Surrey,  Model: 619EGX0090E0 A/C
//   Brand: Carrier/Surrey,  Model: 619EGX0120E0 A/C
//   Brand: Carrier/Surrey,  Model: 619EGX0180E0 A/C
//   Brand: Carrier/Surrey,  Model: 619EGX0220E0 A/C
//   Brand: Carrier/Surrey,  Model: 53NGK009/012 Inverter
//   Brand: Carrier,  Model: 40GKX0E2006 remote (CARRIER_AC128)

#ifndef IR_CARRIER_H_
#define IR_CARRIER_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint64_t raw;
  struct {

    uint8_t :8;

    uint8_t :8;

    uint8_t Sum:4;
    uint8_t Mode:2;
    uint8_t Fan:2;

    uint8_t Temp:4;
    uint8_t :1;
    uint8_t SwingV:1;
    uint8_t :2;

    uint8_t :4;
    uint8_t Power:1;
    uint8_t OffTimerEnable:1;
    uint8_t OnTimerEnable:1;
    uint8_t Sleep:1;

    uint8_t :8;

    uint8_t :4;
    uint8_t OnTimer:4;

    uint8_t :4;
    uint8_t OffTimer:4;
  };
} CarrierProtocol;

#define kCarrierAc64ChecksumOffset 16
#define kCarrierAc64ChecksumSize   4
#define kCarrierAc64Heat           0b01
#define kCarrierAc64Cool           0b10
#define kCarrierAc64Fan            0b11
#define kCarrierAc64FanAuto        0b00
#define kCarrierAc64FanLow         0b01
#define kCarrierAc64FanMedium      0b10
#define kCarrierAc64FanHigh        0b11
#define kCarrierAc64MinTemp        16
#define kCarrierAc64MaxTemp        30
#define kCarrierAc64TimerMax       9
#define kCarrierAc64TimerMin       1

void sendCarrierAC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeCarrierAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);
void sendCarrierAC40(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);
bool decodeCarrierAC40(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);
void sendCarrierAC64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);
bool decodeCarrierAC64(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);
void sendCarrierAC128(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes,
                      const uint16_t repeat);
bool decodeCarrierAC128(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict);

void IRCarrierAc64(ir_send_ctx_t *sctx, CarrierProtocol *CarrierAc64_, const uint16_t pin,
                   const bool inverted, const bool use_modulation);
void carrierAc64StateReset(CarrierProtocol *CarrierAc64_);
void carrierAc64Send(ir_send_ctx_t *sctx, CarrierProtocol *CarrierAc64_, const uint16_t repeat);
void carrierAc64Begin(void);
uint8_t carrierAc64CalcChecksum(const uint64_t state);
bool carrierAc64ValidChecksum(const uint64_t state);
void carrierAc64SetPower(CarrierProtocol *CarrierAc64_, const bool on);
bool carrierAc64GetPower(CarrierProtocol *CarrierAc64_);
void carrierAc64On(CarrierProtocol *CarrierAc64_);
void carrierAc64Off(CarrierProtocol *CarrierAc64_);
void carrierAc64SetTemp(CarrierProtocol *CarrierAc64_, const uint8_t temp);
uint8_t carrierAc64GetTemp(CarrierProtocol *CarrierAc64_);
void carrierAc64SetSwingV(CarrierProtocol *CarrierAc64_, const bool on);
bool carrierAc64GetSwingV(CarrierProtocol *CarrierAc64_);
void carrierAc64SetSleep(CarrierProtocol *CarrierAc64_, const bool on);
bool carrierAc64GetSleep(CarrierProtocol *CarrierAc64_);
void carrierAc64SetFan(CarrierProtocol *CarrierAc64_, const uint8_t speed);
uint8_t carrierAc64GetFan(CarrierProtocol *CarrierAc64_);
void carrierAc64SetMode(CarrierProtocol *CarrierAc64_, const uint8_t mode);
uint8_t carrierAc64GetMode(CarrierProtocol *CarrierAc64_);
void carrierAc64SetOnTimer(CarrierProtocol *CarrierAc64_,
                           const uint16_t nr_of_mins);
uint16_t carrierAc64GetOnTimer(CarrierProtocol *CarrierAc64_);
void carrierAc64SetOffTimer(CarrierProtocol *CarrierAc64_,
                            const uint16_t nr_of_mins);
uint16_t carrierAc64GetOffTimer(CarrierProtocol *CarrierAc64_);
uint64_t carrierAc64GetRaw(CarrierProtocol *CarrierAc64_);
void carrierAc64SetRaw(CarrierProtocol *CarrierAc64_, const uint64_t state);
uint8_t carrierAc64ConvertMode(const opmode_t mode);
uint8_t carrierAc64ConvertFan(const fanspeed_t speed);
opmode_t carrierAc64ToCommonMode(const uint8_t mode);
fanspeed_t carrierAc64ToCommonFanSpeed(const uint8_t speed);
state_t carrierAc64ToCommon(CarrierProtocol *CarrierAc64_);
void carrierAc64ToString(CarrierProtocol *CarrierAc64_, char *buf, size_t cap);

#endif
