#ifndef IRCLASS_H_
#define IRCLASS_H_

typedef struct decode_results decode_results;

#ifndef _IR_ENABLE_DEFAULT_
#define _IR_ENABLE_DEFAULT_ false
#endif

#ifndef DECODE_HASH
#define DECODE_HASH            _IR_ENABLE_DEFAULT_
#endif

#ifndef SEND_RAW
#define SEND_RAW               _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_NEC
#define DECODE_NEC             _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_NEC
#define SEND_NEC               _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SHERWOOD
#define DECODE_SHERWOOD        false
#endif
#ifndef SEND_SHERWOOD
#define SEND_SHERWOOD          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_RC5
#define DECODE_RC5             _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_RC5
#define SEND_RC5               _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_RC6
#define DECODE_RC6             _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_RC6
#define SEND_RC6               _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_RCMM
#define DECODE_RCMM            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_RCMM
#define SEND_RCMM              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SONY
#define DECODE_SONY            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SONY
#define SEND_SONY              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_PANASONIC
#define DECODE_PANASONIC       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_PANASONIC
#define SEND_PANASONIC         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_JVC
#define DECODE_JVC             _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_JVC
#define SEND_JVC               _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SAMSUNG
#define DECODE_SAMSUNG         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SAMSUNG
#define SEND_SAMSUNG           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SAMSUNG36
#define DECODE_SAMSUNG36       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SAMSUNG36
#define SEND_SAMSUNG36         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SAMSUNG_AC
#define DECODE_SAMSUNG_AC      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SAMSUNG_AC
#define SEND_SAMSUNG_AC        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_WHYNTER
#define DECODE_WHYNTER         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_WHYNTER
#define SEND_WHYNTER           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_AIWA_RC_T501
#define DECODE_AIWA_RC_T501    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_AIWA_RC_T501
#define SEND_AIWA_RC_T501      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_LG
#define DECODE_LG              _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_LG
#define SEND_LG                _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SANYO
#define DECODE_SANYO           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SANYO
#define SEND_SANYO             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SANYO_AC
#define DECODE_SANYO_AC        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SANYO_AC
#define SEND_SANYO_AC          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SANYO_AC88
#define DECODE_SANYO_AC88      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SANYO_AC88
#define SEND_SANYO_AC88        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SANYO_AC152
#define DECODE_SANYO_AC152     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SANYO_AC152
#define SEND_SANYO_AC152       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MITSUBISHI
#define DECODE_MITSUBISHI      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MITSUBISHI
#define SEND_MITSUBISHI        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MITSUBISHI2
#define DECODE_MITSUBISHI2     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MITSUBISHI2
#define SEND_MITSUBISHI2       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DISH
#define DECODE_DISH            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DISH
#define SEND_DISH              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SHARP
#define DECODE_SHARP           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SHARP
#define SEND_SHARP             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SHARP_AC
#define DECODE_SHARP_AC        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SHARP_AC
#define SEND_SHARP_AC          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DENON
#define DECODE_DENON           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DENON
#define SEND_DENON             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_KELVINATOR
#define DECODE_KELVINATOR      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_KELVINATOR
#define SEND_KELVINATOR        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MITSUBISHI_AC
#define DECODE_MITSUBISHI_AC   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MITSUBISHI_AC
#define SEND_MITSUBISHI_AC     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MITSUBISHI136
#define DECODE_MITSUBISHI136   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MITSUBISHI136
#define SEND_MITSUBISHI136     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MITSUBISHI112
#define DECODE_MITSUBISHI112   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MITSUBISHI112
#define SEND_MITSUBISHI112     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_FUJITSU_AC
#define DECODE_FUJITSU_AC      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_FUJITSU_AC
#define SEND_FUJITSU_AC        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_INAX
#define DECODE_INAX            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_INAX
#define SEND_INAX              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN
#define DECODE_DAIKIN          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN
#define SEND_DAIKIN            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_COOLIX
#define DECODE_COOLIX          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_COOLIX
#define SEND_COOLIX            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_COOLIX48
#define DECODE_COOLIX48        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_COOLIX48
#define SEND_COOLIX48          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_GLOBALCACHE
#define DECODE_GLOBALCACHE     false
#endif
#ifndef SEND_GLOBALCACHE
#define SEND_GLOBALCACHE       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_GOODWEATHER
#define DECODE_GOODWEATHER     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_GOODWEATHER
#define SEND_GOODWEATHER       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_GREE
#define DECODE_GREE            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_GREE
#define SEND_GREE              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_PRONTO
#define DECODE_PRONTO          false
#endif
#ifndef SEND_PRONTO
#define SEND_PRONTO            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_ARGO
#define DECODE_ARGO            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_ARGO
#define SEND_ARGO              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TROTEC
#define DECODE_TROTEC          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TROTEC
#define SEND_TROTEC            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TROTEC_3550
#define DECODE_TROTEC_3550     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TROTEC_3550
#define SEND_TROTEC_3550       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_NIKAI
#define DECODE_NIKAI           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_NIKAI
#define SEND_NIKAI             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TOSHIBA_AC
#define DECODE_TOSHIBA_AC      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TOSHIBA_AC
#define SEND_TOSHIBA_AC        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MAGIQUEST
#define DECODE_MAGIQUEST       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MAGIQUEST
#define SEND_MAGIQUEST         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MIDEA
#define DECODE_MIDEA           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MIDEA
#define SEND_MIDEA             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MIDEA24
#define DECODE_MIDEA24         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MIDEA24
#define SEND_MIDEA24           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_LASERTAG
#define DECODE_LASERTAG        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_LASERTAG
#define SEND_LASERTAG          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_CARRIER_AC
#define DECODE_CARRIER_AC      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_CARRIER_AC
#define SEND_CARRIER_AC        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_CARRIER_AC40
#define DECODE_CARRIER_AC40    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_CARRIER_AC40
#define SEND_CARRIER_AC40      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_CARRIER_AC64
#define DECODE_CARRIER_AC64    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_CARRIER_AC64
#define SEND_CARRIER_AC64      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_CARRIER_AC128
#define DECODE_CARRIER_AC128   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_CARRIER_AC128
#define SEND_CARRIER_AC128     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HAIER_AC
#define DECODE_HAIER_AC        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HAIER_AC
#define SEND_HAIER_AC          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC
#define DECODE_HITACHI_AC      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC
#define SEND_HITACHI_AC        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC1
#define DECODE_HITACHI_AC1     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC1
#define SEND_HITACHI_AC1       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC2
#define DECODE_HITACHI_AC2     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC2
#define SEND_HITACHI_AC2       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC3
#define DECODE_HITACHI_AC3     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC3
#define SEND_HITACHI_AC3       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC264
#define DECODE_HITACHI_AC264   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC264
#define SEND_HITACHI_AC264     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC296
#define DECODE_HITACHI_AC296   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC296
#define SEND_HITACHI_AC296     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC344
#define DECODE_HITACHI_AC344   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC344
#define SEND_HITACHI_AC344     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HITACHI_AC424
#define DECODE_HITACHI_AC424   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HITACHI_AC424
#define SEND_HITACHI_AC424     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_GICABLE
#define DECODE_GICABLE         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_GICABLE
#define SEND_GICABLE           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HAIER_AC_YRW02
#define DECODE_HAIER_AC_YRW02  _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HAIER_AC_YRW02
#define SEND_HAIER_AC_YRW02    _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_WHIRLPOOL_AC
#define DECODE_WHIRLPOOL_AC    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_WHIRLPOOL_AC
#define SEND_WHIRLPOOL_AC      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_LUTRON
#define DECODE_LUTRON          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_LUTRON
#define SEND_LUTRON            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_ELECTRA_AC
#define DECODE_ELECTRA_AC      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_ELECTRA_AC
#define SEND_ELECTRA_AC        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_PANASONIC_AC
#define DECODE_PANASONIC_AC    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_PANASONIC_AC
#define SEND_PANASONIC_AC      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_PANASONIC_AC32
#define DECODE_PANASONIC_AC32  _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_PANASONIC_AC32
#define SEND_PANASONIC_AC32    _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MWM
#define DECODE_MWM             _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MWM
#define SEND_MWM               _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_PIONEER
#define DECODE_PIONEER         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_PIONEER
#define SEND_PIONEER           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN2
#define DECODE_DAIKIN2         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN2
#define SEND_DAIKIN2           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_VESTEL_AC
#define DECODE_VESTEL_AC       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_VESTEL_AC
#define SEND_VESTEL_AC         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TECO
#define DECODE_TECO            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TECO
#define SEND_TECO              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TCL96AC
#define DECODE_TCL96AC        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TCL96AC
#define SEND_TCL96AC          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TCL112AC
#define DECODE_TCL112AC        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TCL112AC
#define SEND_TCL112AC          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_LEGOPF
#define DECODE_LEGOPF          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_LEGOPF
#define SEND_LEGOPF            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MITSUBISHIHEAVY
#define DECODE_MITSUBISHIHEAVY _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MITSUBISHIHEAVY
#define SEND_MITSUBISHIHEAVY   _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN216
#define DECODE_DAIKIN216       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN216
#define SEND_DAIKIN216         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN160
#define DECODE_DAIKIN160       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN160
#define SEND_DAIKIN160         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_NEOCLIMA
#define DECODE_NEOCLIMA        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_NEOCLIMA
#define SEND_NEOCLIMA          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN176
#define DECODE_DAIKIN176       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN176
#define SEND_DAIKIN176         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN128
#define DECODE_DAIKIN128       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN128
#define SEND_DAIKIN128         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_AMCOR
#define DECODE_AMCOR           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_AMCOR
#define SEND_AMCOR             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN152
#define DECODE_DAIKIN152       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN152
#define SEND_DAIKIN152         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_EPSON
#define DECODE_EPSON           _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_EPSON
#define SEND_EPSON             _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_SYMPHONY
#define DECODE_SYMPHONY        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_SYMPHONY
#define SEND_SYMPHONY          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN64
#define DECODE_DAIKIN64        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN64
#define SEND_DAIKIN64          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_AIRWELL
#define DECODE_AIRWELL         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_AIRWELL
#define SEND_AIRWELL           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DELONGHI_AC
#define DECODE_DELONGHI_AC     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DELONGHI_AC
#define SEND_DELONGHI_AC       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DOSHISHA
#define DECODE_DOSHISHA        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DOSHISHA
#define SEND_DOSHISHA          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MULTIBRACKETS
#define DECODE_MULTIBRACKETS   _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MULTIBRACKETS
#define SEND_MULTIBRACKETS     _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TECHNIBEL_AC
#define DECODE_TECHNIBEL_AC     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TECHNIBEL_AC
#define SEND_TECHNIBEL_AC       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_CORONA_AC
#define DECODE_CORONA_AC       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_CORONA_AC
#define SEND_CORONA_AC         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_ZEPEAL
#define DECODE_ZEPEAL          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_ZEPEAL
#define SEND_ZEPEAL            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_VOLTAS
#define DECODE_VOLTAS          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_VOLTAS
#define SEND_VOLTAS            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_METZ
#define DECODE_METZ            _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_METZ
#define SEND_METZ              _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TRANSCOLD
#define DECODE_TRANSCOLD       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TRANSCOLD
#define SEND_TRANSCOLD         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MIRAGE
#define DECODE_MIRAGE          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MIRAGE
#define SEND_MIRAGE            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_ELITESCREENS
#define DECODE_ELITESCREENS    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_ELITESCREENS
#define SEND_ELITESCREENS      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_MILESTAG2
#define DECODE_MILESTAG2    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_MILESTAG2
#define SEND_MILESTAG2      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_ECOCLIM
#define DECODE_ECOCLIM      _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_ECOCLIM
#define SEND_ECOCLIM        _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_XMP
#define DECODE_XMP          _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_XMP
#define SEND_XMP            _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TRUMA
#define DECODE_TRUMA        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TRUMA
#define SEND_TRUMA          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HAIER_AC176
#define DECODE_HAIER_AC176  _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HAIER_AC176
#define SEND_HAIER_AC176    _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TEKNOPOINT
#define DECODE_TEKNOPOINT  _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TEKNOPOINT
#define SEND_TEKNOPOINT    _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_KELON
#define DECODE_KELON        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_KELON
#define SEND_KELON          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_BOSE
#define DECODE_BOSE         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_BOSE
#define SEND_BOSE           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_ARRIS
#define DECODE_ARRIS        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_ARRIS
#define SEND_ARRIS          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_RHOSS
#define DECODE_RHOSS        _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_RHOSS
#define SEND_RHOSS          _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_AIRTON
#define DECODE_AIRTON       _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_AIRTON
#define SEND_AIRTON         _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_KELON168
#define DECODE_KELON168     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_KELON168
#define SEND_KELON168       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN200
#define DECODE_DAIKIN200    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN200
#define SEND_DAIKIN200      _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_HAIER_AC160
#define DECODE_HAIER_AC160  _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_HAIER_AC160
#define SEND_HAIER_AC160    _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_TOTO
#define DECODE_TOTO         _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_TOTO
#define SEND_TOTO           _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_CLIMABUTLER
#define DECODE_CLIMABUTLER  _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_CLIMABUTLER
#define SEND_CLIMABUTLER    _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_BOSCH144
#define DECODE_BOSCH144     _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_BOSCH144
#define SEND_BOSCH144       _IR_ENABLE_DEFAULT_
#endif

