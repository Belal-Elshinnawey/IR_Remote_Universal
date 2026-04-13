// Copyright 2017 David Conran
#ifndef IR_MIDEA_H_
#define IR_MIDEA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

typedef struct {
  union {
    uint8_t remote_state[8];
    uint64_t raw;
    struct {

      uint8_t Sum;

      uint8_t SensorTemp    :7;
      uint8_t disableSensor :1;

      uint8_t               :1;
      uint8_t OffTimer      :6;
      uint8_t BeepDisable   :1;

      uint8_t Temp          :5;
      uint8_t useFahrenheit :1;
      uint8_t               :2;

      uint8_t Mode          :3;
      uint8_t Fan           :2;
      uint8_t               :1;
      uint8_t Sleep         :1;
      uint8_t Power         :1;

      uint8_t Type          :3;
      uint8_t Header        :5;
    };
  };

  bool _CleanToggle;
  bool _EconoToggle;
  bool _8CHeatToggle;
  bool _LightToggle;
  bool _Quiet;
  bool _Quiet_prev;
  bool _SwingVToggle;
  bool _TurboToggle;
} MideaProtocol;

#define kMideaACMinTempF            62
#define kMideaACMaxTempF            86
#define kMideaACMinTempC            17
#define kMideaACMaxTempC            30
#define kMideaACMinSensorTempC       0
#define kMideaACMaxSensorTempC      37
#define kMideaACMinSensorTempF      32
#define kMideaACMaxSensorTempF      99
#define kMideaACSensorTempOnTimerOff 0b1111111
#define kMideaACTimerOff             0b111111

#define kMideaACCool    0
#define kMideaACDry     1
#define kMideaACAuto    2
#define kMideaACHeat    3
#define kMideaACFan     4

#define kMideaACFanAuto 0
#define kMideaACFanLow  1
#define kMideaACFanMed  2
#define kMideaACFanHigh 3

#define kMideaACToggleSwingV     0xA201FFFFFF7CULL
#define kMideaACToggleEcono      0xA202FFFFFF7EULL
#define kMideaACToggleLight      0xA208FFFFFF75ULL
#define kMideaACToggleTurbo      0xA209FFFFFF74ULL
#define kMideaACToggleSelfClean  0xA20DFFFFFF70ULL
#define kMideaACToggle8CHeat     0xA20FFFFFFF73ULL
#define kMideaACQuietOn          0xA212FFFFFF6EULL
#define kMideaACQuietOff         0xA213FFFFFF6FULL

#define kMideaACTypeCommand 0b001
#define kMideaACTypeSpecial 0b010
#define kMideaACTypeFollow  0b100

void sendMidea(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeMidea(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);
void sendMidea24(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat);
bool decodeMidea24(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

void mideaAcStateReset(MideaProtocol *Midea_);
void mideaAcSend(ir_send_ctx_t *sctx, MideaProtocol *Midea_, const uint16_t repeat);
void mideaAcBegin(void);
void mideaAcOn(MideaProtocol *Midea_);
void mideaAcOff(MideaProtocol *Midea_);
void mideaAcSetPower(MideaProtocol *Midea_, const bool on);
bool mideaAcGetPower(MideaProtocol *Midea_);
bool mideaAcGetUseCelsius(MideaProtocol *Midea_);
void mideaAcSetUseCelsius(MideaProtocol *Midea_, const bool on);
void mideaAcSetTemp(MideaProtocol *Midea_, const uint8_t temp, const bool useCelsius);
uint8_t mideaAcGetTemp(MideaProtocol *Midea_, const bool celsius);
void mideaAcSetSensorTemp(MideaProtocol *Midea_, const uint8_t temp, const bool useCelsius);
uint8_t mideaAcGetSensorTemp(MideaProtocol *Midea_, const bool celsius);
void mideaAcSetEnableSensorTemp(MideaProtocol *Midea_, const bool on);
bool mideaAcGetEnableSensorTemp(MideaProtocol *Midea_);
void mideaAcSetFan(MideaProtocol *Midea_, const uint8_t fan);
uint8_t mideaAcGetFan(MideaProtocol *Midea_);
void mideaAcSetMode(MideaProtocol *Midea_, const uint8_t mode);
uint8_t mideaAcGetMode(MideaProtocol *Midea_);
void mideaAcSetRaw(MideaProtocol *Midea_, const uint64_t newState);
uint64_t mideaAcGetRaw(MideaProtocol *Midea_);
bool mideaAcValidChecksum(const uint64_t state);
void mideaAcSetSleep(MideaProtocol *Midea_, const bool on);
bool mideaAcGetSleep(MideaProtocol *Midea_);
bool mideaAcIsSwingVToggle(MideaProtocol *Midea_);
void mideaAcSetSwingVToggle(MideaProtocol *Midea_, const bool on);
bool mideaAcGetSwingVToggle(MideaProtocol *Midea_);
bool mideaAcIsEconoToggle(MideaProtocol *Midea_);
void mideaAcSetEconoToggle(MideaProtocol *Midea_, const bool on);
bool mideaAcGetEconoToggle(MideaProtocol *Midea_);
bool mideaAcIsTurboToggle(MideaProtocol *Midea_);
void mideaAcSetTurboToggle(MideaProtocol *Midea_, const bool on);
bool mideaAcGetTurboToggle(MideaProtocol *Midea_);
bool mideaAcIsLightToggle(MideaProtocol *Midea_);
void mideaAcSetLightToggle(MideaProtocol *Midea_, const bool on);
bool mideaAcGetLightToggle(MideaProtocol *Midea_);
bool mideaAcIsCleanToggle(MideaProtocol *Midea_);
void mideaAcSetCleanToggle(MideaProtocol *Midea_, const bool on);
bool mideaAcGetCleanToggle(MideaProtocol *Midea_);
bool mideaAcIs8CHeatToggle(MideaProtocol *Midea_);
void mideaAcSet8CHeatToggle(MideaProtocol *Midea_, const bool on);
bool mideaAcGet8CHeatToggle(MideaProtocol *Midea_);
bool mideaAcIsQuiet(MideaProtocol *Midea_);
void mideaAcSetQuiet(MideaProtocol *Midea_, const bool on);
void mideaAcSetQuietPrev(MideaProtocol *Midea_, const bool on, const bool prev);
bool mideaAcGetQuiet(MideaProtocol *Midea_);
uint8_t mideaAcGetType(MideaProtocol *Midea_);
bool mideaAcIsOnTimerEnabled(MideaProtocol *Midea_);
uint16_t mideaAcGetOnTimer(MideaProtocol *Midea_);
void mideaAcSetOnTimer(MideaProtocol *Midea_, const uint16_t mins);
bool mideaAcIsOffTimerEnabled(MideaProtocol *Midea_);
uint16_t mideaAcGetOffTimer(MideaProtocol *Midea_);
void mideaAcSetOffTimer(MideaProtocol *Midea_, const uint16_t mins);
uint8_t mideaAcConvertMode(const opmode_t mode);
uint8_t mideaAcConvertFan(const fanspeed_t speed);
opmode_t mideaAcToCommonMode(const uint8_t mode);
fanspeed_t mideaAcToCommonFanSpeed(const uint8_t speed);
state_t mideaAcToCommon(MideaProtocol *Midea_, const state_t *prev);
void mideaAcToString(MideaProtocol *Midea_, char *buf, size_t cap);

#endif
