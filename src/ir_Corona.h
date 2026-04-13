// Copyright 2020 Christian Nilsson
// Supports:
//   Brand: Corona,  Model: CSH-N2211 A/C
//   Brand: Corona,  Model: CSH-N2511 A/C
//   Brand: Corona,  Model: CSH-N2811 A/C
//   Brand: Corona,  Model: CSH-N4011 A/C
//   Brand: Corona,  Model: AR-01 remote

#ifndef IR_CORONA_H_
#define IR_CORONA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

#define kCoronaAcSections 3

typedef struct {
  uint8_t Header0;
  uint8_t Header1;
  uint8_t Label;
  uint8_t Data0;
  uint8_t Data0Inv;
  uint8_t Data1;
  uint8_t Data1Inv;
} CoronaSection;

typedef union {
  uint8_t raw[kCoronaAcStateLength];
  CoronaSection sections[kCoronaAcSections];
  struct {
    uint8_t               :8;
    uint8_t               :8;
    uint8_t               :8;
    uint8_t Fan           :2;
    uint8_t               :1;
    uint8_t Econo         :1;
    uint8_t               :1;
    uint8_t               :1;
    uint8_t SwingVToggle  :1;
    uint8_t               :1;
    uint8_t               :8;
    uint8_t Temp          :4;
    uint8_t Power         :1;
    uint8_t PowerButton   :1;
    uint8_t Mode          :2;
  };
} CoronaProtocol;

#define kCoronaAcSectionBytes      7
#define kCoronaAcSectionHeader0    0x28
#define kCoronaAcSectionHeader1    0x61
#define kCoronaAcSectionLabelBase  0x0D
#define kCoronaAcSectionData0Base  0x10

#define kCoronaAcFanAuto    0
#define kCoronaAcFanLow     1
#define kCoronaAcFanMedium  2
#define kCoronaAcFanHigh    3

#define kCoronaAcMinTemp    17
#define kCoronaAcMaxTemp    30
#define kCoronaAcModeHeat   0
#define kCoronaAcModeDry    1
#define kCoronaAcModeCool   2
#define kCoronaAcModeFan    3

#define kCoronaAcSettingsSection 0
#define kCoronaAcOnTimerSection  1
#define kCoronaAcOffTimerSection 2
#define kCoronaAcTimerMax       (12 * 60)
#define kCoronaAcTimerOff        0xffff
#define kCoronaAcTimerUnitsPerMin 30

void sendCoronaAc(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat);
bool decodeCoronaAc(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

void IRCoronaAc(ir_send_ctx_t *sctx, CoronaProtocol *Corona_, const uint16_t pin, const bool inverted,
                const bool use_modulation);
void coronaAcStateReset(CoronaProtocol *Corona_);
void coronaAcSend(ir_send_ctx_t *sctx, CoronaProtocol *Corona_, const uint16_t repeat);
void coronaAcBegin(void);
bool coronaAcValidSection(const uint8_t state[], const uint16_t pos,
                          const uint8_t section);
void coronaAcSetPower(CoronaProtocol *Corona_, const bool on);
bool coronaAcGetPower(CoronaProtocol *Corona_);
bool coronaAcGetPowerButton(CoronaProtocol *Corona_);
void coronaAcOn(CoronaProtocol *Corona_);
void coronaAcOff(CoronaProtocol *Corona_);
void coronaAcSetTemp(CoronaProtocol *Corona_, const uint8_t temp);
uint8_t coronaAcGetTemp(CoronaProtocol *Corona_);
void coronaAcSetSwingVToggle(CoronaProtocol *Corona_, const bool on);
bool coronaAcGetSwingVToggle(CoronaProtocol *Corona_);
void coronaAcSetFan(CoronaProtocol *Corona_, const uint8_t speed);
uint8_t coronaAcGetFan(CoronaProtocol *Corona_);
void coronaAcSetMode(CoronaProtocol *Corona_, const uint8_t mode);
uint8_t coronaAcGetMode(CoronaProtocol *Corona_);
void coronaAcSetEcono(CoronaProtocol *Corona_, const bool on);
bool coronaAcGetEcono(CoronaProtocol *Corona_);
void coronaAcSetOnTimer(CoronaProtocol *Corona_, const uint16_t nr_of_mins);
uint16_t coronaAcGetOnTimer(CoronaProtocol *Corona_);
void coronaAcSetOffTimer(CoronaProtocol *Corona_, const uint16_t nr_of_mins);
uint16_t coronaAcGetOffTimer(CoronaProtocol *Corona_);
void coronaAcGetRaw(CoronaProtocol *Corona_, uint8_t *output);
void coronaAcSetRaw(CoronaProtocol *Corona_, const uint8_t new_code[],
                    const uint16_t length);
uint8_t coronaAcConvertMode(const opmode_t mode);
uint8_t coronaAcConvertFan(const fanspeed_t speed);
opmode_t coronaAcToCommonMode(const uint8_t mode);
fanspeed_t coronaAcToCommonFanSpeed(const uint8_t speed);
state_t coronaAcToCommon(CoronaProtocol *Corona_);
void coronaAcToString(CoronaProtocol *Corona_, char *buf, size_t cap);

#endif
