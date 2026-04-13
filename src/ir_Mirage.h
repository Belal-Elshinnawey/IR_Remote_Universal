// Copyright 2020-2021 David Conran (crankyoldgit)
// Supports:
//   Brand: Mirage,  Model: VLU series A/C
//   Brand: Maxell,  Model: MX-CH18CF A/C
//   Brand: Maxell,  Model: KKG9A-C1 remote
//   Brand: Tronitechnik,  Model: Reykir 9000 A/C
//   Brand: Tronitechnik,  Model: KKG29A-C1 remote

#ifndef IR_MIRAGE_H_
#define IR_MIRAGE_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t remote_state[kMirageStateLength];
    struct {

      uint8_t Header        :8;

      uint8_t Temp          :8;

      uint8_t pad2          :8;

      uint8_t pad3          :8;

      uint8_t Fan           :2;
      uint8_t pad4_a        :2;
      uint8_t Mode          :4;

      uint8_t pad5          :8;

      uint8_t pad6          :8;

      uint8_t pad7          :8;

      uint8_t pad8          :8;

      uint8_t pad9          :8;

      uint8_t pad10         :8;

      uint8_t pad11         :8;

      uint8_t pad12         :8;

      uint8_t pad13         :8;

      uint8_t Sum           :8;
    };
    struct {

      uint8_t k9_pad0       :8;

      uint8_t k9_pad1       :8;

      uint8_t k9_pad2       :8;

      uint8_t k9_pad3_a     :3;
      uint8_t Light_Kkg9ac1 :1;
      uint8_t k9_pad3_b     :4;

      uint8_t k9_pad4       :8;

      uint8_t k9_pad5_a     :1;
      uint8_t SwingAndPower :7;

      uint8_t k9_pad6_a     :7;
      uint8_t Sleep_Kkg9ac1 :1;

      uint8_t k9_pad7_a     :3;
      uint8_t Turbo_Kkg9ac1 :1;
      uint8_t k9_pad7_b     :4;

      uint8_t k9_pad8       :8;

      uint8_t k9_pad9       :8;

      uint8_t k9_pad10      :8;

      uint8_t Seconds       :8;

      uint8_t Minutes       :8;

      uint8_t Hours         :8;

      uint8_t k9_pad14      :8;
    };
    struct {

      uint8_t k29_pad0       :8;

      uint8_t k29_pad1       :8;

      uint8_t k29_pad2       :8;

      uint8_t Quiet          :1;
      uint8_t k29_pad3       :7;

      uint8_t k29_pad4_a     :2;
      uint8_t OffTimerEnable :1;
      uint8_t OnTimerEnable  :1;
      uint8_t k29_pad4_b     :3;
      uint8_t k29_pad4_c     :1;

      uint8_t SwingH         :1;
      uint8_t SwingV         :1;
      uint8_t LightToggle_Kkg29ac1 :1;
      uint8_t k29_pad5_a     :3;
      uint8_t Power          :2;

      uint8_t k29_pad6_a     :1;
      uint8_t Filter         :1;
      uint8_t k29_pad6_b     :1;
      uint8_t Sleep_Kkg29ac1 :1;
      uint8_t k29_pad6_c     :2;
      uint8_t RecycleHeat    :1;
      uint8_t k29_pad6_d     :1;

      uint8_t SensorTemp     :6;
      uint8_t CleanToggle    :1;
      uint8_t IFeel          :1;

      uint8_t OnTimerHours   :5;
      uint8_t k29_pad8_a     :2;
      uint8_t Turbo_Kkg29ac1 :1;

      uint8_t OnTimerMins    :6;
      uint8_t k29_pad9_a     :2;

      uint8_t OffTimerHours  :5;
      uint8_t k29_pad10_a    :3;

      uint8_t OffTimerMins   :6;
      uint8_t k29_pad11_a    :2;

      uint8_t k29_pad12      :8;

      uint8_t k29_pad13      :8;

      uint8_t k29_pad14      :8;
    };
  };
  mirage_ac_remote_model_t _model;
} MirageProtocol;

#define kMirageAcHeat    0x1
#define kMirageAcCool    0x2
#define kMirageAcDry     0x3
#define kMirageAcRecycle 0x4
#define kMirageAcFan     0x5

#define kMirageAcFanAuto 0x0
#define kMirageAcFanHigh 0x1
#define kMirageAcFanMed  0x2
#define kMirageAcFanLow  0x3
#define kMirageAcKKG29AC1FanAuto 0x0
#define kMirageAcKKG29AC1FanHigh 0x1
#define kMirageAcKKG29AC1FanLow  0x2
#define kMirageAcKKG29AC1FanMed  0x3

