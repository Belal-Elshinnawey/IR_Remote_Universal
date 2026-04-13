// Copyright 2009 Ken Shirriff
// Copyright 2015 Mark Szabo
// Copyright 2017 David Conran
#ifndef IRSEND_H_
#define IRSEND_H_
#include "stdbool.h"
#include "stdint.h"
#include <stddef.h>
#include "ir_Class.h"

#define kPeriodOffset  0

#define kDutyDefault  50
#define kDutyMax  100

#define kDefaultMessageGap  100000U

typedef struct ir_data_t {
  uint32_t duty_cycle_state;
  uint32_t duty_cycle_us;
} ir_data_t;

typedef int (*ir_send_hal_fn)(const ir_data_t *buffer, uint32_t length,
                              uint32_t carrier_hz, uint8_t duty_percent,
                              void *user_ctx);

typedef struct ir_send_ctx {

  uint16_t pin;
  uint8_t outputOn;
  uint8_t outputOff;
  bool modulation;
  uint8_t dutycycle;
  int8_t periodOffset;
  uint16_t onTimePeriod;
  uint16_t offTimePeriod;
  uint32_t carrier_hz;

  ir_data_t *burst_buf;
  uint32_t burst_cap;
  uint32_t burst_idx;

  ir_send_hal_fn send_hal;
  void *hal_ctx;
} ir_send_ctx_t;

void ir_set_send_hal(ir_send_ctx_t *sctx, ir_send_hal_fn fn, void *user_ctx);

void reset_ir_data_burst(ir_send_ctx_t *sctx);

bool send_ir_burst(ir_send_ctx_t *sctx);

typedef enum  {
  kOffOpMode  = -1,
  kAutoOpMode =  0,
  kCoolOpMode =  1,
  kHeatOpMode =  2,
  kDryOpMode  =  3,
  kFanOpMode  =  4,

  kLastOpmodeEnum = kFanOpMode,
}opmode_t;

typedef enum {
  kAutoFanSpeed =   0,
  kMinFanSpeed =    1,
  kLowFanSpeed =    2,
  kMediumFanSpeed = 3,
  kHighFanSpeed =   4,
  kMaxFanSpeed =    5,

  kLastFanspeedEnum = kMaxFanSpeed,
}fanspeed_t;

typedef enum{
  kOffSwingV =    -1,
  kAutoSwingV =    0,
  kHighestSwingV = 1,
  kHighSwingV =    2,
  kMiddleSwingV =  3,
  kLowSwingV = 4,
  kLowestSwingV =  5,

  kLastSwingvEnum = kLowestSwingV,
}swingv_t;

typedef enum{
  kOffSwingH =     -1,
  kAutoSwingH =     0,
  kLeftMaxSwingH =  1,
  kLeftSwingH =     2,
  kMiddleSwingH =   3,
  kRightSwingH =    4,
  kRightMaxSwingH = 5,
  kWideSwingH =     6,

  kLastSwinghEnum = kWideSwingH,
}swingh_t;

typedef struct  {
  decode_type_t protocol;
  int16_t model;
  bool power;
  opmode_t mode;
  float degrees;
  bool celsius;
  fanspeed_t fanspeed;
  swingv_t swingv;
  swingh_t swingh;
  bool quiet;
  bool turbo;
  bool econo;
  bool light;
  bool filter;
  bool clean;
  bool beep;
  int16_t sleep;
  int16_t clock;
}state_t;

extern state_t state_t_init;

typedef enum  {
  ARRAH2E = 1,

  ARDB1,
  ARREB1E,

  ARJW2,
  ARRY4,
  ARREW4E,
}fujitsu_ac_remote_model_t;

typedef enum  {
  YAW1F = 1,
  YBOFB,
  YX1FSF,

}gree_ac_remote_model_t;

typedef enum  {
  V9014557_A = 1,
  V9014557_B,
}haier_ac176_remote_model_t;

typedef enum  {
  R_LT0541_HTA_A = 1,
  R_LT0541_HTA_B,
} hitachi_ac1_remote_model_t;

typedef enum {
  KKG9AC1 = 1,
  KKG29AC1,
} mirage_ac_remote_model_t;

