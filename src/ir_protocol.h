// Copyright 2024 - IR Protocol Union Header
///
/// Usage:
///   - Use `ir_ac_protocol_t` when you want to handle any AC protocol
///     (e.g. a universal remote that decodes/sends multiple protocols).
///   - Use the specific protocol struct (e.g. `SamsungProtocol`) when you
///     only need a single protocol (smaller memory footprint).

#ifndef IR_PROTOCOL_H_
#define IR_PROTOCOL_H_

#include "ir_Class.h"

#include "ir_Airton.h"
#include "ir_Airwell.h"
#include "ir_Amcor.h"
#include "ir_Argo.h"
#include "ir_Bosch.h"
#include "ir_Carrier.h"
#include "ir_Coolix.h"
#include "ir_Corona.h"
#include "ir_Daikin.h"
#include "ir_Delonghi.h"
#include "ir_Ecoclim.h"
#include "ir_Electra.h"
#include "ir_Fujitsu.h"
#include "ir_Goodweather.h"
#include "ir_Gree.h"
#include "ir_Haier.h"
#include "ir_Hitachi.h"
#include "ir_Kelon.h"
#include "ir_Kelvinator.h"
#include "ir_LG.h"
#include "ir_Midea.h"
#include "ir_Mirage.h"
#include "ir_Mitsubishi.h"
#include "ir_MitsubishiHeavy.h"
#include "ir_Neoclima.h"
#include "ir_Panasonic.h"
#include "ir_Rhoss.h"
#include "ir_Samsung.h"
#include "ir_Sanyo.h"
#include "ir_Sharp.h"
#include "ir_Tcl.h"
#include "ir_Teco.h"
#include "ir_Technibel.h"
#include "ir_Toshiba.h"
#include "ir_Transcold.h"
#include "ir_Trotec.h"
#include "ir_Truma.h"
#include "ir_Vestel.h"
#include "ir_Voltas.h"
#include "ir_Whirlpool.h"

typedef union {
    AirtonProtocol       airton;
    AirwellProtocol      airwell;
    AmcorProtocol        amcor;
    ArgoProtocol         argo;
    Bosch144Protocol     bosch144;
    CarrierProtocol      carrier;
    CoolixProtocol       coolix;
    CoronaProtocol       corona;
    DaikinESPProtocol    daikin;
    Daikin2Protocol      daikin2;
    Daikin64Protocol     daikin64;
    Daikin128Protocol    daikin128;
    Daikin152Protocol    daikin152;
    Daikin160Protocol    daikin160;
    Daikin176Protocol    daikin176;
    Daikin216Protocol    daikin216;
    DelonghiProtocol     delonghi;
    EcoclimProtocol      ecoclim;
    ElectraProtocol      electra;
    FujitsuProtocol      fujitsu;
    GoodweatherProtocol  goodweather;
    GreeProtocol         gree;
    HaierProtocol        haier;
    HaierAc176Protocol   haier176;
    HaierAc160Protocol   haier160;
    HitachiProtocol      hitachi;
    Hitachi1Protocol     hitachi1;
    Hitachi3Protocol     hitachi3;
    Hitachi424Protocol   hitachi424;
    HitachiAC264Protocol hitachi264;
    HitachiAC296Protocol hitachi296;
    KelonProtocol        kelon;
    KelvinatorProtocol   kelvinator;
    LGProtocol           lg;
    MideaProtocol        midea;
    MirageProtocol       mirage;
    MitsubishiProtocol   mitsubishi;
    Mitsubishi112Protocol mitsubishi112;
    Mitsubishi136Protocol mitsubishi136;
    MitsubishiHeavy88Protocol  mitsubishi_heavy_88;
    MitsubishiHeavy152Protocol mitsubishi_heavy_152;
    NeoclimaProtocol     neoclima;
    PanasonicProtocol    panasonic;
    PanasonicAc32Protocol panasonic32;
    RhossProtocol        rhoss;
    SamsungProtocol      samsung;
    SanyoProtocol        sanyo;
    SanyoAc88Protocol    sanyo88;
    SharpProtocol        sharp;
    Tcl112Protocol       tcl112;
    TecoProtocol         teco;
    TechnibelProtocol    technibel;
    ToshibaProtocol      toshiba;
    TranscoldProtocol    transcold;
    TrotecProtocol       trotec;
    Trotec3550Protocol   trotec3550;
    TrumaProtocol        truma;
    VestelProtocol       vestel;
    VoltasProtocol       voltas;
    WhirlpoolProtocol    whirlpool;
} ir_ac_protocol_t;

#endif
