// Copyright 2019 David Conran
#ifndef IR_MITSUBISHIHEAVY_H_
#define IR_MITSUBISHIHEAVY_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef union {
  uint8_t raw[kMitsubishiHeavy152StateLength];
  struct {

    uint8_t Sig[5];

    uint8_t Mode  :3;
    uint8_t Power :1;
    uint8_t       :1;
    uint8_t Clean :1;
    uint8_t Filter:1;
    uint8_t       :1;

    uint8_t       :8;

    uint8_t Temp  :4;
    uint8_t       :4;

    uint8_t       :8;

    uint8_t Fan   :4;
    uint8_t       :4;

    uint8_t       :8;

    uint8_t         :1;
    uint8_t Three   :1;
    uint8_t         :2;
    uint8_t D       :1;
    uint8_t SwingV  :3;

    uint8_t         :8;

    uint8_t SwingH  :4;
    uint8_t         :4;

    uint8_t         :8;

    uint8_t         :6;
    uint8_t Night   :1;
    uint8_t Silent  :1;
  };
} MitsubishiHeavy152Protocol;

typedef union {
  uint8_t raw[kMitsubishiHeavy88StateLength];
  struct {

    uint8_t Sig[5];

    uint8_t         :1;
    uint8_t SwingV5 :1;
    uint8_t SwingH1 :2;
    uint8_t         :1;
    uint8_t Clean   :1;
    uint8_t SwingH2 :2;

    uint8_t         :8;

    uint8_t         :3;
    uint8_t SwingV7 :2;
    uint8_t Fan     :3;

    uint8_t       :8;

    uint8_t Mode  :3;
    uint8_t Power :1;
    uint8_t Temp  :4;
  };
} MitsubishiHeavy88Protocol;

#define kMitsubishiHeavySigLength 5

#define kMitsubishiHeavyAuto 0
#define kMitsubishiHeavyCool 1
#define kMitsubishiHeavyDry  2
#define kMitsubishiHeavyFan  3
#define kMitsubishiHeavyHeat 4

#define kMitsubishiHeavyMinTemp 17
#define kMitsubishiHeavyMaxTemp 31

#define kMitsubishiHeavy152FanAuto  0x0
#define kMitsubishiHeavy152FanLow   0x1
#define kMitsubishiHeavy152FanMed   0x2
#define kMitsubishiHeavy152FanHigh  0x3
#define kMitsubishiHeavy152FanMax   0x4
#define kMitsubishiHeavy152FanEcono 0x6
#define kMitsubishiHeavy152FanTurbo 0x8

#define kMitsubishiHeavy152SwingVAuto    0
#define kMitsubishiHeavy152SwingVHighest 1
#define kMitsubishiHeavy152SwingVHigh    2
#define kMitsubishiHeavy152SwingVMiddle  3
#define kMitsubishiHeavy152SwingVLow     4
#define kMitsubishiHeavy152SwingVLowest  5
#define kMitsubishiHeavy152SwingVOff     6

#define kMitsubishiHeavy152SwingHAuto      0
#define kMitsubishiHeavy152SwingHLeftMax   1
#define kMitsubishiHeavy152SwingHLeft      2
#define kMitsubishiHeavy152SwingHMiddle    3
#define kMitsubishiHeavy152SwingHRight     4
#define kMitsubishiHeavy152SwingHRightMax  5
#define kMitsubishiHeavy152SwingHRightLeft 6
#define kMitsubishiHeavy152SwingHLeftRight 7
#define kMitsubishiHeavy152SwingHOff       8

#define kMitsubishiHeavy88SwingHSize 2
#define kMitsubishiHeavy88SwingHOff       0x0
#define kMitsubishiHeavy88SwingHAuto      0x8
#define kMitsubishiHeavy88SwingHLeftMax   0x1
#define kMitsubishiHeavy88SwingHLeft      0x5
#define kMitsubishiHeavy88SwingHMiddle    0x9
#define kMitsubishiHeavy88SwingHRight     0xD
#define kMitsubishiHeavy88SwingHRightMax  0x2
#define kMitsubishiHeavy88SwingHRightLeft 0xA
#define kMitsubishiHeavy88SwingHLeftRight 0x6
#define kMitsubishiHeavy88SwingH3D        0xE

#define kMitsubishiHeavy88FanAuto  0
#define kMitsubishiHeavy88FanLow   2
#define kMitsubishiHeavy88FanMed   3
#define kMitsubishiHeavy88FanHigh  4
#define kMitsubishiHeavy88FanTurbo 6
#define kMitsubishiHeavy88FanEcono 7

#define kMitsubishiHeavy88SwingVByte5Size 1

#define kMitsubishiHeavy88SwingVOff       0x0
#define kMitsubishiHeavy88SwingVAuto      0x4
#define kMitsubishiHeavy88SwingVHighest   0x6
#define kMitsubishiHeavy88SwingVHigh      0x1
#define kMitsubishiHeavy88SwingVMiddle    0x3
#define kMitsubishiHeavy88SwingVLow       0x5
#define kMitsubishiHeavy88SwingVLowest    0x7

