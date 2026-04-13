// Copyright 2016 David Conran
#ifndef IR_KELVINATOR_H_
#define IR_KELVINATOR_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kKelvinatorStateLength];
  struct {

    uint8_t Mode      :3;
    uint8_t Power     :1;
    uint8_t BasicFan  :2;
    uint8_t SwingAuto :1;
    uint8_t pad0_a    :1;

    uint8_t Temp  :4;
    uint8_t pad1_a:4;

    uint8_t pad2_a    :4;
    uint8_t Turbo     :1;
    uint8_t Light     :1;
    uint8_t IonFilter :1;
    uint8_t XFan      :1;

    uint8_t pad3_a:4;
    uint8_t pad3_b:2;
    uint8_t pad3_c:2;

    uint8_t SwingV  :4;
    uint8_t SwingH  :1;
    uint8_t pad4_a  :3;

    uint8_t pad0[2];

    uint8_t pad7_a:4;
    uint8_t Sum1  :4;

    uint8_t pad1[3];

    uint8_t pad11_a:4;
    uint8_t pad11_b:2;
    uint8_t pad11_c:2;

    uint8_t pad12_a:1;
    uint8_t pad12_b:6;
    uint8_t Quiet  :1;

    uint8_t pad13_a:8;

    uint8_t pad14_a:4;
    uint8_t Fan    :3;
    uint8_t pad14_b:1;

    uint8_t pad15_a:4;
    uint8_t Sum2   :4;
  };
} KelvinatorProtocol;

#define kKelvinatorAuto        0
#define kKelvinatorCool        1
#define kKelvinatorDry         2
#define kKelvinatorFan         3
#define kKelvinatorHeat        4
#define kKelvinatorBasicFanMax 3
#define kKelvinatorFanAuto     0
#define kKelvinatorFanMin      1
#define kKelvinatorFanMax      5
#define kKelvinatorMinTemp     16
#define kKelvinatorMaxTemp     30
#define kKelvinatorAutoTemp    25

#define kKelvinatorSwingVOff         0x0
#define kKelvinatorSwingVAuto        0x1
#define kKelvinatorSwingVHighest     0x2
#define kKelvinatorSwingVUpperMiddle 0x3
#define kKelvinatorSwingVMiddle      0x4
#define kKelvinatorSwingVLowerMiddle 0x5
#define kKelvinatorSwingVLowest      0x6
#define kKelvinatorSwingVLowAuto     0x7
#define kKelvinatorSwingVMiddleAuto  0x9
#define kKelvinatorSwingVHighAuto    0xB

void sendKelvinator(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
bool decodeKelvinator(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);

uint8_t kelvinatorCalcBlockChecksum(const uint8_t *block, const uint16_t length);

void kelvinatorAcStateReset(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSend(ir_send_ctx_t *sctx, KelvinatorProtocol *Kelvinator_, const uint16_t repeat);
void kelvinatorAcBegin(void);
void kelvinatorAcOn(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcOff(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetPower(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetPower(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetTemp(KelvinatorProtocol *Kelvinator_, const uint8_t degrees);
uint8_t kelvinatorAcGetTemp(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetFan(KelvinatorProtocol *Kelvinator_, const uint8_t speed);
uint8_t kelvinatorAcGetFan(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetMode(KelvinatorProtocol *Kelvinator_, const uint8_t mode);
uint8_t kelvinatorAcGetMode(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetSwingVertical(KelvinatorProtocol *Kelvinator_,
                                  const bool automatic, const uint8_t position);
bool kelvinatorAcGetSwingVerticalAuto(KelvinatorProtocol *Kelvinator_);
uint8_t kelvinatorAcGetSwingVerticalPosition(KelvinatorProtocol *Kelvinator_);
uint8_t kelvinatorAcConvertSwingV(const swingv_t swingv);
void kelvinatorAcSetSwingHorizontal(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetSwingHorizontal(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetQuiet(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetQuiet(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetIonFilter(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetIonFilter(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetLight(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetLight(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetXFan(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetXFan(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcSetTurbo(KelvinatorProtocol *Kelvinator_, const bool on);
bool kelvinatorAcGetTurbo(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcGetRaw(KelvinatorProtocol *Kelvinator_, uint8_t *output);
void kelvinatorAcSetRaw(KelvinatorProtocol *Kelvinator_, const uint8_t new_code[]);
bool kelvinatorAcValidChecksum(const uint8_t state[], const uint16_t length);
uint8_t kelvinatorAcConvertMode(const opmode_t mode);
opmode_t kelvinatorAcToCommonMode(const uint8_t mode);
fanspeed_t kelvinatorAcToCommonFanSpeed(const uint8_t speed);
state_t kelvinatorAcToCommon(KelvinatorProtocol *Kelvinator_);
void kelvinatorAcToString(KelvinatorProtocol *Kelvinator_, char *buf, size_t cap);

#endif