#ifndef DECODE_DAIKIN312
#define DECODE_DAIKIN312    _IR_ENABLE_DEFAULT_
#endif
#ifndef SEND_DAIKIN312
#define SEND_DAIKIN312      _IR_ENABLE_DEFAULT_
#endif

#ifdef SEND_AC_ALL
#undef SEND_AIRTON
#define SEND_AIRTON          SEND_AC_ALL
#undef SEND_AIRWELL
#define SEND_AIRWELL         SEND_AC_ALL
#undef SEND_AMCOR
#define SEND_AMCOR           SEND_AC_ALL
#undef SEND_ARGO
#define SEND_ARGO            SEND_AC_ALL
#undef SEND_BOSCH144
#define SEND_BOSCH144        SEND_AC_ALL
#undef SEND_CARRIER_AC64
#define SEND_CARRIER_AC64    SEND_AC_ALL
#undef SEND_COOLIX
#define SEND_COOLIX          SEND_AC_ALL
#undef SEND_CORONA_AC
#define SEND_CORONA_AC       SEND_AC_ALL
#undef SEND_DAIKIN
#define SEND_DAIKIN          SEND_AC_ALL
#undef SEND_DAIKIN2
#define SEND_DAIKIN2         SEND_AC_ALL
#undef SEND_DAIKIN64
#define SEND_DAIKIN64        SEND_AC_ALL
#undef SEND_DAIKIN128
#define SEND_DAIKIN128       SEND_AC_ALL
#undef SEND_DAIKIN152
#define SEND_DAIKIN152       SEND_AC_ALL
#undef SEND_DAIKIN160
#define SEND_DAIKIN160       SEND_AC_ALL
#undef SEND_DAIKIN176
#define SEND_DAIKIN176       SEND_AC_ALL
#undef SEND_DAIKIN216
#define SEND_DAIKIN216       SEND_AC_ALL
#undef SEND_DELONGHI_AC
#define SEND_DELONGHI_AC     SEND_AC_ALL
#undef SEND_ECOCLIM
#define SEND_ECOCLIM         SEND_AC_ALL
#undef SEND_ELECTRA_AC
#define SEND_ELECTRA_AC      SEND_AC_ALL
#undef SEND_FUJITSU_AC
#define SEND_FUJITSU_AC      SEND_AC_ALL
#undef SEND_GOODWEATHER
#define SEND_GOODWEATHER     SEND_AC_ALL
#undef SEND_GREE
#define SEND_GREE            SEND_AC_ALL
#undef SEND_HAIER_AC
#define SEND_HAIER_AC        SEND_AC_ALL
#undef SEND_HAIER_AC160
#define SEND_HAIER_AC160     SEND_AC_ALL
#undef SEND_HAIER_AC176
#define SEND_HAIER_AC176     SEND_AC_ALL
#undef SEND_HAIER_AC_YRW02
#define SEND_HAIER_AC_YRW02  SEND_AC_ALL
#undef SEND_HITACHI_AC
#define SEND_HITACHI_AC      SEND_AC_ALL
#undef SEND_HITACHI_AC1
#define SEND_HITACHI_AC1     SEND_AC_ALL
#undef SEND_HITACHI_AC264
#define SEND_HITACHI_AC264   SEND_AC_ALL
#undef SEND_HITACHI_AC296
#define SEND_HITACHI_AC296   SEND_AC_ALL
#undef SEND_HITACHI_AC344
#define SEND_HITACHI_AC344   SEND_AC_ALL
#undef SEND_HITACHI_AC424
#define SEND_HITACHI_AC424   SEND_AC_ALL
#undef SEND_KELON
#define SEND_KELON           SEND_AC_ALL
#undef SEND_KELVINATOR
#define SEND_KELVINATOR      SEND_AC_ALL
#undef SEND_LG
#define SEND_LG              SEND_AC_ALL
#undef SEND_MIDEA
#define SEND_MIDEA           SEND_AC_ALL
#undef SEND_MIRAGE
#define SEND_MIRAGE          SEND_AC_ALL
#undef SEND_MITSUBISHI_AC
#define SEND_MITSUBISHI_AC   SEND_AC_ALL
#undef SEND_MITSUBISHI112
#define SEND_MITSUBISHI112   SEND_AC_ALL
#undef SEND_MITSUBISHI136
#define SEND_MITSUBISHI136   SEND_AC_ALL
#undef SEND_MITSUBISHIHEAVY
#define SEND_MITSUBISHIHEAVY SEND_AC_ALL
#undef SEND_NEOCLIMA
#define SEND_NEOCLIMA        SEND_AC_ALL
#undef SEND_PANASONIC_AC
#define SEND_PANASONIC_AC    SEND_AC_ALL
#undef SEND_PANASONIC_AC32
#define SEND_PANASONIC_AC32  SEND_AC_ALL
#undef SEND_RHOSS
#define SEND_RHOSS           SEND_AC_ALL
#undef SEND_SAMSUNG_AC
#define SEND_SAMSUNG_AC      SEND_AC_ALL
#undef SEND_SAMSUNG
#define SEND_SAMSUNG         SEND_AC_ALL
#undef SEND_SANYO_AC
#define SEND_SANYO_AC        SEND_AC_ALL
#undef SEND_SANYO_AC88
#define SEND_SANYO_AC88      SEND_AC_ALL
#undef SEND_SHARP_AC
#define SEND_SHARP_AC        SEND_AC_ALL
#undef SEND_TCL112AC
#define SEND_TCL112AC        SEND_AC_ALL
#undef SEND_TECHNIBEL_AC
#define SEND_TECHNIBEL_AC    SEND_AC_ALL
#undef SEND_TECO
#define SEND_TECO            SEND_AC_ALL
#undef SEND_TEKNOPOINT
#define SEND_TEKNOPOINT      SEND_AC_ALL
#undef SEND_TOSHIBA_AC
#define SEND_TOSHIBA_AC      SEND_AC_ALL
#undef SEND_TRANSCOLD
#define SEND_TRANSCOLD       SEND_AC_ALL
#undef SEND_TROTEC
#define SEND_TROTEC          SEND_AC_ALL
#undef SEND_TROTEC_3550
#define SEND_TROTEC_3550     SEND_AC_ALL
#undef SEND_TRUMA
#define SEND_TRUMA           SEND_AC_ALL
#undef SEND_VESTEL_AC
#define SEND_VESTEL_AC       SEND_AC_ALL
#undef SEND_VOLTAS
#define SEND_VOLTAS          SEND_AC_ALL
#undef SEND_WHIRLPOOL_AC
#define SEND_WHIRLPOOL_AC    SEND_AC_ALL
#endif

