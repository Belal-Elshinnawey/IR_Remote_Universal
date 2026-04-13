// Copyright 2020 Chandrashekar Shetty (iamDshetty)
// Copyright 2020 crankyoldgit
// Copyright 2021 siriuslzx
#ifndef IR_TRANSCOLD_H_
#define IR_TRANSCOLD_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint32_t raw;
    struct {
      uint8_t       :8;
      uint8_t Temp  :4;
      uint8_t Mode  :4;
      uint8_t Fan   :4;
      uint8_t       :4;
      uint8_t       :8;
    };
  };

  uint32_t special_state;
  bool swingFlag;
  bool swingHFlag;
  bool swingVFlag;
} TranscoldProtocol;

#define kTranscoldCool 0b0110
#define kTranscoldDry  0b1100
#define kTranscoldAuto 0b1110
#define kTranscoldHeat 0b1010
#define kTranscoldFan  0b0010

#define kTranscoldFanMin        0b1001
#define kTranscoldFanMed        0b1101
#define kTranscoldFanMax        0b1011
#define kTranscoldFanAuto       0b1111
#define kTranscoldFanAuto0      0b0110
#define kTranscoldFanZoneFollow 0b0000
#define kTranscoldFanFixed      0b1100

#define kTranscoldTempMin     18
#define kTranscoldTempMax     30
#define kTranscoldFanTempCode 0b1111
#define kTranscoldTempSize    4

#define kTranscoldPrefix  0b0000
#define kTranscoldUnknown 0xFF

#define kTranscoldOff    0b111011110111100101010100
#define kTranscoldSwing  0b111001110110000101010100
#define kTranscoldSwingH 0b111101110110000101010100
#define kTranscoldSwingV 0b111001110110000101010100
#define kTranscoldCmdFan 0b111011110110000101010100

#define kTranscoldKnownGoodState 0xE96554

void sendTranscold(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeTranscold(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);

void transcoldAcStateReset(TranscoldProtocol *Transcold_);
void transcoldAcBegin(void);
void transcoldAcSend(ir_send_ctx_t *sctx, TranscoldProtocol *Transcold_, const uint16_t repeat);
void transcoldAcOn(TranscoldProtocol *Transcold_);
void transcoldAcOff(TranscoldProtocol *Transcold_);
void transcoldAcSetPower(TranscoldProtocol *Transcold_, const bool on);
bool transcoldAcGetPower(TranscoldProtocol *Transcold_);
void transcoldAcSetTemp(TranscoldProtocol *Transcold_, const uint8_t desired);
uint8_t transcoldAcGetTemp(TranscoldProtocol *Transcold_);
void transcoldAcSetFan(TranscoldProtocol *Transcold_, const uint8_t speed,
                       const bool modecheck);
uint8_t transcoldAcGetFan(TranscoldProtocol *Transcold_);
void transcoldAcSetMode(TranscoldProtocol *Transcold_, const uint8_t mode);
uint8_t transcoldAcGetMode(TranscoldProtocol *Transcold_);
void transcoldAcSetSwing(TranscoldProtocol *Transcold_);
bool transcoldAcGetSwing(TranscoldProtocol *Transcold_);
uint32_t transcoldAcGetRaw(TranscoldProtocol *Transcold_);
void transcoldAcSetRaw(TranscoldProtocol *Transcold_, const uint32_t new_code);
uint8_t transcoldAcConvertMode(const opmode_t mode);
uint8_t transcoldAcConvertFan(const fanspeed_t speed);
opmode_t transcoldAcToCommonMode(const uint8_t mode);
fanspeed_t transcoldAcToCommonFanSpeed(const uint8_t speed);
state_t transcoldAcToCommon(TranscoldProtocol *Transcold_, const state_t *prev);
void transcoldAcToString(TranscoldProtocol *Transcold_, char *buf, size_t cap);

#endif
