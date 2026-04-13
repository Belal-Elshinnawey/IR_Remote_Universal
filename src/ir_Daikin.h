// Copyright 2016 sillyfrog
// Copyright 2017 sillyfrog, crankyoldgit
// Copyright 2018-2022 crankyoldgit
// Copyright 2019 pasna (IRDaikin160 class / Daikin176 class)

// Supports:
//   Brand: Daikin,  Model: ARC433** remote (DAIKIN)
//   Brand: Daikin,  Model: ARC477A1 remote (DAIKIN2)
//   Brand: Daikin,  Model: FTXZ25NV1B A/C (DAIKIN2)
//   Brand: Daikin,  Model: FTXZ35NV1B A/C (DAIKIN2)
//   Brand: Daikin,  Model: FTXZ50NV1B A/C (DAIKIN2)
//   Brand: Daikin,  Model: ARC433B69 remote (DAIKIN216)
//   Brand: Daikin,  Model: ARC423A5 remote (DAIKIN160)
//   Brand: Daikin,  Model: FTE12HV2S A/C
//   Brand: Daikin,  Model: BRC4C153 remote (DAIKIN176)
//   Brand: Daikin,  Model: FFQ35B8V1B A/C (DAIKIN176)
//   Brand: Daikin,  Model: BRC4C151 remote (DAIKIN176)
//   Brand: Daikin,  Model: 17 Series FTXB09AXVJU A/C (DAIKIN128)
//   Brand: Daikin,  Model: 17 Series FTXB12AXVJU A/C (DAIKIN128)
//   Brand: Daikin,  Model: 17 Series FTXB24AXVJU A/C (DAIKIN128)
//   Brand: Daikin,  Model: BRC52B63 remote (DAIKIN128)
//   Brand: Daikin,  Model: ARC480A5 remote (DAIKIN152)
//   Brand: Daikin,  Model: FFN-C/FCN-F Series A/C (DAIKIN64)
//   Brand: Daikin,  Model: DGS01 remote (DAIKIN64)
//   Brand: Daikin,  Model: M Series A/C (DAIKIN)
//   Brand: Daikin,  Model: FTXM-M A/C (DAIKIN)
//   Brand: Daikin,  Model: ARC466A12 remote (DAIKIN)
//   Brand: Daikin,  Model: ARC466A33 remote (DAIKIN)
//   Brand: Daikin,  Model: FTWX35AXV1 A/C (DAIKIN64)
//   Brand: Daikin,  Model: ARC484A4 remote (DAIKIN216)
//   Brand: Daikin,  Model: FTQ60TV16U2 A/C (DAIKIN216)
//   Brand: Daikin,  Model: BRC4M150W16 remote (DAIKIN200)
//   Brand: Daikin,  Model: FTXM20R5V1B A/C (DAIKIN312)
//   Brand: Daikin,  Model: ARC466A67 remote (DAIKIN312)

#ifndef IR_DAIKIN_H_
#define IR_DAIKIN_H_

#include "stdbool.h"
#include "stdint.h"
#include "ir_Class.h"

typedef union {
  uint8_t raw[kDaikinStateLength];
  struct {

    uint64_t          :48;

    uint64_t          :4;
    uint64_t Comfort  :1;
    uint64_t          :3;

    uint64_t Sum1     :8;

    uint64_t              :40;

    uint64_t CurrentTime  :11;
    uint64_t CurrentDay   :3;
    uint64_t              :2;

    uint64_t Sum2         :8;

    uint64_t          :40;

    uint64_t Power    :1;
    uint64_t OnTimer  :1;
    uint64_t OffTimer :1;
    uint64_t          :1;
    uint64_t Mode     :3;
    uint64_t          :1;

    uint64_t          :1;
    uint64_t Temp     :7;

    uint64_t          :8;

    uint64_t SwingV   :4;
    uint64_t Fan      :4;

    uint64_t SwingH   :4;
    uint64_t          :4;

    uint64_t OnTime   :12;
    uint64_t OffTime  :12;

    uint64_t Powerful :1;
    uint64_t          :4;
    uint64_t Quiet    :1;
    uint64_t          :2;

    uint64_t          :0;

    uint8_t             :1;
    uint8_t Sensor      :1;
    uint8_t Econo       :1;
    uint8_t             :4;
    uint8_t WeeklyTimer :1;

    uint8_t       :1;
    uint8_t Mold  :1;
    uint8_t       :6;

    uint8_t Sum3  :8;
  };
}DaikinESPProtocol;

#define kDaikinAuto  0b000
#define kDaikinDry   0b010
#define kDaikinCool  0b011
#define kDaikinHeat  0b100
#define kDaikinFan   0b110
#define kDaikinMinTemp  10
#define kDaikinMaxTemp  32
#define kDaikinFanMin  1
#define kDaikinFanMed  3
#define kDaikinFanMax  5
#define kDaikinFanAuto  0b1010
#define kDaikinFanQuiet 0b1011
#define kDaikinSwingOn   0b1111
#define kDaikinSwingOff  0b0000
#define kDaikinHeaderLength  5
#define kDaikinSections  3
#define kDaikinSection1Length  8
#define kDaikinSection2Length  8
#define kDaikinSection3Length  (kDaikinStateLength - kDaikinSection1Length - kDaikinSection2Length)
#define kDaikinByteChecksum1  7
#define kDaikinByteChecksum2  15
#define kDaikinBitEye  0b10000000
#define kDaikinUnusedTime  0x600
#define kDaikinBeepQuiet  1
#define kDaikinBeepLoud  2
#define kDaikinBeepOff  3
#define kDaikinLightBright  1
#define kDaikinLightDim  2
#define kDaikinLightOff  3
#define kDaikinCurBit  kDaikinStateLength
#define kDaikinCurIndex  (kDaikinStateLength + 1)
#define kDaikinTolerance  35
#define kDaikinMarkExcess  kMarkExcess
#define kDaikinHdrMark  3650
#define kDaikinHdrSpace  1623
#define kDaikinBitMark  428
#define kDaikinZeroSpace  428
#define kDaikinOneSpace  1280
#define kDaikinGap  29000

#define kDaikinFirstHeader64  0b1101011100000000000000001100010100000000001001111101101000010001