#ifdef DECODE_AC_ALL
#undef DECODE_AIRTON
#define DECODE_AIRTON          DECODE_AC_ALL
#undef DECODE_AIRWELL
#define DECODE_AIRWELL         DECODE_AC_ALL
#undef DECODE_AMCOR
#define DECODE_AMCOR           DECODE_AC_ALL
#undef DECODE_ARGO
#define DECODE_ARGO            DECODE_AC_ALL
#undef DECODE_BOSCH144
#define DECODE_BOSCH144        DECODE_AC_ALL
#undef DECODE_CARRIER_AC64
#define DECODE_CARRIER_AC64    DECODE_AC_ALL
#undef DECODE_COOLIX
#define DECODE_COOLIX          DECODE_AC_ALL
#undef DECODE_CORONA_AC
#define DECODE_CORONA_AC       DECODE_AC_ALL
#undef DECODE_DAIKIN
#define DECODE_DAIKIN          DECODE_AC_ALL
#undef DECODE_DAIKIN2
#define DECODE_DAIKIN2         DECODE_AC_ALL
#undef DECODE_DAIKIN64
#define DECODE_DAIKIN64        DECODE_AC_ALL
#undef DECODE_DAIKIN128
#define DECODE_DAIKIN128       DECODE_AC_ALL
#undef DECODE_DAIKIN152
#define DECODE_DAIKIN152       DECODE_AC_ALL
#undef DECODE_DAIKIN160
#define DECODE_DAIKIN160       DECODE_AC_ALL
#undef DECODE_DAIKIN176
#define DECODE_DAIKIN176       DECODE_AC_ALL
#undef DECODE_DAIKIN216
#define DECODE_DAIKIN216       DECODE_AC_ALL
#undef DECODE_DELONGHI_AC
#define DECODE_DELONGHI_AC     DECODE_AC_ALL
#undef DECODE_ECOCLIM
#define DECODE_ECOCLIM         DECODE_AC_ALL
#undef DECODE_ELECTRA_AC
#define DECODE_ELECTRA_AC      DECODE_AC_ALL
#undef DECODE_FUJITSU_AC
#define DECODE_FUJITSU_AC      DECODE_AC_ALL
#undef DECODE_GOODWEATHER
#define DECODE_GOODWEATHER     DECODE_AC_ALL
#undef DECODE_GREE
#define DECODE_GREE            DECODE_AC_ALL
#undef DECODE_HAIER_AC
#define DECODE_HAIER_AC        DECODE_AC_ALL
#undef DECODE_HAIER_AC160
#define DECODE_HAIER_AC160     DECODE_AC_ALL
#undef DECODE_HAIER_AC176
#define DECODE_HAIER_AC176     DECODE_AC_ALL
#undef DECODE_HAIER_AC_YRW02
#define DECODE_HAIER_AC_YRW02  DECODE_AC_ALL
#undef DECODE_HITACHI_AC
#define DECODE_HITACHI_AC      DECODE_AC_ALL
#undef DECODE_HITACHI_AC1
#define DECODE_HITACHI_AC1     DECODE_AC_ALL
#undef DECODE_HITACHI_AC264
#define DECODE_HITACHI_AC264   DECODE_AC_ALL
#undef DECODE_HITACHI_AC296
#define DECODE_HITACHI_AC296   DECODE_AC_ALL
#undef DECODE_HITACHI_AC344
#define DECODE_HITACHI_AC344   DECODE_AC_ALL
#undef DECODE_HITACHI_AC424
#define DECODE_HITACHI_AC424   DECODE_AC_ALL
#undef DECODE_KELON
#define DECODE_KELON           DECODE_AC_ALL
#undef DECODE_KELVINATOR
#define DECODE_KELVINATOR      DECODE_AC_ALL
#undef DECODE_LG
#define DECODE_LG              DECODE_AC_ALL
#undef DECODE_MIDEA
#define DECODE_MIDEA           DECODE_AC_ALL
#undef DECODE_MIRAGE
#define DECODE_MIRAGE          DECODE_AC_ALL
#undef DECODE_MITSUBISHI_AC
#define DECODE_MITSUBISHI_AC   DECODE_AC_ALL
#undef DECODE_MITSUBISHI112
#define DECODE_MITSUBISHI112   DECODE_AC_ALL
#undef DECODE_MITSUBISHI136
#define DECODE_MITSUBISHI136   DECODE_AC_ALL
#undef DECODE_MITSUBISHIHEAVY
#define DECODE_MITSUBISHIHEAVY DECODE_AC_ALL
#undef DECODE_NEOCLIMA
#define DECODE_NEOCLIMA        DECODE_AC_ALL
#undef DECODE_PANASONIC_AC
#define DECODE_PANASONIC_AC    DECODE_AC_ALL
#undef DECODE_PANASONIC_AC32
#define DECODE_PANASONIC_AC32  DECODE_AC_ALL
#undef DECODE_RHOSS
#define DECODE_RHOSS           DECODE_AC_ALL
#undef DECODE_SAMSUNG_AC
#define DECODE_SAMSUNG_AC      DECODE_AC_ALL
#undef DECODE_SAMSUNG
#define DECODE_SAMSUNG         DECODE_AC_ALL
#undef DECODE_SANYO_AC
#define DECODE_SANYO_AC        DECODE_AC_ALL
#undef DECODE_SANYO_AC88
#define DECODE_SANYO_AC88      DECODE_AC_ALL
#undef DECODE_SHARP_AC
#define DECODE_SHARP_AC        DECODE_AC_ALL
#undef DECODE_TCL112AC
#define DECODE_TCL112AC        DECODE_AC_ALL
#undef DECODE_TECHNIBEL_AC
#define DECODE_TECHNIBEL_AC    DECODE_AC_ALL
#undef DECODE_TECO
#define DECODE_TECO            DECODE_AC_ALL
#undef DECODE_TEKNOPOINT
#define DECODE_TEKNOPOINT      DECODE_AC_ALL
#undef DECODE_TOSHIBA_AC
#define DECODE_TOSHIBA_AC      DECODE_AC_ALL
#undef DECODE_TRANSCOLD
#define DECODE_TRANSCOLD       DECODE_AC_ALL
#undef DECODE_TROTEC
#define DECODE_TROTEC          DECODE_AC_ALL
#undef DECODE_TROTEC_3550
#define DECODE_TROTEC_3550     DECODE_AC_ALL
#undef DECODE_TRUMA
#define DECODE_TRUMA           DECODE_AC_ALL
#undef DECODE_VESTEL_AC
#define DECODE_VESTEL_AC       DECODE_AC_ALL
#undef DECODE_VOLTAS
#define DECODE_VOLTAS          DECODE_AC_ALL
#undef DECODE_WHIRLPOOL_AC
#define DECODE_WHIRLPOOL_AC    DECODE_AC_ALL
#endif

