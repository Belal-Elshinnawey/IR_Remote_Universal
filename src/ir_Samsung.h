
#ifndef IR_SAMSUNG_H_
#define IR_SAMSUNG_H_

#define __STDC_LIMIT_MACROS

#include <stddef.h>
#include "ir_Send.h"
#include "ir_Class.h"
#include "stdbool.h"
#include "stdint.h"

typedef struct {
  union {
    uint8_t raw[kSamsungAcExtendedStateLength];
    struct {

      uint8_t         :8;

      uint8_t         :4;
      uint8_t         :4;

      uint8_t         :4;
      uint8_t         :4;

      uint8_t         :8;

      uint8_t         :8;

      uint8_t         :4;
      uint8_t Sleep5  :1;
      uint8_t Quiet   :1;
      uint8_t         :2;

      uint8_t         :4;
      uint8_t Power1  :2;
      uint8_t         :2;

      uint8_t         :8;

      uint8_t         :4;
      uint8_t         :4;

      uint8_t         :4;
      uint8_t Swing   :3;
      uint8_t         :1;

      uint8_t               :1;
      uint8_t FanSpecial    :3;
      uint8_t Display       :1;
      uint8_t               :2;
      uint8_t CleanToggle10 :1;

      uint8_t Ion           :1;
      uint8_t CleanToggle11 :1;
      uint8_t               :2;
      uint8_t Temp          :4;

      uint8_t       :1;
      uint8_t Fan   :3;
      uint8_t Mode  :3;
      uint8_t       :1;

      uint8_t            :2;
      uint8_t BeepToggle :1;
      uint8_t            :1;
      uint8_t Power2     :2;
      uint8_t            :2;
    };
    struct {

      uint8_t                :8;

      uint8_t                :4;
      uint8_t Sum1Lower      :4;

      uint8_t Sum1Upper      :4;
      uint8_t                :4;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :4;
      uint8_t Sum2Lower      :4;

      uint8_t Sum2Upper      :4;
      uint8_t OffTimeMins    :3;
      uint8_t OffTimeHrs1    :1;

      uint8_t OffTimeHrs2    :4;
      uint8_t OnTimeMins     :3;
      uint8_t OnTimeHrs1     :1;

      uint8_t OnTimeHrs2     :4;
      uint8_t                :4;

      uint8_t OffTimeDay     :1;
      uint8_t OnTimerEnable  :1;
      uint8_t OffTimerEnable :1;
      uint8_t Sleep12        :1;
      uint8_t OnTimeDay      :1;
      uint8_t                :3;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :4;
      uint8_t Sum3Lower      :4;

      uint8_t Sum3Upper      :4;
      uint8_t                :4;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :8;

      uint8_t                :8;
    };
  };

  bool forceextended;
  bool lastsentpowerstate;
  bool userOnTimerEnable;
  bool userOffTimerEnable;
  bool Sleep;
  bool lastSleep;
  uint16_t OnTimer;
  uint16_t OffTimer;
  uint16_t lastOnTimer;
  uint16_t lastOffTimer;
} SamsungProtocol;