typedef enum  {
  kPanasonicUnknown = 0,
  kPanasonicLke = 1,
  kPanasonicNke = 2,
  kPanasonicDke = 3,
  kPanasonicJke = 4,
  kPanasonicCkp = 5,
  kPanasonicRkr = 6,
}panasonic_ac_remote_model_t;

typedef enum  {
  A907 = 1,
  A705 = 2,
  A903 = 3,
}sharp_ac_remote_model_t;

typedef enum  {
  TAC09CHSD = 1,
  GZ055BE1 = 2,
}tcl_ac_remote_model_t;

typedef enum  {
  kVoltasUnknown = 0,
  kVoltas122LZF = 1,
}voltas_ac_remote_model_t;

typedef enum  {
  DG11J13A = 1,
  DG11J191,
}whirlpool_ac_remote_model_t;

typedef enum  {
  GE6711AR2853M = 1,
  AKB75215403,
  AKB74955603,
  AKB73757604,
  LG6711A20083V,
}lg_ac_remote_model_t;

  void IRsend(ir_send_ctx_t *sctx, uint16_t IRsendPin, bool inverted,bool use_modulation);
  void enableIROut(ir_send_ctx_t *sctx, uint32_t freq, uint8_t duty );
  void sendRaw(ir_send_ctx_t *sctx, const uint16_t buf[], const uint16_t len, const uint16_t hz);
  void sendData(ir_send_ctx_t *sctx, uint16_t onemark, uint32_t onespace, uint16_t zeromark,
                uint32_t zerospace, uint64_t data, uint16_t nbits,
                bool MSBfirst);
  void sendManchesterData(ir_send_ctx_t *sctx, const uint16_t half_period, const uint64_t data,
                          const uint16_t nbits, const bool MSBfirst,
                          const bool GEThomas);
  void sendManchester(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                      const uint16_t half_period, const uint16_t footermark,
                      const uint32_t gap, const uint64_t data,
                      const uint16_t nbits, const uint16_t frequency,
                      const bool MSBfirst,
                      const uint16_t repeat,
                      const uint8_t dutycycle,
                      const bool GEThomas);
  void sendGeneric64(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                   const uint16_t onemark, const uint32_t onespace,
                   const uint16_t zeromark, const uint32_t zerospace,
                   const uint16_t footermark, const uint32_t gap,
                   const uint64_t data, const uint16_t nbits,
                   const uint16_t frequency, const bool MSBfirst,
                   const uint16_t repeat, const uint8_t dutycycle);
  void sendGenericMT(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                   const uint16_t onemark, const uint32_t onespace,
                   const uint16_t zeromark, const uint32_t zerospace,
                   const uint16_t footermark, const uint32_t gap,
                   const uint32_t mesgtime, const uint64_t data,
                   const uint16_t nbits, const uint16_t frequency,
                   const bool MSBfirst, const uint16_t repeat,
                   const uint8_t dutycycle);
  void sendGeneric8(ir_send_ctx_t *sctx, const uint16_t headermark, const uint32_t headerspace,
                   const uint16_t onemark, const uint32_t onespace,
                   const uint16_t zeromark, const uint32_t zerospace,
                   const uint16_t footermark, const uint32_t gap,
                   const uint8_t *dataptr, const uint16_t nbytes,
                   const uint16_t frequency, const bool MSBfirst,
                   const uint16_t repeat, const uint8_t dutycycle);
  uint16_t minRepeats(const decode_type_t protocol);
  uint16_t defaultBits(const decode_type_t protocol);
  bool ir_send(ir_send_ctx_t *sctx, const decode_type_t type, const uint64_t data,
            const uint16_t nbits, const uint16_t repeat);
  bool sendState(ir_send_ctx_t *sctx, const decode_type_t type, const uint8_t *state,
            const uint16_t nbytes);