void sendMitsubishiHeavy88(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                           const uint16_t repeat);
void sendMitsubishiHeavy152(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                            const uint16_t repeat);

bool decodeMitsubishiHeavy(decode_results *results, uint16_t offset,
                           const uint16_t nbits, const bool strict);

void IRMitsubishiHeavy152Ac(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                            const bool use_modulation);
void mitsubishiHeavy152StateReset(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);
void mitsubishiHeavy152Send(ir_send_ctx_t *sctx, MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint16_t repeat);
void mitsubishiHeavy152Begin(void);
void mitsubishiHeavy152On(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);
void mitsubishiHeavy152Off(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetPower(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetPower(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetTemp(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t temp);
uint8_t mitsubishiHeavy152GetTemp(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetFan(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t speed);
uint8_t mitsubishiHeavy152GetFan(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetMode(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t mode);
uint8_t mitsubishiHeavy152GetMode(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetSwingVertical(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t pos);
uint8_t mitsubishiHeavy152GetSwingVertical(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);
void mitsubishiHeavy152SetSwingHorizontal(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t pos);
uint8_t mitsubishiHeavy152GetSwingHorizontal(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetNight(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetNight(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152Set3D(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152Get3D(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetSilent(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetSilent(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetFilter(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetFilter(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetClean(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetClean(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetTurbo(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetTurbo(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152SetEcono(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const bool on);
bool mitsubishiHeavy152GetEcono(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);

void mitsubishiHeavy152GetRaw(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, uint8_t *output);
void mitsubishiHeavy152SetRaw(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, const uint8_t *data);

bool mitsubishiHeavy152CheckZmsSig(const uint8_t *state);
bool mitsubishiHeavy152ValidChecksum(const uint8_t *state,
                                     const uint16_t length);
uint8_t mitsubishiHeavy152ConvertMode(const opmode_t mode);
uint8_t mitsubishiHeavy152ConvertFan(const fanspeed_t speed);
uint8_t mitsubishiHeavy152ConvertSwingV(const swingv_t position);
uint8_t mitsubishiHeavy152ConvertSwingH(const swingh_t position);
opmode_t mitsubishiHeavy152ToCommonMode(const uint8_t mode);
fanspeed_t mitsubishiHeavy152ToCommonFanSpeed(const uint8_t speed);
swingv_t mitsubishiHeavy152ToCommonSwingV(const uint8_t pos);
swingh_t mitsubishiHeavy152ToCommonSwingH(const uint8_t pos);
state_t mitsubishiHeavy152ToCommon(MitsubishiHeavy152Protocol *MitsubishiHeavy152_);
void mitsubishiHeavy152ToString(MitsubishiHeavy152Protocol *MitsubishiHeavy152_, char *buf, size_t cap);

void IRMitsubishiHeavy88Ac(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                           const bool use_modulation);
void mitsubishiHeavy88StateReset(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);
void mitsubishiHeavy88Send(ir_send_ctx_t *sctx, MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint16_t repeat);
void mitsubishiHeavy88Begin(void);
void mitsubishiHeavy88On(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);
void mitsubishiHeavy88Off(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetPower(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on);
bool mitsubishiHeavy88GetPower(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetTemp(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t temp);
uint8_t mitsubishiHeavy88GetTemp(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetFan(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t speed);
uint8_t mitsubishiHeavy88GetFan(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetMode(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t mode);
uint8_t mitsubishiHeavy88GetMode(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetSwingVertical(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t pos);
uint8_t mitsubishiHeavy88GetSwingVertical(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);
void mitsubishiHeavy88SetSwingHorizontal(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t pos);
uint8_t mitsubishiHeavy88GetSwingHorizontal(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetTurbo(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on);
bool mitsubishiHeavy88GetTurbo(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetEcono(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on);
bool mitsubishiHeavy88GetEcono(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88Set3D(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on);
bool mitsubishiHeavy88Get3D(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88SetClean(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const bool on);
bool mitsubishiHeavy88GetClean(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);

void mitsubishiHeavy88GetRaw(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, uint8_t *output);
void mitsubishiHeavy88SetRaw(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, const uint8_t *data);

bool mitsubishiHeavy88CheckZjsSig(const uint8_t *state);
bool mitsubishiHeavy88ValidChecksum(const uint8_t *state,
                                    const uint16_t length);
uint8_t mitsubishiHeavy88ConvertMode(const opmode_t mode);
uint8_t mitsubishiHeavy88ConvertFan(const fanspeed_t speed);
uint8_t mitsubishiHeavy88ConvertSwingV(const swingv_t position);
uint8_t mitsubishiHeavy88ConvertSwingH(const swingh_t position);
fanspeed_t mitsubishiHeavy88ToCommonFanSpeed(const uint8_t speed);
swingv_t mitsubishiHeavy88ToCommonSwingV(const uint8_t pos);
swingh_t mitsubishiHeavy88ToCommonSwingH(const uint8_t pos);
state_t mitsubishiHeavy88ToCommon(MitsubishiHeavy88Protocol *MitsubishiHeavy88_);
void mitsubishiHeavy88ToString(MitsubishiHeavy88Protocol *MitsubishiHeavy88_, char *buf, size_t cap);

#endif