typedef union {
  struct{
    uint8_t pad[3];
    uint8_t raw[kDaikin2StateLength];
  };
  struct {

    uint64_t :64;

    uint64_t CurrentTime  :12;
    uint64_t              :3;
    uint64_t Power2       :1;

    uint64_t              :4;
    uint64_t Light        :2;
    uint64_t Beep         :2;

    uint64_t FreshAir     :1;
    uint64_t              :2;
    uint64_t Mold         :1;
    uint64_t              :1;
    uint64_t Clean        :1;
    uint64_t              :1;
    uint64_t FreshAirHigh :1;

    uint64_t              :32;

    uint64_t          :7;
    uint64_t EyeAuto  :1;

    uint64_t          :24;

    uint64_t SwingH   :8;

    uint64_t SwingV   :4;
    uint64_t          :4;

    uint64_t Sum1     :8;

    uint64_t          :8;

    uint64_t          :32;

    uint64_t Power    :1;
    uint64_t OnTimer  :1;
    uint64_t OffTimer :1;
    uint64_t          :1;
    uint64_t Mode     :3;
    uint64_t          :1;

    uint64_t          :1;
    uint64_t Temp     :6;
    uint64_t HumidOn  :1;

    uint64_t Humidity :8;

    uint64_t          :4;
    uint64_t Fan      :4;

    uint64_t            :8;

    uint64_t OnTime     :12;
    uint64_t OffTime    :12;

    uint64_t Powerful   :1;
    uint64_t            :4;
    uint64_t Quiet      :1;
    uint64_t            :2;

    uint64_t            :16;

    uint64_t            :1;
    uint64_t Eye        :1;
    uint64_t Econo      :1;
    uint64_t            :1;
    uint64_t Purify     :1;
    uint64_t SleepTimer :1;
    uint64_t            :2;

    uint8_t       :8;

    uint8_t Sum2  :8;
  };
}Daikin2Protocol;

#define kDaikin2Freq  36700
#define kDaikin2LeaderMark  10024
#define kDaikin2LeaderSpace  25180
#define kDaikin2Gap  kDaikin2LeaderMark + kDaikin2LeaderSpace
#define kDaikin2HdrMark  3500
#define kDaikin2HdrSpace  1728
#define kDaikin2BitMark  460
#define kDaikin2OneSpace  1270
#define kDaikin2ZeroSpace  420
#define kDaikin2Sections  2
#define kDaikin2Section1Length  20
#define kDaikin2Section2Length  19
#define kDaikin2Tolerance  5
#define kDaikin2SwingVHighest      0x1
#define kDaikin2SwingVHigh         0x2
#define kDaikin2SwingVUpperMiddle  0x3
#define kDaikin2SwingVLowerMiddle  0x4
#define kDaikin2SwingVLow          0x5
#define kDaikin2SwingVLowest       0x6
#define kDaikin2SwingVBreeze       0xC
#define kDaikin2SwingVCirculate    0xD
#define kDaikin2SwingVOff         0xE
#define kDaikin2SwingVAuto         0xF
#define kDaikin2SwingVSwing   kDaikin2SwingVAuto

#define kDaikin2SwingHWide      0xA3
#define kDaikin2SwingHLeftMax   0xA8
#define kDaikin2SwingHLeft      0xA9
#define kDaikin2SwingHMiddle    0xAA
#define kDaikin2SwingHRight     0xAB
#define kDaikin2SwingHRightMax  0xAC
#define kDaikin2SwingHAuto      0xBE
#define kDaikin2SwingHOff       0xBF
#define kDaikin2SwingHSwing  kDaikin2SwingHAuto

#define kDaikin2HumidityOff         0x00
#define kDaikin2HumidityHeatLow     0x28
#define kDaikin2HumidityHeatMedium  0x2D
#define kDaikin2HumidityHeatHigh    0x32
#define kDaikin2HumidityDryLow      0x32
#define kDaikin2HumidityDryMedium   0x37
#define kDaikin2HumidityDryHigh     0x3C
#define kDaikin2HumidityAuto        0xFF

#define kDaikin2MinCoolTemp  18

typedef union {
  uint8_t raw[kDaikin216StateLength];
  struct {

    uint8_t pad0[7];

    uint8_t Sum1  :8;

    uint8_t pad1[5];

    uint8_t Power :1;
    uint8_t       :3;
    uint8_t Mode  :3;
    uint8_t       :1;

    uint8_t         :1;
    uint8_t Temp    :6;
    uint8_t         :1;

    uint8_t         :8;

    uint8_t SwingV  :4;
    uint8_t Fan     :4;

    uint8_t SwingH  :4;
    uint8_t         :4;

    uint8_t pad2[3];

    uint8_t Powerful  :1;
    uint8_t           :0;

    uint8_t pad3[4];

    uint8_t Sum2      :8;
  };
}Daikin216Protocol;

#define kDaikin216Freq  38000
#define kDaikin216HdrMark  3440
#define kDaikin216HdrSpace  1750
#define kDaikin216BitMark  420
#define kDaikin216OneSpace  1300
#define kDaikin216ZeroSpace  450
#define kDaikin216Gap  29650
#define kDaikin216Sections  2
#define kDaikin216Section1Length  8
#define kDaikin216Section2Length  kDaikin216StateLength -kDaikin216Section1Length

#define kDaikin216SwingOn  0b1111
#define kDaikin216SwingOff  0b0000

typedef union {
  uint8_t raw[kDaikin160StateLength];
  struct {

    uint8_t pad0[6];

    uint8_t Sum1 :8;

    uint8_t pad1[5];

    uint8_t Power   :1;
    uint8_t         :3;
    uint8_t Mode    :3;
    uint8_t         :1;

    uint8_t         :4;
    uint8_t SwingV  :4;

    uint8_t pad2[2];

    uint8_t       :1;
    uint8_t Temp  :6;
    uint8_t       :1;

    uint8_t Fan   :4;
    uint8_t       :4;

    uint8_t       :8;

    uint8_t Sum2  :8;
  };
}Daikin160Protocol;