#if (DECODE_ARGO || DECODE_DAIKIN || DECODE_FUJITSU_AC || DECODE_GREE || \
     DECODE_KELVINATOR || DECODE_MITSUBISHI_AC || DECODE_TOSHIBA_AC || \
     DECODE_TROTEC || DECODE_HAIER_AC || DECODE_HITACHI_AC || \
     DECODE_HITACHI_AC1 || DECODE_HITACHI_AC2 || DECODE_HAIER_AC_YRW02 || \
     DECODE_WHIRLPOOL_AC || DECODE_SAMSUNG_AC || DECODE_ELECTRA_AC || \
     DECODE_PANASONIC_AC || DECODE_MWM || DECODE_DAIKIN2 || \
     DECODE_VESTEL_AC || DECODE_TCL112AC || DECODE_MITSUBISHIHEAVY || \
     DECODE_DAIKIN216 || DECODE_SHARP_AC || DECODE_DAIKIN160 || \
     DECODE_NEOCLIMA || DECODE_DAIKIN176 || DECODE_DAIKIN128 || \
     DECODE_AMCOR || DECODE_DAIKIN152 || DECODE_MITSUBISHI136 || \
     DECODE_MITSUBISHI112 || DECODE_HITACHI_AC424 || DECODE_HITACHI_AC3 || \
     DECODE_HITACHI_AC344 || DECODE_CORONA_AC || DECODE_SANYO_AC || \
     DECODE_VOLTAS || DECODE_MIRAGE || DECODE_HAIER_AC176 || \
     DECODE_TEKNOPOINT || DECODE_KELON || DECODE_TROTEC_3550 || \
     DECODE_SANYO_AC88 || DECODE_RHOSS || DECODE_HITACHI_AC264 || \
     DECODE_KELON168 || DECODE_HITACHI_AC296 || DECODE_CARRIER_AC128 || \
     DECODE_DAIKIN200 || DECODE_HAIER_AC160 || DECODE_TCL96AC || \
     DECODE_BOSCH144 || DECODE_SANYO_AC152 || DECODE_DAIKIN312 || \
     false)

