// Copyright 2017-2021 David Conran

// Supports:
//   Brand: LG,  Model: 6711A20083V remote (LG - LG6711A20083V)
//   Brand: LG,  Model: TS-H122ERM1 remote (LG - LG6711A20083V)
//   Brand: LG,  Model: AKB74395308 remote (LG2)
//   Brand: LG,  Model: S4-W12JA3AA A/C (LG2)
//   Brand: LG,  Model: AKB75215403 remote (LG2)
//   Brand: LG,  Model: AKB74955603 remote (LG2 - AKB74955603)
//   Brand: LG,  Model: A4UW30GFA2 A/C (LG2 - AKB74955603 & AKB73757604)
//   Brand: LG,  Model: AMNW09GSJA0 A/C (LG2 - AKB74955603)
//   Brand: LG,  Model: AMNW24GTPA1 A/C (LG2 - AKB73757604)
//   Brand: LG,  Model: AKB73757604 remote (LG2 - AKB73757604)
//   Brand: LG,  Model: AKB73315611 remote (LG2 - AKB74955603)
//   Brand: LG,  Model: MS05SQ NW0 A/C (LG2 - AKB74955603)
//   Brand: General Electric,  Model: AG1BH09AW101 A/C (LG - GE6711AR2853M)
//   Brand: General Electric,  Model: 6711AR2853M Remote (LG - GE6711AR2853M)

#ifndef IR_LG_H_
#define IR_LG_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

 #define  kLgAcSwingVMaxVanes  4