#define kDaikin160Freq  38000
#define kDaikin160HdrMark  5000
#define kDaikin160HdrSpace  2145
#define kDaikin160BitMark  342
#define kDaikin160OneSpace  1786
#define kDaikin160ZeroSpace  700
#define kDaikin160Gap  29650
#define kDaikin160Sections  2
#define kDaikin160Section1Length  7
#define kDaikin160Section2Length  kDaikin160StateLength -kDaikin160Section1Length
#define kDaikin160SwingVLowest   0x1
#define kDaikin160SwingVLow      0x2
#define kDaikin160SwingVMiddle   0x3
#define kDaikin160SwingVHigh     0x4
#define kDaikin160SwingVHighest  0x5
#define kDaikin160SwingVAuto     0xF

typedef struct {
  union {
  uint8_t raw[kDaikin176StateLength];
  struct {

    uint8_t      :8;
    uint8_t      :8;
    uint8_t      :8;

    uint8_t Id1  :1;
    uint8_t      :7;

    uint8_t      :8;

    uint8_t      :8;

    uint8_t Sum1 :8;

    uint8_t      :8;
    uint8_t      :8;
    uint8_t      :8;

    uint8_t Id2  :1;
    uint8_t      :7;

    uint8_t      :8;

    uint8_t         :4;
    uint8_t AltMode :3;
    uint8_t         :1;

    uint8_t ModeButton  :8;

    uint8_t Power :1;
    uint8_t       :3;
    uint8_t Mode  :3;
    uint8_t       :1;

    uint8_t pad2[2];

    uint8_t       :1;
    uint8_t Temp  :6;
    uint8_t       :1;

    uint8_t SwingH  :4;
    uint8_t Fan     :4;

    uint8_t pad3[2];

    uint8_t Sum2  :8;
  };
  };
  uint8_t saved_temp;
}Daikin176Protocol;

#define kDaikin176Freq  38000
#define kDaikin176HdrMark  5070
#define kDaikin176HdrSpace  2140
#define kDaikin176BitMark  370
#define kDaikin176OneSpace  1780
#define kDaikin176ZeroSpace  710
#define kDaikin176Gap  29410
#define kDaikin176Sections  2
#define kDaikin176Section1Length  7
#define kDaikin176Section2Length  kDaikin176StateLength - kDaikin176Section1Length
#define kDaikin176Fan   0b000
#define kDaikin176Heat  0b001
#define kDaikin176Cool  0b010
#define kDaikin176Auto  0b011
#define kDaikin176Dry   0b111
#define kDaikin176ModeButton  0b00000100
#define kDaikin176DryFanTemp  17
#define kDaikin176FanMax  3
#define kDaikin176SwingHAuto   0x5
#define kDaikin176SwingHOff  0x6

typedef union {
  uint8_t raw[kDaikin128StateLength];
  struct {

    uint8_t       :8;

    uint8_t Mode  :4;
    uint8_t Fan   :4;

    uint8_t ClockMins   :8;

    uint8_t ClockHours  :8;

    uint8_t OnHours     :6;
    uint8_t OnHalfHour  :1;
    uint8_t OnTimer     :1;

    uint8_t OffHours    :6;
    uint8_t OffHalfHour :1;
    uint8_t OffTimer    :1;

    uint8_t Temp    :8;

    uint8_t SwingV  :1;
    uint8_t Sleep   :1;
    uint8_t         :1;
    uint8_t Power   :1;
    uint8_t Sum1    :4;

    uint8_t         :8;

    uint8_t Ceiling :1;
    uint8_t         :1;
    uint8_t Econo   :1;
    uint8_t Wall    :1;
    uint8_t         :4;

    uint8_t pad[5];

    uint8_t Sum2    :8;
  };
}Daikin128Protocol;

#define kDaikin128Freq  38000
#define kDaikin128LeaderMark  9800
#define kDaikin128LeaderSpace  9800
#define kDaikin128HdrMark  4600
#define kDaikin128HdrSpace  2500
#define kDaikin128BitMark  350
#define kDaikin128OneSpace  954
#define kDaikin128ZeroSpace  382
#define kDaikin128Gap  20300
#define kDaikin128FooterMark  kDaikin128HdrMark
#define kDaikin128Sections  2
#define kDaikin128SectionLength  8
#define kDaikin128Dry              0b00000001
#define kDaikin128Cool             0b00000010
#define kDaikin128Fan              0b00000100
#define kDaikin128Heat             0b00001000
#define kDaikin128Auto             0b00001010
#define kDaikin128FanAuto          0b0001
#define kDaikin128FanHigh          0b0010
#define kDaikin128FanMed           0b0100
#define kDaikin128FanLow           0b1000
#define kDaikin128FanPowerful      0b0011
#define kDaikin128FanQuiet         0b1001
#define kDaikin128MinTemp  16
#define kDaikin128MaxTemp  30
#define kDaikin128BitWall          0b00001000
#define kDaikin128BitCeiling       0b00000001

typedef union {
  uint8_t raw[kDaikin152StateLength];
  struct {

    uint8_t pad0[5];

    uint8_t Power :1;
    uint8_t       :3;
    uint8_t Mode  :3;
    uint8_t       :1;

    uint8_t       :1;
    uint8_t Temp  :7;

    uint8_t :8;

    uint8_t SwingV  :4;
    uint8_t Fan     :4;

    uint8_t pad1[4];

    uint8_t Powerful  :1;
    uint8_t           :4;
    uint8_t Quiet     :1;
    uint8_t           :2;

    uint8_t pad2[2];

    uint8_t         :1;
    uint8_t Comfort :1;
    uint8_t Econo   :1;
    uint8_t Sensor  :1;
    uint8_t         :4;

    uint8_t     :8;

    uint8_t Sum :8;
  };
}Daikin152Protocol;

#define kDaikin152Freq  38000
#define  kDaikin152LeaderBits  5
#define kDaikin152HdrMark  3492
#define kDaikin152HdrSpace  1718
#define kDaikin152BitMark  433
#define kDaikin152OneSpace  1529
#define kDaikin152ZeroSpace kDaikin152BitMark
#define kDaikin152Gap  25182

#define kDaikin152DryTemp  kDaikin2MinCoolTemp
#define kDaikin152FanTemp  0x60