#define DECODE_AC true
#else
#define DECODE_AC false
#endif

#ifndef ALLOW_DELAY_CALLS
#define ALLOW_DELAY_CALLS true
#endif

#ifndef ENABLE_NOISE_FILTER_OPTION
#define ENABLE_NOISE_FILTER_OPTION true
#endif

typedef  enum decode_type_enum {
  UNKNOWN=-1,
  UNUSED=0,
  RC5,
  RC6,
  NEC,
  SONY,
  PANASONIC,
  JVC,
  SAMSUNG,
  WHYNTER,
  AIWA_RC_T501,
  LG,
  SANYO,
  MITSUBISHI,
  DISH,
  SHARP,
  COOLIX,
  DAIKIN,
  DENON,
  KELVINATOR,
  SHERWOOD,
  MITSUBISHI_AC,
  RCMM,
  SANYO_LC7461,
  RC5X,
  GREE,
  PRONTO,
  NEC_LIKE,
  ARGO,
  TROTEC,
  NIKAI,
  RAW,
  GLOBALCACHE,
  TOSHIBA_AC,
  FUJITSU_AC,
  MIDEA,
  MAGIQUEST,
  LASERTAG,
  CARRIER_AC,
  HAIER_AC,
  MITSUBISHI2,
  HITACHI_AC,
  HITACHI_AC1,
  HITACHI_AC2,
  GICABLE,
  HAIER_AC_YRW02,
  WHIRLPOOL_AC,
  SAMSUNG_AC,
  LUTRON,
  ELECTRA_AC,
  PANASONIC_AC,
  PIONEER,
  LG2,
  MWM,
  DAIKIN2,
  VESTEL_AC,
  TECO,
  SAMSUNG36,
  TCL112AC,
  LEGOPF,
  MITSUBISHI_HEAVY_88,
  MITSUBISHI_HEAVY_152,
  DAIKIN216,
  SHARP_AC,
  GOODWEATHER,
  INAX,
  DAIKIN160,
  NEOCLIMA,
  DAIKIN176,
  DAIKIN128,
  AMCOR,
  DAIKIN152,
  MITSUBISHI136,
  MITSUBISHI112,
  HITACHI_AC424,
  SONY_38K,
  EPSON,
  SYMPHONY,
  HITACHI_AC3,
  DAIKIN64,
  AIRWELL,
  DELONGHI_AC,
  DOSHISHA,
  MULTIBRACKETS,
  CARRIER_AC40,
  CARRIER_AC64,
  HITACHI_AC344,
  CORONA_AC,
  MIDEA24,
  ZEPEAL,
  SANYO_AC,
  VOLTAS,
  METZ,
  TRANSCOLD,
  TECHNIBEL_AC,
  MIRAGE,
  ELITESCREENS,
  PANASONIC_AC32,
  MILESTAG2,
  ECOCLIM,
  XMP,
  TRUMA,
  HAIER_AC176,
  TEKNOPOINT,
  KELON,
  TROTEC_3550,
  SANYO_AC88,
  BOSE,
  ARRIS,
  RHOSS,
  AIRTON,
  COOLIX48,
  HITACHI_AC264,
  KELON168,
  HITACHI_AC296,
  DAIKIN200,
  HAIER_AC160,
  CARRIER_AC128,
  TOTO,
  CLIMABUTLER,
  TCL96AC,
  BOSCH144,
  SANYO_AC152,
  DAIKIN312,

  kLastDecodeType=DAIKIN312,
} decode_type_t;