void add_ir_single_mark(ir_send_ctx_t *sctx, uint32_t mark_value, uint32_t space_value);
  void sendNEC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
               uint16_t repeat );
  uint32_t encodeNEC(uint16_t address, uint16_t command);

  void sendSony(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat );
  void sendSony38(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat);
  uint32_t encodeSony(const uint16_t nbits, const uint16_t command,
                      const uint16_t address, const uint16_t extended);
  void sendSherwood(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits,
                    uint16_t repeat);
  void sendSAMSUNG(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                   const uint16_t repeat );
  uint32_t encodeSAMSUNG(const uint8_t customer, const uint8_t command);
  void sendSamsung36(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);
  void sendSamsungAC(ir_send_ctx_t *sctx, const uint8_t * data,
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendLG(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
              uint16_t repeat );
  void sendLG2(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
               uint16_t repeat );
  uint32_t encodeLG(uint16_t address, uint16_t command);
  uint32_t encodeSharp(const uint16_t address, const uint16_t command,
                       const uint16_t expansion , const uint16_t check ,
                       const bool MSBfirst );
  void sendSharp(ir_send_ctx_t *sctx, const uint16_t address, const uint16_t command,
                 const uint16_t nbits ,
                 const uint16_t repeat );
  void sendSharpRaw(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                    const uint16_t repeat );
  void sendSharpAc(ir_send_ctx_t *sctx, const unsigned char data[],
                   const uint16_t nbytes ,
                   const uint16_t repeat );
  void sendJVC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
               uint16_t repeat );
  uint16_t encodeJVC(uint8_t address, uint8_t command);
  void sendDenon(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                 uint16_t repeat );
  void sendSanyoLC7461(ir_send_ctx_t *sctx, const uint64_t data,
                       const uint16_t nbits ,
                       const uint16_t repeat );
  void sendSanyoAc(ir_send_ctx_t *sctx, const uint8_t *data,
                   const uint16_t nbytes ,
                   const uint16_t repeat );
  void sendSanyoAc88(ir_send_ctx_t *sctx, const uint8_t *data,
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendSanyoAc152(ir_send_ctx_t *sctx, const uint8_t *data,
                     const uint16_t nbytes ,
                     const uint16_t repeat );

  void sendDISH(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                uint16_t repeat );
  void sendPanasonic64(ir_send_ctx_t *sctx, const uint64_t data,
                       const uint16_t nbits ,
                       const uint16_t repeat );
  void sendPanasonic(ir_send_ctx_t *sctx, const uint16_t address, const uint32_t data,
                     const uint16_t nbits ,
                     const uint16_t repeat );
  uint64_t encodePanasonic(const uint16_t manufacturer, const uint8_t device,
                           const uint8_t subdevice, const uint8_t function);
  void sendRC5(ir_send_ctx_t *sctx, const uint64_t data, uint16_t nbits,
               const uint16_t repeat );
  uint16_t encodeRC5(const uint8_t address, const uint8_t command,
                     const bool key_released );
  uint16_t encodeRC5X(const uint8_t address, const uint8_t command,
                      const bool key_released );
  uint64_t toggleRC5(const uint64_t data);
  void sendRC6(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
               const uint16_t repeat );
  uint64_t encodeRC6(const uint32_t address, const uint8_t command,
                     const uint16_t mode );
  uint64_t toggleRC6(const uint64_t data, const uint16_t nbits );
  void sendRCMM(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                uint16_t repeat );
  void sendCOOLIX(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                  const uint16_t repeat );
  void sendCoolix48(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                    const uint16_t repeat );
  void sendWhynter(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                   const uint16_t repeat );
  void sendMirage(ir_send_ctx_t *sctx, const unsigned char data[],
                  const uint16_t nbytes ,
                  const uint16_t repeat );
  void sendMitsubishi(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                      uint16_t repeat );
  void sendMitsubishi136(ir_send_ctx_t *sctx, const unsigned char data[],
                         const uint16_t nbytes ,
                         const uint16_t repeat );
  void sendMitsubishi112(ir_send_ctx_t *sctx, const unsigned char data[],
                         const uint16_t nbytes ,
                         const uint16_t repeat );
  void sendMitsubishi2(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                       uint16_t repeat );
  void sendMitsubishiAC(ir_send_ctx_t *sctx, const unsigned char data[],
                        const uint16_t nbytes ,
                        const uint16_t repeat );
  void sendMitsubishiHeavy88(
      ir_send_ctx_t *sctx, const unsigned char data[],
      const uint16_t nbytes ,
      const uint16_t repeat );
  void sendMitsubishiHeavy152(
      ir_send_ctx_t *sctx, const unsigned char data[],
      const uint16_t nbytes ,
      const uint16_t repeat );
  void sendFujitsuAC(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                     const uint16_t repeat );
  void sendInax(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                const uint16_t repeat );
  void sendGC(ir_send_ctx_t *sctx, uint16_t buf[], uint16_t len);
  void sendKelvinator(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendDaikin(ir_send_ctx_t *sctx, const unsigned char data[],
                  const uint16_t nbytes ,
                  const uint16_t repeat );
  void sendDaikin64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                    const uint16_t repeat );
  void sendDaikin128(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendDaikin152(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendDaikin160(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendDaikin176(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendDaikin2(ir_send_ctx_t *sctx, const unsigned char data[],
                   const uint16_t nbytes ,
                   const uint16_t repeat );
  void sendDaikin200(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendDaikin216(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendDaikin312(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat);
  void sendAiwaRCT501(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                      uint16_t repeat );
  void sendGree64(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                const uint16_t repeat );
  void sendGree(ir_send_ctx_t *sctx, const uint8_t data[], const uint16_t nbytes ,
                const uint16_t repeat );
  void sendGoodweather(ir_send_ctx_t *sctx, const uint64_t data,
                       const uint16_t nbits ,
                       const uint16_t repeat );
  void sendPronto(ir_send_ctx_t *sctx, uint16_t data[], uint16_t len, uint16_t repeat );
  void sendArgo(ir_send_ctx_t *sctx, const unsigned char data[],
                const uint16_t nbytes ,
                const uint16_t repeat );
  void sendTrotec(ir_send_ctx_t *sctx, const unsigned char data[],
                  const uint16_t nbytes ,
                  const uint16_t repeat );
  void sendTrotec3550(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendNikai(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                 uint16_t repeat);
  void sendToshibaAC(ir_send_ctx_t *sctx, const uint8_t data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendMidea(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits,
                 uint16_t repeat );
  void sendMidea24(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                   const uint16_t repeat );
  void sendMagiQuest(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                     const uint16_t repeat );
  uint64_t encodeMagiQuest(const uint32_t wand_id, const uint16_t magnitude);
  void sendLasertag(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                    uint16_t repeat );
  void sendCarrierAC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                     uint16_t repeat );
  void sendCarrierAC40(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                       uint16_t repeat );
  void sendCarrierAC64(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                       uint16_t repeat );
  void sendCarrierAC128(ir_send_ctx_t *sctx, const uint8_t data[],
                        uint16_t nbytes ,
                        uint16_t repeat );
  void sendHaierAC(ir_send_ctx_t *sctx, const unsigned char data[],
                   const uint16_t nbytes ,
                   const uint16_t repeat );
  void sendHaierACYRW02(ir_send_ctx_t *sctx, const unsigned char data[],
                        const uint16_t nbytes ,
                        const uint16_t repeat );
  void sendHaierAC160(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendHaierAC176(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendHitachiAC(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendHitachiAC1(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendHitachiAC2(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendHitachiAc3(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes,

                      const uint16_t repeat );
  void sendHitachiAc264(ir_send_ctx_t *sctx, const unsigned char data[],
                        const uint16_t nbytes ,
                        const uint16_t repeat );
  void sendHitachiAc296(ir_send_ctx_t *sctx, const unsigned char data[],
                        const uint16_t nbytes ,
                        const uint16_t repeat );
  void sendHitachiAc344(ir_send_ctx_t *sctx, const unsigned char data[],
                        const uint16_t nbytes ,
                        const uint16_t repeat );
  void sendHitachiAc424(ir_send_ctx_t *sctx, const unsigned char data[],
                        const uint16_t nbytes ,
                        const uint16_t repeat );
  void sendGICable(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                   uint16_t repeat );
  void sendWhirlpoolAC(ir_send_ctx_t *sctx, const unsigned char data[],
                       const uint16_t nbytes ,
                       const uint16_t repeat );
  void sendLutron(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits,
                  uint16_t repeat );
  void sendElectraAC(ir_send_ctx_t *sctx, const unsigned char data[],
                     const uint16_t nbytes ,
                     const uint16_t repeat );
  void sendPanasonicAC(ir_send_ctx_t *sctx, const unsigned char data[],
                       const uint16_t nbytes ,
                       const uint16_t repeat );
  void sendPanasonicAC32(ir_send_ctx_t *sctx, const uint64_t data,
                         const uint16_t nbits ,
                         const uint16_t repeat);
  void sendPioneer(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                   const uint16_t repeat );
  uint64_t encodePioneer(uint16_t address, uint16_t command);
  void sendMWM(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
               const uint16_t repeat);
  void sendVestelAc(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                    const uint16_t repeat );
  void sendTcl96Ac(ir_send_ctx_t *sctx, const unsigned char data[],
                    const uint16_t nbytes ,
                    const uint16_t repeat );
  void sendTcl112Ac(ir_send_ctx_t *sctx, const unsigned char data[],
                    const uint16_t nbytes ,
                    const uint16_t repeat );
  void sendTeco(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                const uint16_t repeat);
  void sendLegoPf(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                  const uint16_t repeat);
  void sendNeoclima(ir_send_ctx_t *sctx, const unsigned char data[],
                    const uint16_t nbytes ,
                    const uint16_t repeat );
  void sendAmcor(ir_send_ctx_t *sctx, const unsigned char data[],
                 const uint16_t nbytes ,
                 const uint16_t repeat );
  void sendEpson(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                 uint16_t repeat );
  void sendSymphony(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                    uint16_t repeat );
  void sendAirwell(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                   uint16_t repeat );
  void sendDelonghiAc(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                      uint16_t repeat );
  void sendDoshisha(ir_send_ctx_t *sctx, const uint64_t data, uint16_t nbits ,
                    const uint16_t repeat );
  uint64_t encodeDoshisha(const uint8_t command, const uint8_t channel );
  void sendMultibrackets(ir_send_ctx_t *sctx, const uint64_t data,
                         const uint16_t nbits ,
                         const uint16_t repeat );
  void sendTechnibelAc(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits ,
                       uint16_t repeat );
  void sendCoronaAc(ir_send_ctx_t *sctx, const uint8_t data[],
                    const uint16_t nbytes,
                    const uint16_t repeat );
  void sendZepeal(ir_send_ctx_t *sctx, const uint64_t data,
                  const uint16_t nbits ,
                  const uint16_t repeat );
  void sendVoltas(ir_send_ctx_t *sctx, const unsigned char data[],
                  const uint16_t nbytes ,
                  const uint16_t repeat );
  void sendMetz(ir_send_ctx_t *sctx, const uint64_t data,
                const uint16_t nbits ,
                const uint16_t repeat );
    uint32_t encodeMetz(const uint8_t address, const uint8_t command,
                             const bool toggle);
  void sendTranscold(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                     const uint16_t repeat);
  void sendElitescreens(ir_send_ctx_t *sctx, const uint64_t data,
                        const uint16_t nbits ,
                        const uint16_t repeat );

  void sendMilestag2(ir_send_ctx_t *sctx, const uint64_t data,
                     const uint16_t nbits ,
                     const uint16_t repeat );
  void sendEcoclim(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                   const uint16_t repeat);
  void sendXmp(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
               const uint16_t repeat );
  void sendTruma(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                 const uint16_t repeat );
  void sendTeknopoint(ir_send_ctx_t *sctx, const unsigned char data[],
                      const uint16_t nbytes ,
                      const uint16_t repeat );
  void sendKelon(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                 const uint16_t repeat );
  void sendKelon168(ir_send_ctx_t *sctx, const unsigned char data[],
                    const uint16_t nbytes ,
                    const uint16_t repeat );
  void sendBose(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                const uint16_t repeat );
  void sendArris(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                 const uint16_t repeat );
    uint32_t toggleArrisRelease(const uint32_t data);
    uint32_t encodeArris(const uint32_t command, const bool release);
  void sendRhoss(ir_send_ctx_t *sctx, const unsigned char data[],
                 const uint16_t nbytes ,
                 const uint16_t repeat );
  void sendAirton(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                  const uint16_t repeat );
  void sendToto(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits ,
                const uint16_t repeat );
  void sendClimaButler(ir_send_ctx_t *sctx, const uint64_t data,
                       const uint16_t nbits ,
                       const uint16_t repeat );
  void sendBosch144(ir_send_ctx_t *sctx, const unsigned char data[],
                    const uint16_t nbytes ,
                    const uint16_t repeat );

  uint32_t calcUSecPeriod(uint32_t hz, bool use_offset );
  void _sendSony(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat, const uint16_t freq);

#endif