typedef union {
  uint64_t raw;
  struct {
    uint8_t             :8;
    uint8_t Mode        :4;
    uint8_t Fan         :4;
    uint8_t ClockMins   :8;
    uint8_t ClockHours  :8;
    uint8_t OnHours     :6;
    uint8_t OnHalfHour  :1;
    uint8_t OnTimer     :1;
    uint8_t OffHours    :6;
    uint8_t OffHalfHour :1;
    uint8_t OffTimer    :1;
    uint8_t Temp        :8;
    uint8_t SwingV      :1;
    uint8_t Sleep       :1;
    uint8_t             :1;
    uint8_t Power       :1;
    uint8_t Sum         :4;
  };
}Daikin64Protocol;

#define kDaikin64HdrMark  kDaikin128HdrMark
#define kDaikin64BitMark  kDaikin128BitMark
#define kDaikin64HdrSpace  kDaikin128HdrSpace
#define kDaikin64OneSpace  kDaikin128OneSpace
#define kDaikin64ZeroSpace  kDaikin128ZeroSpace
#define kDaikin64LdrMark  kDaikin128LeaderMark
#define kDaikin64Gap  kDaikin128Gap
#define kDaikin64LdrSpace  kDaikin128LeaderSpace
#define kDaikin64Freq  kDaikin128Freq
#define kDaikin64Overhead  9
#define  kDaikin64ToleranceDelta  5

#define kDaikin64KnownGoodState  0x7C16161607204216
#define kDaikin64Dry   0b0001
#define kDaikin64Cool  0b0010
#define kDaikin64Fan   0b0100
#define kDaikin64Heat   0b1000
#define kDaikin64FanAuto   0b0001
#define kDaikin64FanLow    0b1000
#define kDaikin64FanMed    0b0100
#define kDaikin64FanHigh   0b0010
#define kDaikin64FanQuiet  0b1001
#define kDaikin64FanTurbo  0b0011
#define kDaikin64MinTemp  16
#define kDaikin64MaxTemp  30
#define kDaikin64ChecksumOffset  60
#define kDaikin64ChecksumSize  4

#define kDaikin200Freq  38000
#define kDaikin200HdrMark  4920
#define kDaikin200HdrSpace  2230
#define kDaikin200BitMark  290
#define kDaikin200OneSpace  1850
#define kDaikin200ZeroSpace  780
#define kDaikin200Gap  29400
#define kDaikin200Sections  2
#define kDaikin200Section1Length  7
#define kDaikin200Section2Length  kDaikin200StateLength -kDaikin200Section1Length

#define kDaikin312HdrMark  3518
#define kDaikin312HdrSpace  1688
#define kDaikin312BitMark  453
#define kDaikin312ZeroSpace  414
#define kDaikin312OneSpace  1275
#define kDaikin312HdrGap  25100
#define kDaikin312SectionGap  35512
#define kDaikin312Sections  2
#define kDaikin312Section1Length  20
#define kDaikin312Section2Length  kDaikin312StateLength - kDaikin312Section1Length