#define kNoRepeat 0
#define kSingleRepeat 1

#define kAirtonBits 56
#define kAirtonDefaultRepeat kNoRepeat
#define kAirwellBits 34
#define kAirwellMinRepeats 2
#define kAiwaRcT501Bits 15
#define kAiwaRcT501MinRepeats kSingleRepeat
#define kAlokaBits 32
#define kAmcorStateLength 8
#define kAmcorBits (kAmcorStateLength * 8)
#define kAmcorDefaultRepeat kSingleRepeat
#define kArgoStateLength 12
#define kArgoBits (kArgoStateLength * 8)
#define kArgoDefaultRepeat kNoRepeat
#define kArrisBits 32
#define kBosch144StateLength 18
#define kBosch144Bits (kBosch144StateLength * 8)
#define kCoolixBits 24
#define kCoolix48Bits (kCoolixBits * 2)
#define kCoolixDefaultRepeat kSingleRepeat
#define kCarrierAcBits 32
#define kCarrierAcMinRepeat kNoRepeat
#define kCarrierAc40Bits 40
#define kCarrierAc40MinRepeat 2
#define kCarrierAc64Bits 64
#define kCarrierAc64MinRepeat kNoRepeat
#define kCarrierAc128StateLength 16
#define kCarrierAc128Bits (kCarrierAc128StateLength * 8)
#define kCarrierAc128MinRepeat kNoRepeat
#define kCoronaAcStateLengthShort 7
#define kCoronaAcStateLength (kCoronaAcStateLengthShort * 3)
#define kCoronaAcBitsShort (kCoronaAcStateLengthShort * 8)
#define kCoronaAcBits (kCoronaAcStateLength * 8)
#define kDaikinStateLength 35
#define kDaikinBits (kDaikinStateLength * 8)
#define kDaikinStateLengthShort (kDaikinStateLength - 8)
#define kDaikinBitsShort (kDaikinStateLengthShort * 8)
#define kDaikinDefaultRepeat kNoRepeat
#define kDaikin2StateLength 39
#define kDaikin2Bits (kDaikin2StateLength * 8)
#define kDaikin2DefaultRepeat kNoRepeat
#define kDaikin64Bits 64
#define kDaikin64DefaultRepeat kNoRepeat
#define kDaikin160StateLength 20
#define kDaikin160Bits (kDaikin160StateLength * 8)
#define kDaikin160DefaultRepeat kNoRepeat
#define kDaikin128StateLength 16
#define kDaikin128Bits (kDaikin128StateLength * 8)
#define kDaikin128DefaultRepeat kNoRepeat
#define kDaikin152StateLength 19
#define kDaikin152Bits (kDaikin152StateLength * 8)
#define kDaikin152DefaultRepeat kNoRepeat
#define kDaikin176StateLength 22
#define kDaikin176Bits (kDaikin176StateLength * 8)
#define kDaikin176DefaultRepeat kNoRepeat
#define kDaikin200StateLength 25
#define kDaikin200Bits (kDaikin200StateLength * 8)
#define kDaikin200DefaultRepeat kNoRepeat
#define kDaikin216StateLength 27
#define kDaikin216Bits (kDaikin216StateLength * 8)
#define kDaikin216DefaultRepeat kNoRepeat
#define kDaikin312StateLength 39
#define kDaikin312Bits (kDaikin312StateLength * 8)
#define kDaikin312DefaultRepeat kNoRepeat
#define kDelonghiAcBits 64
#define kDelonghiAcDefaultRepeat kNoRepeat
#define kTechnibelAcBits 56
#define kTechnibelAcDefaultRepeat kNoRepeat
#define kDenonBits 15
#define kDenon48Bits 48
#define kDenonLegacyBits 14
#define kDishBits 16
#define kDishMinRepeat 3
#define kDoshishaBits 40
#define kEcoclimBits 56
#define kEcoclimShortBits 15
#define kEpsonBits 32
#define kEpsonMinRepeat 2
#define kElectraAcStateLength 13
#define kElectraAcBits (kElectraAcStateLength * 8)
#define kElectraAcMinRepeat kNoRepeat
#define kEliteScreensBits 32
#define kEliteScreensDefaultRepeat kSingleRepeat
#define kFujitsuAcMinRepeat kNoRepeat
#define kFujitsuAcStateLength 16
#define kFujitsuAcStateLengthShort 7
#define kFujitsuAcBits (kFujitsuAcStateLength * 8)
#define kFujitsuAcMinBits ((kFujitsuAcStateLengthShort - 1) * 8)
#define kGicableBits 16
#define kGicableMinRepeat kSingleRepeat
#define kGoodweatherBits 48
#define kGoodweatherMinRepeat kNoRepeat
#define kGreeStateLength 8
#define kGreeBits (kGreeStateLength * 8)
#define kGreeDefaultRepeat kNoRepeat
#define kHaierACStateLength 9
#define kHaierACBits (kHaierACStateLength * 8)
#define kHaierAcDefaultRepeat kNoRepeat
#define kHaierACYRW02StateLength 14
#define kHaierACYRW02Bits (kHaierACYRW02StateLength * 8)
#define kHaierAcYrw02DefaultRepeat kNoRepeat
#define kHaierAC160StateLength 20
#define kHaierAC160Bits (kHaierAC160StateLength * 8)
#define kHaierAc160DefaultRepeat kNoRepeat
#define kHaierAC176StateLength 22
#define kHaierAC176Bits (kHaierAC176StateLength * 8)
#define kHaierAc176DefaultRepeat kNoRepeat
#define kHitachiAcStateLength 28
#define kHitachiAcBits (kHitachiAcStateLength * 8)
#define kHitachiAcDefaultRepeat kNoRepeat
#define kHitachiAc1StateLength 13
#define kHitachiAc1Bits (kHitachiAc1StateLength * 8)
#define kHitachiAc2StateLength 53
#define kHitachiAc2Bits (kHitachiAc2StateLength * 8)
#define kHitachiAc3StateLength 27
#define kHitachiAc3Bits (kHitachiAc3StateLength * 8)
#define kHitachiAc3MinStateLength 15
#define kHitachiAc3MinBits (kHitachiAc3MinStateLength * 8)
#define kHitachiAc264StateLength 33
#define kHitachiAc264Bits (kHitachiAc264StateLength * 8)
#define kHitachiAc296StateLength 37
#define kHitachiAc296Bits (kHitachiAc296StateLength * 8)
#define kHitachiAc344StateLength 43
#define kHitachiAc344Bits (kHitachiAc344StateLength * 8)
#define kHitachiAc424StateLength 53
#define kHitachiAc424Bits (kHitachiAc424StateLength * 8)
#define kInaxBits 24
#define kInaxMinRepeat kSingleRepeat
#define kJvcBits 16
#define kKelonBits 48
#define kKelon168StateLength 21
#define kKelon168Bits (kKelon168StateLength * 8)
#define kKelvinatorStateLength 16
#define kKelvinatorBits (kKelvinatorStateLength * 8)
#define kKelvinatorDefaultRepeat kNoRepeat
#define kLasertagBits 13
#define kLasertagMinRepeat kNoRepeat
#define kLegoPfBits 16
#define kLegoPfMinRepeat kNoRepeat
#define kLgBits 28
#define kLg32Bits 32
#define kLgDefaultRepeat kNoRepeat
#define kLutronBits 35
#define kMagiquestBits 56
#define kMetzBits 19
#define kMetzMinRepeat kNoRepeat
#define kMideaBits 48
#define kMideaMinRepeat kNoRepeat
#define kMidea24Bits 24
#define kMidea24MinRepeat kSingleRepeat
#define kMirageStateLength 15
#define kMirageBits (kMirageStateLength * 8)
#define kMirageMinRepeat kNoRepeat
#define kMitsubishiBits 16

