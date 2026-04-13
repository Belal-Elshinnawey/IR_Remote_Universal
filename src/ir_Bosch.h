// Copyright 2022 Nico Thien
// Supports:
//   Brand: Bosch,  Model: CL3000i-Set 26 E A/C
//   Brand: Bosch,  Model: RG10A(G2S)BGEF remote

#ifndef IR_BOSCH_H_
#define IR_BOSCH_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

#define kBoschHdrMark            4366
#define kBoschBitMark            502
#define kBoschHdrSpace           4415
#define kBoschOneSpace           1645
#define kBoschZeroSpace          571
#define kBoschFooterSpace        5235
#define kBoschFreq               38
#define kBosch144NrOfSections    3
#define kBosch144BytesPerSection 6

#define kBosch144Cool 0
#define kBosch144Dry  3
#define kBosch144Auto 5
#define kBosch144Heat 6
#define kBosch144Fan  2

#define kBosch144Fan20    0b111001010
#define kBosch144Fan40    0b100010100
#define kBosch144Fan60    0b010011110
#define kBosch144Fan80    0b001101000
#define kBosch144Fan100   0b001110010
#define kBosch144FanAuto  0b101110011
#define kBosch144FanAuto0 0b000110011

#define kBosch144TempMin   16
#define kBosch144TempMax   30
#define kBosch144TempRange (kBosch144TempMax - kBosch144TempMin + 1)

extern const uint8_t kBosch144TempMap[kBosch144TempRange];
extern const uint8_t kBosch144Off[12];
extern const uint8_t kBosch144DefaultState[kBosch144StateLength];

typedef union {
  uint8_t raw[kBosch144StateLength];
  struct {
    uint8_t             :8;
    uint8_t InnvertS1_1 :8;
    uint8_t             :5;
    uint8_t FanS1       :3;
    uint8_t InnvertS1_2 :8;
    uint8_t             :2;
    uint8_t ModeS1      :2;
    uint8_t TempS1      :4;
    uint8_t InnvertS1_3 :8;

    uint8_t             :8;
    uint8_t InnvertS2_1 :8;
    uint8_t             :5;
    uint8_t FanS2       :3;
    uint8_t InnvertS2_2 :8;
    uint8_t             :2;
    uint8_t ModeS2      :2;
    uint8_t TempS2      :4;
    uint8_t InnvertS2_3 :8;

    uint8_t             :8;
    uint8_t ModeS3      :1;
    uint8_t FanS3       :6;
    uint8_t             :1;
    uint8_t             :7;
    uint8_t Quiet       :1;
    uint8_t             :4;
    uint8_t TempS3      :1;
    uint8_t             :3;
    uint8_t             :8;
    uint8_t ChecksumS3  :8;
  };
  bool powerFlag;
} Bosch144Protocol;

void IRBosch144Ac(ir_send_ctx_t *sctx, Bosch144Protocol *Bosch144_, const uint16_t pin, const bool inverted,
                  const bool use_modulation);
void bosch144StateReset(Bosch144Protocol *Bosch144_);
void sendBosch144(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                  const uint16_t repeat);
void bosch144Send(ir_send_ctx_t *sctx, Bosch144Protocol *Bosch144_, const uint16_t repeat);
void bosch144Begin(void);
void bosch144SetPower(Bosch144Protocol *Bosch144_, const bool on);
bool bosch144GetPower(Bosch144Protocol *Bosch144_);
void bosch144SetTemp(Bosch144Protocol *Bosch144_, const uint8_t degrees);
uint8_t bosch144GetTemp(Bosch144Protocol *Bosch144_);
void bosch144SetFan(Bosch144Protocol *Bosch144_, const uint16_t speed);
uint16_t bosch144GetFan(Bosch144Protocol *Bosch144_);
void bosch144SetMode(Bosch144Protocol *Bosch144_, const uint8_t mode);
uint8_t bosch144GetMode(Bosch144Protocol *Bosch144_);
void bosch144SetQuiet(Bosch144Protocol *Bosch144_, const bool on);
bool bosch144GetQuiet(Bosch144Protocol *Bosch144_);
void bosch144GetRaw(Bosch144Protocol *Bosch144_, uint8_t *output);
void bosch144SetRaw(Bosch144Protocol *Bosch144_, const uint8_t new_code[], const uint16_t length);
uint8_t bosch144ConvertMode(const opmode_t mode);
uint16_t bosch144ConvertFan(const fanspeed_t speed);
opmode_t bosch144ToCommonMode(const uint8_t mode);
fanspeed_t bosch144ToCommonFanSpeed(const uint16_t speed);
state_t bosch144ToCommon(Bosch144Protocol *Bosch144_);
void bosch144ToString(Bosch144Protocol *Bosch144_, char *buf, size_t cap);

bool decodeBosch144(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

#endif