#define DAIKIN_COOL kDaikinCool
#define DAIKIN_HEAT kDaikinHeat
#define DAIKIN_FAN kDaikinFan
#define DAIKIN_AUTO kDaikinAuto
#define DAIKIN_DRY kDaikinDry
#define DAIKIN_MIN_TEMP kDaikinMinTemp
#define DAIKIN_MAX_TEMP kDaikinMaxTemp
#define DAIKIN_FAN_MIN kDaikinFanMin
#define DAIKIN_FAN_MAX kDaikinFanMax
#define DAIKIN_FAN_AUTO kDaikinFanAuto
#define DAIKIN_FAN_QUIET kDaikinFanQuiet

    void IRDaikinESP(ir_send_ctx_t *sctx, DaikinESPProtocol *DaikinESP_,
                     const uint16_t pin, const bool inverted ,
                       const bool use_modulation );

  void daikinESPsend(ir_send_ctx_t *sctx, DaikinESPProtocol *DaikinESP_, const uint16_t repeat);

  void daikinESPbegin(void);
  void daikinESPon(DaikinESPProtocol *DaikinESP_);
  void daikinESPoff(DaikinESPProtocol *DaikinESP_);
  void daikinESPsetPower(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetPower(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetTemp(DaikinESPProtocol *DaikinESP_, const uint8_t temp);
  uint8_t daikinESPgetTemp(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetFan(DaikinESPProtocol *DaikinESP_, const uint8_t fan);
  uint8_t daikinESPgetFan(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetMode(DaikinESPProtocol *DaikinESP_, const uint8_t mode);
  uint8_t daikinESPgetMode(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetSwingVertical(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetSwingVertical(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetSwingHorizontal(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetSwingHorizontal(DaikinESPProtocol *DaikinESP_) ;
  bool daikinESPgetQuiet(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetQuiet(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetPowerful(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetPowerful(DaikinESPProtocol *DaikinESP_, const bool on);
  void daikinESPsetSensor(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetSensor(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetEcono(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetEcono(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetMold(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetMold(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetComfort(DaikinESPProtocol *DaikinESP_, const bool on);
  bool daikinESPgetComfort(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPenableOnTimer(DaikinESPProtocol *DaikinESP_,
                              const uint16_t starttime);
  void daikinESPdisableOnTimer(DaikinESPProtocol *DaikinESP_);
  uint16_t daikinESPgetOnTime(DaikinESPProtocol *DaikinESP_) ;
  bool daikinESPgetOnTimerEnabled(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPenableOffTimer(DaikinESPProtocol *DaikinESP_,
                               const uint16_t endtime);
  void daikinESPdisableOffTimer(DaikinESPProtocol *DaikinESP_);
  uint16_t daikinESPgetOffTime(DaikinESPProtocol *DaikinESP_) ;
  bool daikinESPgetOffTimerEnabled(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetCurrentTime(DaikinESPProtocol *DaikinESP_,
                               const uint16_t mins_since_midnight);
  uint16_t daikinESPgetCurrentTime(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetCurrentDay(DaikinESPProtocol *DaikinESP_,
                              const uint8_t day_of_week);
  uint8_t daikinESPgetCurrentDay(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPsetWeeklyTimerEnable(DaikinESPProtocol *DaikinESP_,
                                     const bool on);
  bool daikinESPgetWeeklyTimerEnable(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPgetRaw(DaikinESPProtocol *DaikinESP_, uint8_t *output);
  void daikinESPsetRaw(DaikinESPProtocol *DaikinESP_,
              const uint8_t new_code[],
              const uint16_t length );
   bool daikinESPvalidChecksum(uint8_t state[],
                            const uint16_t length);
   uint8_t daikinESPconvertMode(const  opmode_t mode);
   uint8_t daikinESPconvertFan(const  fanspeed_t speed);
    opmode_t daikinESPtoCommonMode(const uint8_t mode);
    fanspeed_t daikinESPtoCommonFanSpeed(const uint8_t speed);
   state_t daikinESPtoCommon(DaikinESPProtocol *DaikinESP_) ;
  void daikinESPtoString(DaikinESPProtocol *DaikinESP_, char *buf, size_t cap) ;

  void daikinESPstateReset(DaikinESPProtocol *DaikinESP_);
  void daikinESPchecksum(DaikinESPProtocol *DaikinESP_);

  void IRDaikin2(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                     const bool use_modulation);

  void daikin2Send(ir_send_ctx_t *sctx, Daikin2Protocol *daikin2_, const uint16_t repeat);

  void daikin2Begin(void);
  void daikin2On(Daikin2Protocol *daikin2_);
  void daikin2Off(Daikin2Protocol *daikin2_);
  void daikin2SetPower(Daikin2Protocol *daikin2_, const bool state);
  bool daikin2GetPower(Daikin2Protocol *daikin2_) ;
  void daikin2SetTemp(Daikin2Protocol *daikin2_, const uint8_t temp);
  uint8_t daikin2GetTemp(Daikin2Protocol *daikin2_) ;
  void daikin2SetFan(Daikin2Protocol *daikin2_, const uint8_t fan);
  uint8_t daikin2GetFan(Daikin2Protocol *daikin2_) ;
  uint8_t daikin2GetMode(Daikin2Protocol *daikin2_) ;
  void daikin2SetMode(Daikin2Protocol *daikin2_, const uint8_t mode);
  void daikin2SetSwingVertical(Daikin2Protocol *daikin2_, const uint8_t position);
  uint8_t daikin2GetSwingVertical(Daikin2Protocol *daikin2_) ;
  void daikin2SetSwingHorizontal(Daikin2Protocol *daikin2_, const uint8_t position);
  uint8_t daikin2GetSwingHorizontal(Daikin2Protocol *daikin2_) ;
  bool daikin2GetQuiet(Daikin2Protocol *daikin2_) ;
  void daikin2SetQuiet(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetPowerful(Daikin2Protocol *daikin2_) ;
  void daikin2SetPowerful(Daikin2Protocol *daikin2_, const bool on);
  void daikin2SetEcono(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetEcono(Daikin2Protocol *daikin2_) ;
  void daikin2SetEye(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetEye(Daikin2Protocol *daikin2_) ;
  void daikin2SetEyeAuto(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetEyeAuto(Daikin2Protocol *daikin2_) ;
  void daikin2SetPurify(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetPurify(Daikin2Protocol *daikin2_) ;
  void daikin2SetMold(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetMold(Daikin2Protocol *daikin2_) ;
  void daikin2EnableOnTimer(Daikin2Protocol *daikin2_, const uint16_t starttime);
  void daikin2DisableOnTimer(Daikin2Protocol *daikin2_);
  uint16_t daikin2GetOnTime(Daikin2Protocol *daikin2_) ;
  bool daikin2GetOnTimerEnabled(Daikin2Protocol *daikin2_) ;
  void daikin2EnableSleepTimer(Daikin2Protocol *daikin2_, const uint16_t sleeptime);
  void daikin2DisableSleepTimer(Daikin2Protocol *daikin2_);
  uint16_t daikin2GetSleepTime(Daikin2Protocol *daikin2_) ;
  bool daikin2GetSleepTimerEnabled(Daikin2Protocol *daikin2_) ;
  void daikin2EnableOffTimer(Daikin2Protocol *daikin2_, const uint16_t endtime);
  void daikin2DisableOffTimer(Daikin2Protocol *daikin2_);
  uint16_t daikin2GetOffTime(Daikin2Protocol *daikin2_) ;
  bool daikin2GetOffTimerEnabled(Daikin2Protocol *daikin2_) ;
  void daikin2SetCurrentTime(Daikin2Protocol *daikin2_, const uint16_t time);
  uint16_t daikin2GetCurrentTime(Daikin2Protocol *daikin2_) ;
  void daikin2SetBeep(Daikin2Protocol *daikin2_, const uint8_t beep);
  uint8_t daikin2GetBeep(Daikin2Protocol *daikin2_) ;
  void daikin2SetLight(Daikin2Protocol *daikin2_, const uint8_t light);
  uint8_t daikin2GetLight(Daikin2Protocol *daikin2_) ;
  void daikin2SetClean(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetClean(Daikin2Protocol *daikin2_) ;
  void daikin2SetFreshAir(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetFreshAir(Daikin2Protocol *daikin2_) ;
  void daikin2SetFreshAirHigh(Daikin2Protocol *daikin2_, const bool on);
  bool daikin2GetFreshAirHigh(Daikin2Protocol *daikin2_) ;
  uint8_t daikin2GetHumidity(Daikin2Protocol *daikin2_) ;
  void daikin2SetHumidity(Daikin2Protocol *daikin2_, const uint8_t percent);
  void daikin2GetRaw(Daikin2Protocol *daikin2_, uint8_t *output);
  void daikin2SetRaw(Daikin2Protocol *daikin2_, const uint8_t new_code[]);
  bool daikin2ValidChecksum(uint8_t state[],const uint16_t length );
  uint8_t daikin2ConvertMode(const  opmode_t mode);
  uint8_t daikin2ConvertFan(const  fanspeed_t speed);
  uint8_t daikin2ConvertSwingV(const  swingv_t position);
  uint8_t daikin2ConvertSwingH(const  swingh_t position);
  swingv_t daikin2ToCommonSwingV(const uint8_t setting);
  swingh_t daikin2ToCommonSwingH(const uint8_t setting);
  state_t daikin2ToCommon(Daikin2Protocol *daikin2_) ;
  void daikin2ToString(Daikin2Protocol *daikin2_, char *buf, size_t cap) ;

  void daikin2StateReset(Daikin2Protocol *daikin2_);
  void daikin2Checksum(Daikin2Protocol *daikin2_);
  void daikin2ClearOnTimerFlag(Daikin2Protocol *daikin2_);
  void daikin2ClearSleepTimerFlag(Daikin2Protocol *daikin2_);

  void IRDaikin216(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted ,
                       const bool use_modulation );

  void daikin216Send(ir_send_ctx_t *sctx, Daikin216Protocol *Daikin216_, const uint16_t repeat);

  void daikin216Begin(void);
  void daikin216GetRaw(Daikin216Protocol *Daikin216_, uint8_t *output);
  void daikin216SetRaw(Daikin216Protocol *Daikin216_, const uint8_t new_code[]);
   bool daikin216ValidChecksum(uint8_t state[],
                            const uint16_t length );
  void daikin216On(Daikin216Protocol *Daikin216_);
  void daikin216Off(Daikin216Protocol *Daikin216_);
  void daikin216SetPower(Daikin216Protocol *Daikin216_, const bool on);
  bool daikin216GetPower(Daikin216Protocol *Daikin216_) ;
  void daikin216SetTemp(Daikin216Protocol *Daikin216_, const uint8_t temp);
  uint8_t daikin216GetTemp(Daikin216Protocol *Daikin216_) ;
  void daikin216SetMode(Daikin216Protocol *Daikin216_, const uint8_t mode);
  uint8_t daikin216GetMode(Daikin216Protocol *Daikin216_) ;
   uint8_t daikin216ConvertMode(const  opmode_t mode);
  void daikin216SetFan(Daikin216Protocol *Daikin216_, const uint8_t fan);
  uint8_t daikin216GetFan(Daikin216Protocol *Daikin216_) ;
   uint8_t daikin216ConvertFan(const  fanspeed_t speed);
  void daikin216SetSwingVertical(Daikin216Protocol *Daikin216_, const bool on);
  bool daikin216GetSwingVertical(Daikin216Protocol *Daikin216_) ;
  void daikin216SetSwingHorizontal(Daikin216Protocol *Daikin216_, const bool on);
  bool daikin216GetSwingHorizontal(Daikin216Protocol *Daikin216_) ;
  void daikin216SetQuiet(Daikin216Protocol *Daikin216_, const bool on);
  bool daikin216GetQuiet(Daikin216Protocol *Daikin216_) ;
  void daikin216SetPowerful(Daikin216Protocol *Daikin216_, const bool on);
  bool daikin216GetPowerful(Daikin216Protocol *Daikin216_) ;
   state_t daikin216ToCommon(Daikin216Protocol *Daikin216_) ;
  void daikin216ToString(Daikin216Protocol *Daikin216_, char *buf, size_t cap) ;

  void daikin216StateReset(Daikin216Protocol *Daikin216_);
  void daikin216Checksum(Daikin216Protocol *Daikin216_);

  void IRDaikin160(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted ,
                       const bool use_modulation );

  void daikin160Send(ir_send_ctx_t *sctx, Daikin160Protocol *Daikin160_, const uint16_t repeat);

  void daikin16Begin(void);
  void daikin160GetRaw(Daikin160Protocol *Daikin160_, uint8_t *output);
  void daikin160SetRaw(Daikin160Protocol *Daikin160_, const uint8_t new_code[]);
   bool daikin160ValidChecksum(uint8_t state[],
                            const uint16_t length );
  void daikin160On(Daikin160Protocol *Daikin160_);
  void daikin160Off(Daikin160Protocol *Daikin160_);
  void daikin160SetPower(Daikin160Protocol *Daikin160_, const bool on);
  bool daikin160GetPower(Daikin160Protocol *Daikin160_) ;
  void daikin160SetTemp(Daikin160Protocol *Daikin160_, const uint8_t temp);
  uint8_t daikin160GetTemp(Daikin160Protocol *Daikin160_) ;
  void daikin160SetMode(Daikin160Protocol *Daikin160_, const uint8_t mode);
  uint8_t daikin160GetMode(Daikin160Protocol *Daikin160_) ;
   uint8_t daikin160ConvertMode(const  opmode_t mode);
  void daikin160SetFan(Daikin160Protocol *Daikin160_, const uint8_t fan);
  uint8_t daikin160GetFan(Daikin160Protocol *Daikin160_) ;
   uint8_t daikin160ConvertFan(const  fanspeed_t speed);
  void daikin160SetSwingVertical(Daikin160Protocol *Daikin160_, const uint8_t position);
  uint8_t daikin160GetSwingVertical(Daikin160Protocol *Daikin160_) ;
   uint8_t daikin160ConvertSwingV(const  swingv_t position);
    swingv_t daikin160ToCommonSwingV(const uint8_t setting);
   state_t daikin160ToCommon(Daikin160Protocol *Daikin160_) ;
  void daikin160ToString(Daikin160Protocol *Daikin160_, char *buf, size_t cap) ;

  void daikin160StateReset(Daikin160Protocol *Daikin160_);
  void daikin160Checksum(Daikin160Protocol *Daikin160_);

  void IRDaikin176(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted ,
                       const bool use_modulation );

  void daikin176Send(ir_send_ctx_t *sctx, Daikin176Protocol *Daikin176_, const uint16_t repeat);

  void daikin176Begin(void);
  void daikin176GetRaw(Daikin176Protocol *Daikin176_, uint8_t *output);
  void daikin176SetRaw(Daikin176Protocol *Daikin176_, const uint8_t new_code[]);
   bool daikin176ValidChecksum(uint8_t state[],
                            const uint16_t length );
  void daikin176On(Daikin176Protocol *Daikin176_);
  void daikin176Off(Daikin176Protocol *Daikin176_);
  void daikin176SetPower(Daikin176Protocol *Daikin176_, const bool on);
  bool daikin176GetPower(Daikin176Protocol *Daikin176_) ;
  void daikin176SetTemp(Daikin176Protocol *Daikin176_, const uint8_t temp);
  uint8_t daikin176GetTemp(Daikin176Protocol *Daikin176_) ;
  void daikin176SetMode(Daikin176Protocol *Daikin176_, const uint8_t mode);
  uint8_t daikin176GetMode(Daikin176Protocol *Daikin176_) ;
   uint8_t daikin176ConvertMode(const  opmode_t mode);
  void daikin176SetFan(Daikin176Protocol *Daikin176_, const uint8_t fan);
  uint8_t daikin176GetFan(Daikin176Protocol *Daikin176_) ;
   uint8_t daikin176ConvertFan(const  fanspeed_t speed);
  void daikin176SetSwingHorizontal(Daikin176Protocol *Daikin176_, const uint8_t position);
  uint8_t daikin176GetSwingHorizontal(Daikin176Protocol *Daikin176_) ;
  uint8_t daikin176GetId(Daikin176Protocol *Daikin176_) ;
  void daikin176SetId(Daikin176Protocol *Daikin176_, const uint8_t num);
   uint8_t daikin176ConvertSwingH(const  swingh_t position);
    fanspeed_t daikin176ToCommonFanSpeed(const uint8_t speed);
    opmode_t daikin176ToCommonMode(const uint8_t mode);
    swingh_t daikin176ToCommonSwingH(const uint8_t setting);
   state_t daikin176ToCommon(Daikin176Protocol *Daikin176_) ;
  void daikin176ToString(Daikin176Protocol *Daikin176_, char *buf, size_t cap) ;

  void daikin176StateReset(Daikin176Protocol *Daikin176_);
  void daikin176Checksum(Daikin176Protocol *Daikin176_);

  void IRDaikin128(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted ,
                       const bool use_modulation );
  void daikin128Send(ir_send_ctx_t *sctx, Daikin128Protocol *Daikin128_, const uint16_t repeat);

  void daikin128Begin(void);
  void daikin128SetPowerToggle(Daikin128Protocol *Daikin128_, const bool toggle);
  bool daikin128GetPowerToggle(Daikin128Protocol *Daikin128_) ;
  void daikin128SetTemp(Daikin128Protocol *Daikin128_, const uint8_t temp);
  uint8_t daikin128GetTemp(Daikin128Protocol *Daikin128_) ;
  void daikin128SetFan(Daikin128Protocol *Daikin128_, const uint8_t fan);
  uint8_t daikin128GetFan(Daikin128Protocol *Daikin128_) ;
  uint8_t daikin128GetMode(Daikin128Protocol *Daikin128_) ;
  void daikin128SetMode(Daikin128Protocol *Daikin128_, const uint8_t mode);
  void daikin128SetSwingVertical(Daikin128Protocol *Daikin128_, const bool on);
  bool daikin128GetSwingVertical(Daikin128Protocol *Daikin128_) ;
  bool daikin128GetSleep(Daikin128Protocol *Daikin128_) ;
  void daikin128SetSleep(Daikin128Protocol *Daikin128_, const bool on);
  bool daikin128GetQuiet(Daikin128Protocol *Daikin128_) ;
  void daikin128SetQuiet(Daikin128Protocol *Daikin128_, const bool on);
  bool daikin128GetPowerful(Daikin128Protocol *Daikin128_) ;
  void daikin128SetPowerful(Daikin128Protocol *Daikin128_, const bool on);
  void daikin128SetEcono(Daikin128Protocol *Daikin128_, const bool on);
  bool daikin128GetEcono(Daikin128Protocol *Daikin128_) ;
  void daikin128SetOnTimer(Daikin128Protocol *Daikin128_, const uint16_t mins_since_midnight);
  uint16_t daikin128GetOnTimer(Daikin128Protocol *Daikin128_) ;
  bool daikin128GetOnTimerEnabled(Daikin128Protocol *Daikin128_) ;
  void daikin128SetOnTimerEnabled(Daikin128Protocol *Daikin128_, const bool on);
  void daikin128SetOffTimer(Daikin128Protocol *Daikin128_, const uint16_t mins_since_midnight);
  uint16_t daikin128GetOffTimer(Daikin128Protocol *Daikin128_) ;
  void daikin128SetOffTimerEnabled(Daikin128Protocol *Daikin128_, const bool on);
  bool daikin128GetOffTimerEnabled(Daikin128Protocol *Daikin128_) ;
  void daikin128SetClock(Daikin128Protocol *Daikin128_, const uint16_t mins_since_midnight);
  uint16_t daikin128GetClock(Daikin128Protocol *Daikin128_) ;
  void daikin128SetLightToggle(Daikin128Protocol *Daikin128_, const uint8_t unit_type);
  uint8_t daikin128GetLightToggle(Daikin128Protocol *Daikin128_) ;
  void daikin128GetRaw(Daikin128Protocol *Daikin128_, uint8_t *output);
  void daikin128SetRaw(Daikin128Protocol *Daikin128_, const uint8_t new_code[]);
   bool daikin128ValidChecksum(uint8_t state[]);
   uint8_t daikin128ConvertMode(const  opmode_t mode);
   uint8_t daikin128ConvertFan(const  fanspeed_t speed);
    opmode_t daikin128ToCommonMode(const uint8_t mode);
    fanspeed_t daikin128ToCommonFanSpeed(const uint8_t speed);
   state_t daikin128ToCommon(Daikin128Protocol *Daikin128_, const  state_t *prev ) ;
  void daikin128ToString(Daikin128Protocol *Daikin128_, char *buf, size_t cap) ;

  void daikin128StateReset(Daikin128Protocol *Daikin128_);
   uint8_t daikin128CalcFirstChecksum(const uint8_t state[]);
   uint8_t daikin128CalcSecondChecksum(const uint8_t state[]);
  void daikin128Checksum(Daikin128Protocol *Daikin128_);

  void IRDaikin152(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted ,
                       const bool use_modulation );

  void daikin152Send(ir_send_ctx_t *sctx, Daikin152Protocol *Daikin152_, const uint16_t repeat);

  void daikin152Begin(void);
  void daikin152GetRaw(Daikin152Protocol *Daikin152_, uint8_t *output);
  void daikin152SetRaw(Daikin152Protocol *Daikin152_, const uint8_t new_code[]);
   bool daikin152ValidChecksum(uint8_t state[],
                            const uint16_t length );
  void daikin152On(Daikin152Protocol *Daikin152_);
  void daikin152Off(Daikin152Protocol *Daikin152_);
  void daikin152SetPower(Daikin152Protocol *Daikin152_, const bool on);
  bool daikin152GetPower(Daikin152Protocol *Daikin152_) ;
  void daikin152SetTemp(Daikin152Protocol *Daikin152_, const uint8_t temp);
  uint8_t daikin152GetTemp(Daikin152Protocol *Daikin152_) ;
  void daikin152SetFan(Daikin152Protocol *Daikin152_, const uint8_t fan);
  uint8_t daikin152GetFan(Daikin152Protocol *Daikin152_) ;
  void daikin152SetMode(Daikin152Protocol *Daikin152_, const uint8_t mode);
  uint8_t daikin152GetMode(Daikin152Protocol *Daikin152_) ;
  void daikin152SetSwingV(Daikin152Protocol *Daikin152_, const bool on);
  bool daikin152GetSwingV(Daikin152Protocol *Daikin152_) ;
  bool daikin152GetQuiet(Daikin152Protocol *Daikin152_) ;
  void daikin152SetQuiet(Daikin152Protocol *Daikin152_, const bool on);
  bool daikin152GetPowerful(Daikin152Protocol *Daikin152_) ;
  void daikin152SetPowerful(Daikin152Protocol *Daikin152_, const bool on);
  void daikin152SetSensor(Daikin152Protocol *Daikin152_, const bool on);
  bool daikin152GetSensor(Daikin152Protocol *Daikin152_) ;
  void daikin152SetEcono(Daikin152Protocol *Daikin152_, const bool on);
  bool daikin152GetEcono(Daikin152Protocol *Daikin152_) ;
  void daikin152SetComfort(Daikin152Protocol *Daikin152_, const bool on);
  bool daikin152GetComfort(Daikin152Protocol *Daikin152_) ;
   uint8_t daikin152ConvertMode(const  opmode_t mode);
   uint8_t daikin152ConvertFan(const  fanspeed_t speed);
   state_t daikin152ToCommon(Daikin152Protocol *Daikin152_) ;
  void daikin152ToString(Daikin152Protocol *Daikin152_, char *buf, size_t cap) ;

  void daikin152StateReset(Daikin152Protocol *Daikin152_);
  void daikin152Checksum(Daikin152Protocol *Daikin152_);

  void IRDaikin64(ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted ,
                       const bool use_modulation );

  void daikin64Send(ir_send_ctx_t *sctx, Daikin64Protocol *Daikin64_, const uint16_t repeat);

  void daikin64Begin(void);
  uint64_t daikin64GetRaw(Daikin64Protocol *Daikin64_);
  void daikin64SetRaw(Daikin64Protocol *Daikin64_, const uint64_t new_state);
   uint8_t daikin64CalcChecksum(const uint64_t state);
   bool daikin64ValidChecksum(const uint64_t state);
  void daikin64SetPowerToggle(Daikin64Protocol *Daikin64_, const bool on);
  bool daikin64GetPowerToggle(Daikin64Protocol *Daikin64_) ;
  void daikin64SetTemp(Daikin64Protocol *Daikin64_, const uint8_t temp);
  uint8_t daikin64GetTemp(Daikin64Protocol *Daikin64_) ;
  void daikin64SetFan(Daikin64Protocol *Daikin64_, const uint8_t fan);
  uint8_t daikin64GetFan(Daikin64Protocol *Daikin64_) ;
  void daikin64SetMode(Daikin64Protocol *Daikin64_, const uint8_t mode);
  uint8_t daikin64GetMode(Daikin64Protocol *Daikin64_) ;
  void daikin64SetSwingVertical(Daikin64Protocol *Daikin64_, const bool on);
  bool daikin64GetSwingVertical(Daikin64Protocol *Daikin64_) ;
  void daikin64SetSleep(Daikin64Protocol *Daikin64_, const bool on);
  bool daikin64GetSleep(Daikin64Protocol *Daikin64_) ;
  bool daikin64GetQuiet(Daikin64Protocol *Daikin64_) ;
  void daikin64SetQuiet(Daikin64Protocol *Daikin64_, const bool on);
  bool daikin64GetTurbo(Daikin64Protocol *Daikin64_) ;
  void daikin64SetTurbo(Daikin64Protocol *Daikin64_, const bool on);
  void daikin64SetClock(Daikin64Protocol *Daikin64_, const uint16_t mins_since_midnight);
  uint16_t daikin64GetClock(Daikin64Protocol *Daikin64_) ;
  void daikin64SetOnTimeEnabled(Daikin64Protocol *Daikin64_, const bool on);
  bool daikin64GetOnTimeEnabled(Daikin64Protocol *Daikin64_) ;
  void daikin64SetOnTime(Daikin64Protocol *Daikin64_, const uint16_t mins_since_midnight);
  uint16_t daikin64GetOnTime(Daikin64Protocol *Daikin64_) ;
  void daikin64SetOffTimeEnabled(Daikin64Protocol *Daikin64_, const bool on);
  bool daikin64GetOffTimeEnabled(Daikin64Protocol *Daikin64_) ;
  void daikin64SetOffTime(Daikin64Protocol *Daikin64_, const uint16_t mins_since_midnight);
  uint16_t daikin64GetOffTime(Daikin64Protocol *Daikin64_) ;
   uint8_t daikin64ConvertMode(const  opmode_t mode);
   uint8_t daikin64ConvertFan(const  fanspeed_t speed);
    opmode_t daikin64ToCommonMode(const uint8_t mode);
    fanspeed_t daikin64ToCommonFanSpeed(const uint8_t speed);
   state_t daikin64ToCommon(Daikin64Protocol *Daikin64_, const  state_t *prev ) ;
  void daikin64ToString(Daikin64Protocol *Daikin64_, char *buf, size_t cap) ;

  void daikin64StateReset(Daikin64Protocol *Daikin64_);
  void daikin64Checksum(Daikin64Protocol *Daikin64_);
#endif