#define kMitsubishiMinRepeat kSingleRepeat
#define kMitsubishiACStateLength 18
#define kMitsubishiACBits (kMitsubishiACStateLength * 8)
#define kMitsubishiACMinRepeat kSingleRepeat
#define kMitsubishi136StateLength 17
#define kMitsubishi136Bits (kMitsubishi136StateLength * 8)
#define kMitsubishi136MinRepeat kNoRepeat
#define kMitsubishi112StateLength 14
#define kMitsubishi112Bits (kMitsubishi112StateLength * 8)
#define kMitsubishi112MinRepeat kNoRepeat
#define kMitsubishiHeavy88StateLength 11
#define kMitsubishiHeavy88Bits (kMitsubishiHeavy88StateLength * 8)
#define kMitsubishiHeavy88MinRepeat kNoRepeat
#define kMitsubishiHeavy152StateLength 19
#define kMitsubishiHeavy152Bits (kMitsubishiHeavy152StateLength * 8)
#define kMitsubishiHeavy152MinRepeat kNoRepeat
#define kMultibracketsBits 8
#define kMultibracketsDefaultRepeat kSingleRepeat
#define kNikaiBits 24
#define kNECBits 32
#define kNeoclimaStateLength 12
#define kNeoclimaBits (kNeoclimaStateLength * 8)
#define kNeoclimaMinRepeat kNoRepeat
#define kPanasonicBits 48
#define kPanasonicManufacturer 0x4004
#define kPanasonicAcStateLength 27
#define kPanasonicAcStateShortLength 16
#define kPanasonicAcBits (kPanasonicAcStateLength * 8)
#define kPanasonicAcShortBits (kPanasonicAcStateShortLength * 8)
#define kPanasonicAcDefaultRepeat kNoRepeat
#define kPanasonicAc32Bits 32
#define kPioneerBits 64
#define kProntoMinLength 6
#define kRC5RawBits 14
#define kRC5Bits (kRC5RawBits - 2)
#define kRC5XBits (kRC5RawBits - 1)
#define kRC6Mode0Bits 20
#define kRC6_36Bits 36
#define kRCMMBits 24
#define kSamsungBits 32
#define kSamsung36Bits 36
#define kSamsungAcStateLength 14
#define kSamsungAcBits (kSamsungAcStateLength * 8)
#define kSamsungAcExtendedStateLength 21
#define kSamsungAcExtendedBits (kSamsungAcExtendedStateLength * 8 )
#define kSamsungAcDefaultRepeat kNoRepeat
#define kSanyoAcStateLength 9
#define kSanyoAcBits (kSanyoAcStateLength * 8)
#define kSanyoAc88StateLength 11
#define kSanyoAc88Bits (kSanyoAc88StateLength * 8 )
#define kSanyoAc88MinRepeat 2
#define kSanyoAc152StateLength 19
#define kSanyoAc152Bits (kSanyoAc152StateLength * 8 )
#define kSanyoAc152MinRepeat kNoRepeat
#define kSanyoSA8650BBits 12
#define kSanyoLC7461AddressBits 13
#define kSanyoLC7461CommandBits 8
#define kSanyoLC7461Bits ((kSanyoLC7461AddressBits + kSanyoLC7461CommandBits) * 2)
#define  kSharpAddressBits 5
#define  kSharpCommandBits 8
#define kSharpBits (kSharpAddressBits + kSharpCommandBits + 2)
#define kSharpAcStateLength 13
#define kSharpAcBits (kSharpAcStateLength * 8)
#define kSharpAcDefaultRepeat kNoRepeat
#define  kSherwoodBits kNECBits
#define kSherwoodMinRepeat kSingleRepeat
#define kSony12Bits 12
#define kSony15Bits 15
#define kSony20Bits 20
#define kSonyMinBits 12
#define kSonyMinRepeat 2
#define kSymphonyBits 12
#define kSymphonyDefaultRepeat 3
#define kTcl96AcStateLength 12
#define kTcl96AcBits (kTcl96AcStateLength * 8)
#define kTcl96AcDefaultRepeat kNoRepeat
#define kTcl112AcStateLength 14
#define kTcl112AcBits (kTcl112AcStateLength * 8)
#define kTcl112AcDefaultRepeat kNoRepeat
#define kTecoBits 35
#define kTecoDefaultRepeat kNoRepeat
#define kTeknopointStateLength 14
#define kTeknopointBits (kTeknopointStateLength * 8)
#define kToshibaACStateLength 9
#define kToshibaACBits (kToshibaACStateLength * 8 )
#define kToshibaACMinRepeat kSingleRepeat
#define kToshibaACStateLengthShort (kToshibaACStateLength - 2)
#define kToshibaACBitsShort (kToshibaACStateLengthShort * 8)
#define kToshibaACStateLengthLong (kToshibaACStateLength + 1)
#define kToshibaACBitsLong (kToshibaACStateLengthLong * 8)
#define kTotoBits 24
#define kTotoShortBits kTotoBits
#define kTotoLongBits (kTotoShortBits * 2)
#define kTotoDefaultRepeat kSingleRepeat
#define kTranscoldBits 24
#define kTranscoldDefaultRepeat kNoRepeat
#define kTrotecStateLength 9
#define kTrotecBits (kTrotecStateLength * 8)
#define kTrotecDefaultRepeat kNoRepeat
#define kTrumaBits 56
#define kWhirlpoolAcStateLength 21
#define kWhirlpoolAcBits (kWhirlpoolAcStateLength * 8)
#define kWhirlpoolAcDefaultRepeat kNoRepeat
#define kWhynterBits 32
#define  kVestelAcBits 56
#define kXmpBits 64
#define kZepealBits 16
#define kZepealMinRepeat 4
#define kVoltasBits 80
#define kVoltasStateLength 10
#define kMilesTag2ShotBits 14
#define kMilesTag2MsgBits 24
#define kMilesMinRepeat 0
#define kBoseBits 16
#define kRhossStateLength 12
#define kRhossBits (kRhossStateLength * 8)
#define kRhossDefaultRepeat 0
#define kClimaButlerBits 52