typedef struct {
  union {
    uint32_t raw;
    struct {
      uint32_t Sum  :4;
      uint32_t Fan  :4;
      uint32_t Temp :4;
      uint32_t Mode :3;
      uint32_t      :3;
      uint32_t Power:2;
      uint32_t Sign :8;
    };
  };

  uint8_t _temp;
  bool _light;
  uint32_t _swingv;
  uint32_t _swingv_prev;
  uint8_t _vaneswingv[kLgAcSwingVMaxVanes];
  uint8_t _vaneswingv_prev[kLgAcSwingVMaxVanes];
  bool _swingh;
  bool _swingh_prev;
  decode_type_t _protocol;
  lg_ac_remote_model_t _model;
}LGProtocol;

 #define kLgAcFanLowest  0
 #define kLgAcFanLow  1
 #define kLgAcFanMedium  2
 #define kLgAcFanMax  4
 #define kLgAcFanAuto  5
 #define kLgAcFanLowAlt  9
 #define kLgAcFanHigh 10

 #define kLgAcFanEntries  kLgAcFanHigh + 1
 #define kLgAcTempAdjust  15
 #define kLgAcMinTemp  16
 #define kLgAcMaxTemp  30
 #define kLgAcCool  0
 #define kLgAcDry  1
 #define kLgAcFan  2
 #define kLgAcAuto  3
 #define kLgAcHeat  4
 #define kLgAcPowerOff  3
 #define kLgAcPowerOn  0
 #define kLgAcSignature  0x88

 #define kLgAcOffCommand           0x88C0051
 #define kLgAcLightToggle          0x88C00A6

 #define kLgAcSwingVToggle         0x8810001
 #define kLgAcSwingSignature       0x8813
 #define kLgAcSwingVLowest        0x8813048
 #define kLgAcSwingVLow           0x8813059
 #define kLgAcSwingVMiddle         0x881306A
 #define kLgAcSwingVUpperMiddle    0x881307B
 #define kLgAcSwingVHigh           0x881308C
 #define kLgAcSwingVHighest        0x881309D
 #define kLgAcSwingVSwing          0x8813149
 #define kLgAcSwingVAuto           kLgAcSwingVSwing
 #define kLgAcSwingVOff            0x881315A
 #define  kLgAcSwingVLowest_Short       0x04
 #define  kLgAcSwingVLow_Short          0x05
 #define  kLgAcSwingVMiddle_Short       0x06
 #define  kLgAcSwingVUpperMiddle_Short  0x07
 #define  kLgAcSwingVHigh_Short         0x08
 #define  kLgAcSwingVHighest_Short      0x09
 #define  kLgAcSwingVSwing_Short        0x14
 #define  kLgAcSwingVAuto_Short         kLgAcSwingVSwing_Short
 #define  kLgAcSwingVOff_Short          0x15

 #define kLgAcSwingHAuto             0x881316B
 #define kLgAcSwingHOff              0x881317C

 #define  kLgAcVaneSwingVHighest      1
 #define  kLgAcVaneSwingVHigh        2
 #define  kLgAcVaneSwingVUpperMiddle  3
 #define  kLgAcVaneSwingVMiddle       4
 #define  kLgAcVaneSwingVLow          5
 #define  kLgAcVaneSwingVLowest       6
 #define  kLgAcVaneSwingVSize         8

  void IRLgAc(ir_send_ctx_t *sctx, LGProtocol *LG_, const uint16_t pin, const bool inverted ,
                  const bool use_modulation );
  void lgStateReset(LGProtocol *LG_);
   uint8_t lgCalcChecksum(const uint32_t state);
   bool lgValidChecksum(const uint32_t state);
  bool lgIsValidLgAc(LGProtocol *LG_) ;
  void lgSend(ir_send_ctx_t *sctx, LGProtocol *LG_, const uint16_t repeat);
  void lgBegin(void);
  void lgOn(LGProtocol *LG_);
  void lgOff(LGProtocol *LG_);
  void lgSetPower(LGProtocol *LG_, const bool on);
  bool lgGetPower(LGProtocol *LG_) ;
  bool lgIsOffCommand(LGProtocol *LG_) ;
  void lgSetTemp(LGProtocol *LG_, const uint8_t degrees);
  uint8_t lgGetTemp(LGProtocol *LG_);
  void lgSetFan(LGProtocol *LG_, const uint8_t speed);
  uint8_t lgGetFan(LGProtocol *LG_) ;
  void lgSetMode(LGProtocol *LG_, const uint8_t mode);
  uint8_t lgGetMode(LGProtocol *LG_) ;
  void lgSetLight(LGProtocol *LG_, const bool on);
  bool lgGetLight(LGProtocol *LG_) ;
  bool lgIsLightToggle(LGProtocol *LG_) ;
  bool lgIsSwing(LGProtocol *LG_) ;
  void lgSetSwingH(LGProtocol *LG_, const bool on);
  bool lgGetSwingH(LGProtocol *LG_) ;
  bool lgIsSwingV(LGProtocol *LG_) ;
  bool lgIsSwingVToggle(LGProtocol *LG_) ;
  bool lgIsVaneSwingV(LGProtocol *LG_) ;
  void lgSetSwingV(LGProtocol *LG_, const uint32_t position);
  uint32_t lgGetSwingV(LGProtocol *LG_) ;
  void lgSetVaneSwingV(LGProtocol *LG_, const uint8_t vane, const uint8_t position);
  uint8_t lgGetVaneSwingV(LGProtocol *LG_, const uint8_t vane) ;
   uint32_t lgCalcVaneSwingV(const uint8_t vane, const uint8_t position);
   uint8_t lgGetVaneCode(const uint32_t raw);
  bool lgIsSwingH(LGProtocol *LG_) ;
  void lgUpdateSwingPrev(LGProtocol *LG_);
  uint32_t lgGetRaw(LGProtocol *LG_);
  void lgSetRaw(LGProtocol *LG_, const uint32_t new_code,
              const decode_type_t protocol);
   uint8_t lgConvertMode(const opmode_t mode);
   opmode_t lgToCommonMode(const uint8_t mode);
   fanspeed_t lgToCommonFanSpeed(const uint8_t speed);
   swingv_t lgToCommonSwingV(const uint32_t code);
   swingv_t lgToCommonVaneSwingV(const uint8_t pos);
   uint8_t lgConvertFan(const fanspeed_t speed);
   uint32_t lgConvertSwingV(const swingv_t swingv);
   uint8_t lgConvertVaneSwingV(const swingv_t swingv);
  state_t lgToCommon(LGProtocol *LG_, const state_t *prev) ;
  void  lgToString(LGProtocol *LG_, char *buf, size_t cap);
  void lgSetModel(LGProtocol *LG_, const lg_ac_remote_model_t model);
  lg_ac_remote_model_t lgGetModel(LGProtocol *LG_);

  void lgChecksum(LGProtocol *LG_);
  void _lgSetTemp(LGProtocol *LG_, const uint8_t value);
  bool _lgIsAKB74955603(LGProtocol *LG_) ;
  bool _lgIsAKB73757604(LGProtocol *LG_) ;
  bool _lgIsLG6711A20083V(LGProtocol *LG_) ;
  bool _lgIsNormal(LGProtocol *LG_) ;

#endif