#define kMirageAcMinTemp          16
#define kMirageAcMaxTemp          32
#define kMirageAcTempOffset       0x5C
#define kMirageAcSensorTempOffset 20
#define kMirageAcSensorTempMax    43

#define kMirageAcPowerOff         0x5F
#define kMirageAcSwingVOff        0x0
#define kMirageAcSwingVLowest     0x3
#define kMirageAcSwingVLow        0x5
#define kMirageAcSwingVMiddle     0x7
#define kMirageAcSwingVHigh       0x9
#define kMirageAcSwingVHighest    0xB
#define kMirageAcSwingVAuto       0xD

#define kMirageAcKKG29AC1PowerOn  0x0
#define kMirageAcKKG29AC1PowerOff 0x3

void sendMirage(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                const uint16_t repeat);
bool decodeMirage(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);

void mirageAcStateReset(MirageProtocol *Mirage_);
void mirageAcSend(ir_send_ctx_t *sctx, MirageProtocol *Mirage_, const uint16_t repeat);
void mirageAcBegin(void);
void mirageAcOn(MirageProtocol *Mirage_);
void mirageAcOff(MirageProtocol *Mirage_);
void mirageAcSetPower(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetPower(MirageProtocol *Mirage_);
void mirageAcSetTemp(MirageProtocol *Mirage_, const uint8_t degrees);
uint8_t mirageAcGetTemp(MirageProtocol *Mirage_);
void mirageAcSetFan(MirageProtocol *Mirage_, const uint8_t speed);
uint8_t mirageAcGetFan(MirageProtocol *Mirage_);
void mirageAcSetMode(MirageProtocol *Mirage_, const uint8_t mode);
uint8_t mirageAcGetMode(MirageProtocol *Mirage_);
void mirageAcGetRaw(MirageProtocol *Mirage_, uint8_t *output);
void mirageAcSetRaw(MirageProtocol *Mirage_, const uint8_t *data);
uint32_t mirageAcGetClock(MirageProtocol *Mirage_);
void mirageAcSetClock(MirageProtocol *Mirage_, const uint32_t nr_of_seconds);
void mirageAcSetTurbo(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetTurbo(MirageProtocol *Mirage_);
void mirageAcSetLight(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetLight(MirageProtocol *Mirage_);
void mirageAcSetSleep(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetSleep(MirageProtocol *Mirage_);
void mirageAcSetSwingV(MirageProtocol *Mirage_, const uint8_t position);
uint8_t mirageAcGetSwingV(MirageProtocol *Mirage_);
void mirageAcSetSwingH(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetSwingH(MirageProtocol *Mirage_);
void mirageAcSetQuiet(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetQuiet(MirageProtocol *Mirage_);
void mirageAcSetCleanToggle(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetCleanToggle(MirageProtocol *Mirage_);
void mirageAcSetFilter(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetFilter(MirageProtocol *Mirage_);
void mirageAcSetIFeel(MirageProtocol *Mirage_, const bool on);
bool mirageAcGetIFeel(MirageProtocol *Mirage_);
void mirageAcSetSensorTemp(MirageProtocol *Mirage_, const uint8_t degrees);
uint16_t mirageAcGetSensorTemp(MirageProtocol *Mirage_);
uint16_t mirageAcGetOnTimer(MirageProtocol *Mirage_);
uint16_t mirageAcGetOffTimer(MirageProtocol *Mirage_);
void mirageAcSetOnTimer(MirageProtocol *Mirage_, const uint16_t nr_of_mins);
void mirageAcSetOffTimer(MirageProtocol *Mirage_, const uint16_t nr_of_mins);
mirage_ac_remote_model_t mirageAcGetModel(MirageProtocol *Mirage_, const bool useRaw);
void mirageAcSetModel(MirageProtocol *Mirage_, const mirage_ac_remote_model_t model);
mirage_ac_remote_model_t mirageAcGetModelFromState(const uint8_t *state);
bool mirageAcValidChecksum(const uint8_t *data);
uint8_t mirageAcCalculateChecksum(const uint8_t *data);
uint8_t mirageAcConvertMode(const opmode_t mode);
uint8_t mirageAcConvertFan(const fanspeed_t speed,
                           const mirage_ac_remote_model_t model);
uint8_t mirageAcConvertSwingV(const swingv_t position);
opmode_t mirageAcToCommonMode(const uint8_t mode);
fanspeed_t mirageAcToCommonFanSpeed(const uint8_t speed,
                                    const mirage_ac_remote_model_t model);
swingv_t mirageAcToCommonSwingV(const uint8_t pos);
state_t mirageAcToCommon(MirageProtocol *Mirage_);
void mirageAcFromCommon(MirageProtocol *Mirage_, const state_t state);
void mirageAcToString(MirageProtocol *Mirage_, char *buf, size_t cap);

#endif