#define AIWA_RC_T501_BITS             kAiwaRcT501Bits
#define ARGO_COMMAND_LENGTH           kArgoStateLength
#define COOLIX_BITS                   kCoolixBits
#define CARRIER_AC_BITS               kCarrierAcBits
#define DAIKIN_COMMAND_LENGTH         kDaikinStateLength
#define DENON_BITS                    kDenonBits
#define DENON_48_BITS                 kDenon48Bits
#define DENON_LEGACY_BITS             kDenonLegacyBits
#define DISH_BITS                     kDishBits
#define FUJITSU_AC_MIN_REPEAT         kFujitsuAcMinRepeat
#define FUJITSU_AC_STATE_LENGTH       kFujitsuAcStateLength
#define FUJITSU_AC_STATE_LENGTH_SHORT kFujitsuAcStateLengthShort
#define FUJITSU_AC_BITS               kFujitsuAcBits
#define FUJITSU_AC_MIN_BITS           kFujitsuAcMinBits
#define GICABLE_BITS                  kGicableBits
#define GREE_STATE_LENGTH             kGreeStateLength
#define HAIER_AC_STATE_LENGTH         kHaierACStateLength
#define HAIER_AC_YRW02_STATE_LENGTH   kHaierACYRW02StateLength
#define HITACHI_AC_STATE_LENGTH       kHitachiAcStateLength
#define HITACHI_AC_BITS               kHitachiAcBits
#define HITACHI_AC1_STATE_LENGTH      kHitachiAc1StateLength
#define HITACHI_AC1_BITS              kHitachiAc1Bits
#define HITACHI_AC2_STATE_LENGTH      kHitachiAc2StateLength
#define HITACHI_AC2_BITS              kHitachiAc2Bits
#define HITACHI_AC296_STATE_LENGTH    kHitachiAc296StateLength
#define HITACHI_AC296_BITS            kHitachiAc296Bits
#define JVC_BITS                      kJvcBits
#define KELVINATOR_STATE_LENGTH       kKelvinatorStateLength
#define LASERTAG_BITS                 kLasertagBits
#define LG_BITS                       kLgBits
#define LG32_BITS                     kLg32Bits
#define MAGIQUEST_BITS                kMagiquestBits
#define MIDEA_BITS                    kMideaBits
#define MITSUBISHI_BITS               kMitsubishiBits
#define MITSUBISHI_AC_STATE_LENGTH    kMitsubishiACStateLength
#define NEC_BITS                      kNECBits
#define NIKAI_BITS                    kNikaiBits
#define PANASONIC_BITS                kPanasonicBits
#define RC5_BITS                      kRC5Bits
#define RC5X_BITS                     kRC5XBits
#define RC6_MODE0_BITS                kRC6Mode0Bits
#define RC6_36_BITS                   kRC6_36Bits
#define RCMM_BITS                     kRCMMBits
#define SANYO_LC7461_BITS             kSanyoLC7461Bits
#define SAMSUNG_BITS                  kSamsungBits
#define SANYO_SA8650B_BITS            kSanyoSA8650BBits
#define SHARP_BITS                    kSharpBits
#define SHERWOOD_BITS                 kSherwoodBits
#define SONY_12_BITS                  kSony12Bits
#define SONY_15_BITS                  kSony15Bits
#define SONY_20_BITS                  kSony20Bits
#define TOSHIBA_AC_STATE_LENGTH       kToshibaACStateLength
#define TROTEC_COMMAND_LENGTH         kTrotecStateLength
#define WHYNTER_BITS                  kWhynterBits

#endif