#define kSamsungAcMinTemp   16
#define kSamsungAcMaxTemp   30
#define kSamsungAcAutoTemp  25
#define kSamsungAcAuto  0
#define kSamsungAcCool  1
#define kSamsungAcDry  2
#define kSamsungAcFan  3
#define kSamsungAcHeat  4
#define kSamsungAcFanAuto  0
#define kSamsungAcFanLow  2
#define kSamsungAcFanMed  4
#define kSamsungAcFanHigh  5
#define kSamsungAcFanAuto2  6
#define kSamsungAcFanTurbo  7
#define kSamsungAcSectionLength 7
#define kSamsungAcPowerSection  0x1D20F00000000

  void IRSamsungAc(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted, const bool use_modulation);
  void samsungStateReset(SamsungProtocol *ac, const bool extended, const bool initialPower);
  void samsungOn(SamsungProtocol *ac);
  void samsungOff(SamsungProtocol *ac);
  void samsungSetPower(SamsungProtocol *ac, const bool on);
  void samsungSend(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat);
  void samsungSendExtended(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat);
  void samsungSendOn(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat);
  void samsungSendOff(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat);
  void samsungBegin(void);
  bool samsungGetPower(SamsungProtocol *ac);
  void samsungSetTemp(SamsungProtocol *ac, const uint8_t temp);
  uint8_t samsungGetTemp(SamsungProtocol *ac);
  void samsungSetFan(SamsungProtocol *ac, const uint8_t speed);
  uint8_t samsungGetFan(SamsungProtocol *ac);
  void samsungSetMode(SamsungProtocol *ac, const uint8_t mode);
  uint8_t samsungGetMode(SamsungProtocol *ac);
  void samsungSetSwing(SamsungProtocol *ac, const bool on);
  bool samsungGetSwing(SamsungProtocol *ac);
  void samsungSetSwingH(SamsungProtocol *ac, const bool on);
  bool samsungGetSwingH(SamsungProtocol *ac);
  void samsungSetBeep(SamsungProtocol *ac, const bool on);
  bool samsungGetBeep(SamsungProtocol *ac);
  void samsungSetClean(SamsungProtocol *ac, const bool on);
  bool samsungGetClean(SamsungProtocol *ac);
  void samsungSetQuiet(SamsungProtocol *ac, const bool on);
  bool samsungGetQuiet(SamsungProtocol *ac);
  void samsungSetPowerful(SamsungProtocol *ac, const bool on);
  bool samsungGetPowerful(SamsungProtocol *ac);
  void samsungSetBreeze(SamsungProtocol *ac, const bool on);
  bool samsungGetBreeze(SamsungProtocol *ac);
  void samsungSetEcono(SamsungProtocol *ac, const bool on);
  bool samsungGetEcono(SamsungProtocol *ac);
  void samsungSetDisplay(SamsungProtocol *ac, const bool on);
  bool samsungGetDisplay(SamsungProtocol *ac);
  void samsungSetIon(SamsungProtocol *ac, const bool on);
  bool samsungGetIon(SamsungProtocol *ac);
  uint16_t samsungGetOnTimer(SamsungProtocol *ac);
  void samsungSetOnTimer(SamsungProtocol *ac, const uint16_t nr_of_mins);
  uint16_t samsungGetOffTimer(SamsungProtocol *ac);
  void samsungSetOffTimer(SamsungProtocol *ac, const uint16_t nr_of_mins);
  uint16_t samsungGetSleepTimer(SamsungProtocol *ac);
  void samsungSetSleepTimer(SamsungProtocol *ac, const uint16_t nr_of_mins);
  void samsungGetRaw(SamsungProtocol *ac, uint8_t *output);
  void samsungSetRaw(SamsungProtocol *ac, const uint8_t new_code[], const uint16_t length);
  uint8_t samsungCalcSectionChecksum(const uint8_t *section);
  uint8_t samsungGetSectionChecksum(const uint8_t *section);
  bool samsungValidChecksum(const uint8_t state[], const uint16_t length);
  uint8_t samsungConvertMode(const opmode_t mode);
  uint8_t samsungConvertFan(const fanspeed_t speed);
  opmode_t samsungToCommonMode(const uint8_t mode);
  fanspeed_t samsungToCommonFanSpeed(const uint8_t speed);
  state_t samsungToCommon(SamsungProtocol *ac);
  void samsungToString(SamsungProtocol *ac, char *buf, size_t cap);
  void samsungChecksum(SamsungProtocol *ac);
  uint16_t _samsungGetOnTimer(SamsungProtocol *ac);
  uint16_t _samsungGetOffTimer(SamsungProtocol *ac);
  void _samsungSetOnTimer(SamsungProtocol *ac);
  void _samsungSetOffTimer(SamsungProtocol *ac);
  void _samsungSetSleepTimer(SamsungProtocol *ac);

#endif
