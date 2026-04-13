#include "stdbool.h"
#include "stdint.h"
#include "string.h"
#include "strings.h"
#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_utils.h"
#include "irtext.h"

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
#include "ir_Technibel.h"
#include "ir_Teco.h"
#include "ir_Toshiba.h"
#include "ir_Transcold.h"
#include "ir_Trotec.h"
#include "ir_Truma.h"
#include "ir_Vestel.h"
#include "ir_Voltas.h"
#include "ir_Whirlpool.h"

#include "ir_ac.h"

void IRac(ir_send_ctx_t *sctx, ir_ac_ctx_t *ctx, const uint16_t pin, const bool inverted,
          const bool use_modulation) {
  ctx->pin = pin;
  ctx->inverted = inverted;
  ctx->modulation = use_modulation;
  initStateObj(&ctx->next);
  markAsSent(ctx);
}

void initState(state_t *state,
                     const decode_type_t vendor, const int16_t model,
                     const bool power, const opmode_t mode,
                     const float degrees, const bool celsius,
                     const fanspeed_t fan,
                     const swingv_t swingv, const swingh_t swingh,
                     const bool quiet, const bool turbo, const bool econo,
                     const bool light, const bool filter, const bool clean,
                     const bool beep, const int16_t sleep,
                     const int16_t clock) {
  state->protocol = vendor;
  state->model = model;
  state->power = power;
  state->mode = mode;
  state->degrees = degrees;
  state->celsius = celsius;
  state->fanspeed = fan;
  state->swingv = swingv;
  state->swingh = swingh;
  state->quiet = quiet;
  state->turbo = turbo;
  state->econo = econo;
  state->light = light;
  state->filter = filter;
  state->clean = clean;
  state->beep = beep;
  state->sleep = sleep;
  state->clock = clock;
}

void initStateObj(state_t *state) {
  state->protocol = UNKNOWN;
  state->model = -1;
  state->power = false;
  state->mode = kOffOpMode;
  state->degrees = 25;
  state->celsius = true;
  state->fanspeed = kAutoFanSpeed;
  state->swingv = kOffSwingV;
  state->swingh = kOffSwingH;
  state->quiet = false;
  state->turbo = false;
  state->econo = false;
  state->light = false;
  state->filter = false;
  state->clean = false;
  state->beep = false;
  state->sleep = -1;
  state->clock = -1;
}

state_t getState(const ir_ac_ctx_t *ctx) { return ctx->next; }

state_t getStatePrev(const ir_ac_ctx_t *ctx) { return ctx->prev; }

bool isProtocolSupported(const decode_type_t protocol) {
  switch (protocol) {
#if SEND_AIRTON
    case AIRTON:
#endif
#if SEND_AIRWELL
    case AIRWELL:
#endif
#if SEND_AMCOR
    case AMCOR:
#endif
#if SEND_ARGO
    case ARGO:
#endif
#if SEND_BOSCH144
    case BOSCH144:
#endif
#if SEND_CARRIER_AC64
    case CARRIER_AC64:
#endif
#if SEND_COOLIX
    case COOLIX:
#endif
#if SEND_CORONA_AC
    case CORONA_AC:
#endif
#if SEND_DAIKIN
    case DAIKIN:
#endif
#if SEND_DAIKIN128
    case DAIKIN128:
#endif
#if SEND_DAIKIN152
    case DAIKIN152:
#endif
#if SEND_DAIKIN160
    case DAIKIN160:
#endif
#if SEND_DAIKIN176
    case DAIKIN176:
#endif
#if SEND_DAIKIN2
    case DAIKIN2:
#endif
#if SEND_DAIKIN216
    case DAIKIN216:
#endif
#if SEND_DAIKIN64
    case DAIKIN64:
#endif
#if SEND_DELONGHI_AC
    case DELONGHI_AC:
#endif
#if SEND_ECOCLIM
    case ECOCLIM:
#endif
#if SEND_ELECTRA_AC
    case ELECTRA_AC:
#endif
#if SEND_FUJITSU_AC
    case FUJITSU_AC:
#endif
#if SEND_GOODWEATHER
    case GOODWEATHER:
#endif
#if SEND_GREE
    case GREE:
#endif
#if SEND_HAIER_AC
    case HAIER_AC:
#endif
#if SEND_HAIER_AC160
    case HAIER_AC160:
#endif
#if SEND_HAIER_AC176
    case HAIER_AC176:
#endif
#if SEND_HAIER_AC_YRW02
    case HAIER_AC_YRW02:
#endif
#if SEND_HITACHI_AC
    case HITACHI_AC:
#endif
#if SEND_HITACHI_AC1
    case HITACHI_AC1:
#endif
#if SEND_HITACHI_AC264
    case HITACHI_AC264:
#endif
#if SEND_HITACHI_AC296
    case HITACHI_AC296:
#endif
#if SEND_HITACHI_AC344
    case HITACHI_AC344:
#endif
#if SEND_HITACHI_AC424
    case HITACHI_AC424:
#endif
#if SEND_KELON
    case KELON:
#endif
#if SEND_KELVINATOR
    case KELVINATOR:
#endif
#if SEND_LG
    case LG:
    case LG2:
#endif
#if SEND_MIDEA
    case MIDEA:
#endif
#if SEND_MIRAGE
    case MIRAGE:
#endif
#if SEND_MITSUBISHI_AC
    case MITSUBISHI_AC:
#endif
#if SEND_MITSUBISHI112
    case MITSUBISHI112:
#endif
#if SEND_MITSUBISHI136
    case MITSUBISHI136:
#endif
#if SEND_MITSUBISHIHEAVY
    case MITSUBISHI_HEAVY_88:
    case MITSUBISHI_HEAVY_152:
#endif
#if SEND_NEOCLIMA
    case NEOCLIMA:
#endif
#if SEND_PANASONIC_AC
    case PANASONIC_AC:
#endif
#if SEND_PANASONIC_AC32
    case PANASONIC_AC32:
#endif
#if SEND_RHOSS
    case RHOSS:
#endif
#if SEND_SAMSUNG_AC
    case SAMSUNG_AC:
#endif
#if SEND_SANYO_AC
    case SANYO_AC:
#endif
#if SEND_SANYO_AC88
    case SANYO_AC88:
#endif
#if SEND_SHARP_AC
    case SHARP_AC:
#endif
#if SEND_TCL112AC
    case TCL112AC:
#endif
#if SEND_TECHNIBEL_AC
    case TECHNIBEL_AC:
#endif
#if SEND_TECO
    case TECO:
#endif
#if SEND_TEKNOPOINT
    case TEKNOPOINT:
#endif
#if SEND_TOSHIBA_AC
    case TOSHIBA_AC:
#endif
#if SEND_TRANSCOLD
    case TRANSCOLD:
#endif
#if SEND_TROTEC
    case TROTEC:
#endif
#if SEND_TROTEC_3550
    case TROTEC_3550:
#endif
#if SEND_TRUMA
    case TRUMA:
#endif
#if SEND_VESTEL_AC
    case VESTEL_AC:
#endif
#if SEND_VOLTAS
    case VOLTAS:
#endif
    case WHIRLPOOL_AC:
      return true;
    default:
      return false;
  }
}

#if SEND_AIRTON

void airton(ir_send_ctx_t *sctx, AirtonProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const bool turbo,
                  const bool light, const bool econo, const bool filter,
                  const int16_t sleep) {
  airtonStateReset(ac);
  airtonSetPower(ac, on);
  airtonSetMode(ac, airtonConvertMode(mode));
  airtonSetTemp(ac, degrees);
  airtonSetFan(ac, airtonConvertFan(fan));
  airtonSetSwingV(ac, swingv != kOffSwingV);

  airtonSetLight(ac, light);
  airtonSetHealth(ac, filter);
  airtonSetTurbo(ac, turbo);
  airtonSetEcono(ac, econo);

  airtonSetSleep(ac, sleep >= 0);
  airtonSend(sctx, ac, 0);
}
#endif

#if SEND_AIRWELL

void airwell(ir_send_ctx_t *sctx, AirwellProtocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan) {
  airwellStateReset(ac);
  airwellSetPowerToggle(ac, on);
  airwellSetMode(ac, airwellConvertMode(mode));
  airwellSetTemp(ac, degrees);
  airwellSetFan(ac, airwellConvertFan(fan));

  airwellSend(sctx, ac, 0);
}
#endif

#if SEND_AMCOR

void amcor(ir_send_ctx_t *sctx, AmcorProtocol *ac,
                const bool on, const opmode_t mode, const float degrees,
                const fanspeed_t fan) {
  amcorStateReset(ac);
  amcorSetPower(ac, on);
  amcorSetMode(ac, amcorConvertMode(mode));
  amcorSetTemp(ac, degrees);
  amcorSetFan(ac, amcorConvertFan(fan));

  amcorSend(sctx, ac, 0);
}
#endif

#if SEND_ARGO

void argo(ir_send_ctx_t *sctx, ArgoProtocol *ac,
                const bool on, const opmode_t mode, const float degrees,
                const fanspeed_t fan, const swingv_t swingv,
                const bool turbo, const int16_t sleep) {
  argoStateReset(ac);
  argoSetPower(ac, on);
  argoSetMode(ac, argoConvertMode(mode));
  argoSetTemp(ac, degrees);
  argoSetFan(ac, argoConvertFan(fan));
  argoSetFlap(ac, argoConvertSwingV(swingv));

  argoSetMax(ac, turbo);

  argoSetNight(ac, sleep >= 0);
  argoSend(sctx, ac, 0);
}
#endif

#if SEND_BOSCH144

void bosch144(ir_send_ctx_t *sctx, Bosch144Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const bool quiet) {
  bosch144StateReset(ac);
  bosch144SetPower(ac, on);
  if (!on) {

      bosch144Send(sctx, ac, 0);
      return;
  }
  bosch144SetTemp(ac, degrees);
  bosch144SetFan(ac, bosch144ConvertFan(fan));
  bosch144SetMode(ac, bosch144ConvertMode(mode));
  bosch144SetQuiet(ac, quiet);
  bosch144Send(sctx, ac, 0);
}
#endif

#if SEND_CARRIER_AC64

void carrier64(ir_send_ctx_t *sctx, CarrierProtocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv, const int16_t sleep) {
  carrierAc64StateReset(ac);
  carrierAc64SetPower(ac, on);
  carrierAc64SetMode(ac, carrierAc64ConvertMode(mode));
  carrierAc64SetTemp(ac, degrees);
  carrierAc64SetFan(ac, carrierAc64ConvertFan(fan));
  carrierAc64SetSwingV(ac, (int8_t)swingv >= 0);

  carrierAc64SetSleep(ac, sleep >= 0);
  carrierAc64Send(sctx, ac, 0);
}
#endif

#if SEND_COOLIX

void coolix(ir_send_ctx_t *sctx, CoolixProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const swingh_t swingh,
                  const bool turbo, const bool light, const bool clean,
                  const int16_t sleep) {
  coolixStateReset(ac);
  coolixSetPower(ac, on);
  if (!on) {

      coolixSend(sctx, ac, 0);
      return;
  }
  coolixSetMode(ac, coolixConvertMode(mode));
  coolixSetTemp(ac, degrees);
  coolixSetFan(ac, coolixConvertFan(fan), false);

  coolixSend(sctx, ac, 0);
  if (swingv != kOffSwingV || swingh != kOffSwingH) {

    coolixSetSwing(ac);
    coolixSend(sctx, ac, 0);
  }
  if (turbo) {

    coolixSetTurbo(ac);
    coolixSend(sctx, ac, 0);
  }
  if (sleep >= 0) {

    coolixSetSleep(ac);
    coolixSend(sctx, ac, 0);
  }
  if (light) {

    coolixSetLed(ac);
    coolixSend(sctx, ac, 0);
  }
  if (clean) {

    coolixSetClean(ac);
    coolixSend(sctx, ac, 0);
  }
}
#endif

#if SEND_CORONA_AC

void corona(ir_send_ctx_t *sctx, CoronaProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const bool econo) {
  coronaAcStateReset(ac);
  coronaAcSetPower(ac, on);
  coronaAcSetMode(ac, coronaAcConvertMode(mode));
  coronaAcSetTemp(ac, degrees);
  coronaAcSetFan(ac, coronaAcConvertFan(fan));
  coronaAcSetSwingVToggle(ac, swingv != kOffSwingV);

  coronaAcSetEcono(ac, econo);

  coronaAcSend(sctx, ac, 0);
}
#endif

#if SEND_DAIKIN

void daikin(ir_send_ctx_t *sctx, DaikinESPProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const swingh_t swingh,
                  const bool quiet, const bool turbo, const bool econo,
                  const bool clean) {
  daikinESPstateReset(ac);
  daikinESPsetPower(ac, on);
  daikinESPsetMode(ac, daikinESPconvertMode(mode));
  daikinESPsetTemp(ac, degrees);
  daikinESPsetFan(ac, daikinESPconvertFan(fan));
  daikinESPsetSwingVertical(ac, (int8_t)swingv >= 0);
  daikinESPsetSwingHorizontal(ac, (int8_t)swingh >= 0);
  daikinESPsetQuiet(ac, quiet);

  daikinESPsetPowerful(ac, turbo);
  daikinESPsetEcono(ac, econo);
  daikinESPsetMold(ac, clean);

  daikinESPsend(sctx, ac, kDaikinDefaultRepeat);
}
#endif

#if SEND_DAIKIN128

void daikin128(ir_send_ctx_t *sctx, Daikin128Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv,
                  const bool quiet, const bool turbo, const bool light,
                  const bool econo, const int16_t sleep, const int16_t clock) {
  daikin128StateReset(ac);
  daikin128SetPowerToggle(ac, on);
  daikin128SetMode(ac, daikin128ConvertMode(mode));
  daikin128SetTemp(ac, degrees);
  daikin128SetFan(ac, daikin128ConvertFan(fan));
  daikin128SetSwingVertical(ac, (int8_t)swingv >= 0);
  daikin128SetQuiet(ac, quiet);
  daikin128SetLightToggle(ac, light ? kDaikin128BitWall : 0);
  daikin128SetPowerful(ac, turbo);
  daikin128SetEcono(ac, econo);
  daikin128SetSleep(ac, sleep > 0);
  if (clock >= 0) {
      daikin128SetClock(ac, clock);
  }
  daikin128Send(sctx, ac, kDaikin128DefaultRepeat);
}
#endif

#if SEND_DAIKIN152

void daikin152(ir_send_ctx_t *sctx, Daikin152Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv,
                  const bool quiet, const bool turbo, const bool econo) {
  daikin152StateReset(ac);
  daikin152SetPower(ac, on);
  daikin152SetMode(ac, daikin152ConvertMode(mode));
  daikin152SetTemp(ac, degrees);
  daikin152SetFan(ac, daikin152ConvertFan(fan));
  daikin152SetSwingV(ac, (int8_t)swingv >= 0);
  daikin152SetQuiet(ac, quiet);
  daikin152SetPowerful(ac, turbo);
  daikin152SetEcono(ac, econo);
  daikin152Send(sctx, ac, kDaikin152DefaultRepeat);
}
#endif

#if SEND_DAIKIN160

void daikin160(ir_send_ctx_t *sctx, Daikin160Protocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv) {
  daikin160StateReset(ac);
  daikin160SetPower(ac, on);
  daikin160SetMode(ac, daikin160ConvertMode(mode));
  daikin160SetTemp(ac, degrees);
  daikin160SetFan(ac, daikin160ConvertFan(fan));
  daikin160SetSwingVertical(ac, daikin160ConvertSwingV(swingv));
  daikin160Send(sctx, ac, kDaikin160DefaultRepeat);
}
#endif

#if SEND_DAIKIN176

void daikin176(ir_send_ctx_t *sctx, Daikin176Protocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingh_t swingh) {
  daikin176StateReset(ac);
  daikin176SetPower(ac, on);
  daikin176SetMode(ac, daikin176ConvertMode(mode));
  daikin176SetTemp(ac, degrees);
  daikin176SetFan(ac, daikin176ConvertFan(fan));
  daikin176SetSwingHorizontal(ac, daikin176ConvertSwingH(swingh));
  daikin176Send(sctx, ac, kDaikin176DefaultRepeat);
}
#endif

#if SEND_DAIKIN2

void daikin2(ir_send_ctx_t *sctx, Daikin2Protocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv, const swingh_t swingh,
                   const bool quiet, const bool turbo, const bool light,
                   const bool econo, const bool filter, const bool clean,
                   const bool beep, const int16_t sleep, const int16_t clock) {
  daikin2StateReset(ac);
  daikin2SetPower(ac, on);
  daikin2SetMode(ac, daikin2ConvertMode(mode));
  daikin2SetTemp(ac, degrees);
  daikin2SetFan(ac, daikin2ConvertFan(fan));
  daikin2SetSwingVertical(ac, daikin2ConvertSwingV(swingv));
  daikin2SetSwingHorizontal(ac, daikin2ConvertSwingH(swingh));
  daikin2SetQuiet(ac, quiet);
  daikin2SetLight(ac, light ? 1 : 3);
  daikin2SetPowerful(ac, turbo);
  daikin2SetEcono(ac, econo);
  daikin2SetPurify(ac, filter);
  daikin2SetMold(ac, clean);
  daikin2SetClean(ac, true);
  daikin2SetBeep(ac, beep ? 2 : 3);
  if (sleep > 0) {
      daikin2EnableSleepTimer(ac, sleep);
  }
  if (clock >= 0) {
      daikin2SetCurrentTime(ac, clock);
  }
  daikin2Send(sctx, ac, kDaikin2DefaultRepeat);
}
#endif

#if SEND_DAIKIN216

void daikin216(ir_send_ctx_t *sctx, Daikin216Protocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv, const swingh_t swingh,
                     const bool quiet, const bool turbo) {
  daikin216StateReset(ac);
  daikin216SetPower(ac, on);
  daikin216SetMode(ac, daikin216ConvertMode(mode));
  daikin216SetTemp(ac, degrees);
  daikin216SetFan(ac, daikin216ConvertFan(fan));
  daikin216SetSwingVertical(ac, (int8_t)swingv >= 0);
  daikin216SetSwingHorizontal(ac, (int8_t)swingh >= 0);
  daikin216SetQuiet(ac, quiet);
  daikin216SetPowerful(ac, turbo);
  daikin216Send(sctx, ac, kDaikin216DefaultRepeat);
}
#endif

#if SEND_DAIKIN64

void daikin64(ir_send_ctx_t *sctx, Daikin64Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv,
                  const bool quiet, const bool turbo,
                  const int16_t sleep, const int16_t clock) {
  daikin64StateReset(ac);
  daikin64SetPowerToggle(ac, on);
  daikin64SetMode(ac, daikin64ConvertMode(mode));
  daikin64SetTemp(ac, degrees);
  daikin64SetFan(ac, daikin64ConvertFan(fan));
  daikin64SetSwingVertical(ac, (int8_t)swingv >= 0);
  daikin64SetTurbo(ac, turbo);
  daikin64SetQuiet(ac, quiet);
  daikin64SetSleep(ac, sleep >= 0);
  if (clock >= 0) {
      daikin64SetClock(ac, clock);
  }
  daikin64Send(sctx, ac, kDaikin64DefaultRepeat);
}
#endif

#if SEND_DELONGHI_AC

void delonghiac(ir_send_ctx_t *sctx, DelonghiProtocol *ac,
                  const bool on, const opmode_t mode, const bool celsius,
                  const float degrees, const fanspeed_t fan,
                  const bool turbo, const int16_t sleep) {
  delonghiAcStateReset(ac);
  delonghiAcSetPower(ac, on);
  delonghiAcSetMode(ac, delonghiAcConvertMode(mode));
  delonghiAcSetTemp(ac, (uint8_t)degrees, !celsius, false);
  delonghiAcSetFan(ac, delonghiAcConvertFan(fan));
  delonghiAcSetBoost(ac, turbo);
  delonghiAcSetSleep(ac, sleep >= 0);
  delonghiAcSend(sctx, ac, 0);
}
#endif

#if SEND_ECOCLIM

void ecoclim(ir_send_ctx_t *sctx, EcoclimProtocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const int16_t sleep, const int16_t clock) {
  ecoclimAcStateReset(ac);
  ecoclimAcSetPower(ac, on);
  uint8_t new_mode;
  if (sleep >= 0) {
    new_mode = kEcoclimSleep;
  }
  else {
    new_mode = ecoclimAcConvertMode(mode);
  }
  ecoclimAcSetMode(ac, new_mode);
  ecoclimAcSetTemp(ac, degrees);
  ecoclimAcSetSensorTemp(ac, degrees);
  ecoclimAcSetFan(ac, ecoclimAcConvertFan(fan));

  if (clock >= 0) {
      ecoclimAcSetClock(ac, clock);
  }
  ecoclimAcSend(sctx, ac, 0);
}
#endif

#if SEND_ELECTRA_AC

void electra(ir_send_ctx_t *sctx, ElectraProtocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv,
                   const swingh_t swingh, const bool turbo,
                   const bool lighttoggle, const bool clean) {
  electraAcStateReset(ac);
  electraAcSetPower(ac, on);
  electraAcSetMode(ac, electraAcConvertMode(mode));
  electraAcSetTemp(ac, degrees);
  electraAcSetFan(ac, electraAcConvertFan(fan));
  electraAcSetSwingV(ac, swingv != kOffSwingV);
  electraAcSetSwingH(ac, swingh != kOffSwingH);

  electraAcSetTurbo(ac, turbo);
  electraAcSetLightToggle(ac, lighttoggle);

  electraAcSetClean(ac, clean);

  electraAcSend(sctx, ac, 0);
}
#endif

#if SEND_FUJITSU_AC

void fujitsu(ir_send_ctx_t *sctx, FujitsuProtocol *ac, const fujitsu_ac_remote_model_t model,
                   const bool on, const opmode_t mode,
                   const bool celsius,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv, const swingh_t swingh,
                   const bool quiet, const bool turbo, const bool econo,
                   const bool filter, const bool clean, const int16_t sleep) {
  fujitsuAcStateReset(ac);
  fujitsuAcSetModel(ac, model);
  if (on) {

    switch (fujitsuAcGetModel(ac)) {

      case ARREB1E:
        if (turbo) {
          fujitsuAcSetCmd(ac, kFujitsuAcCmdPowerful);

          fujitsuAcSend(sctx, ac, 0);
        }
        if (econo) {
          fujitsuAcSetCmd(ac, kFujitsuAcCmdEcono);

          fujitsuAcSend(sctx, ac, 0);
        }
        break;
      default:
        {};
    }

    fujitsuAcSetMode(ac, fujitsuAcConvertMode(mode));
    fujitsuAcSetTemp(ac, degrees, celsius);
    fujitsuAcSetFanSpeed(ac, fujitsuAcConvertFan(fan));
    uint8_t swing = kFujitsuAcSwingOff;
    if (swingv > kOffSwingV) {
        swing |= kFujitsuAcSwingVert;
    }
    if (swingh > kOffSwingH) {
        swing |= kFujitsuAcSwingHoriz;
    }
    fujitsuAcSetSwing(ac, swing);
    if (quiet) {
        fujitsuAcSetFanSpeed(ac, kFujitsuAcFanQuiet);
    }

    fujitsuAcSetFilter(ac, filter);
    fujitsuAcSetClean(ac, clean);

    fujitsuAcSetSleepTimer(ac, sleep > 0 ? sleep : 0);

    fujitsuAcOn(ac);
  } else {

    fujitsuAcOff(ac);
  }
  fujitsuAcSend(sctx, ac, 0);
}
#endif

#if SEND_GOODWEATHER

void goodweather(ir_send_ctx_t *sctx, GoodweatherProtocol *ac,
                       const bool on, const opmode_t mode,
                       const float degrees,
                       const fanspeed_t fan,
                       const swingv_t swingv,
                       const bool turbo, const bool light,
                       const int16_t sleep) {
  goodweatherAcStateReset(ac);
  goodweatherAcSetMode(ac, goodweatherAcConvertMode(mode));
  goodweatherAcSetTemp(ac, degrees);
  goodweatherAcSetFan(ac, goodweatherAcConvertFan(fan));
  goodweatherAcSetSwing(ac, swingv == kOffSwingV ? kGoodweatherSwingOff
                                                 : kGoodweatherSwingSlow);
  goodweatherAcSetTurbo(ac, turbo);
  goodweatherAcSetLight(ac, light);

  goodweatherAcSetSleep(ac, sleep >= 0);

  goodweatherAcSetPower(ac, on);
  goodweatherAcSend(sctx, ac, 0);
}
#endif

#if SEND_GREE

void gree(ir_send_ctx_t *sctx, GreeProtocol *ac, const gree_ac_remote_model_t model,
                const bool on, const opmode_t mode, const bool celsius,
                const float degrees, const fanspeed_t fan,
                const swingv_t swingv, const swingh_t swingh,
                const bool turbo, const bool econo, const bool light,
                const bool clean, const int16_t sleep) {
  greeAcStateReset(ac);
  greeAcSetModel(ac, model);
  greeAcSetPower(ac, on);
  greeAcSetMode(ac, greeAcConvertMode(mode));
  greeAcSetTemp(ac, degrees, !celsius);
  greeAcSetFan(ac, greeAcConvertFan(fan));
  greeAcSetSwingVertical(ac, swingv == kAutoSwingV,
                         greeAcConvertSwingV(swingv));
  greeAcSetSwingHorizontal(ac, greeAcConvertSwingH(swingh));
  greeAcSetLight(ac, light);
  greeAcSetTurbo(ac, turbo);
  greeAcSetEcono(ac, econo);
  greeAcSetXFan(ac, clean);
  greeAcSetSleep(ac, sleep >= 0);

  greeAcSend(sctx, ac, 0);
}
#endif

#if SEND_HAIER_AC

void haier(ir_send_ctx_t *sctx, HaierProtocol *ac,
                 const bool on, const opmode_t mode, const float degrees,
                 const fanspeed_t fan, const swingv_t swingv,
                 const bool filter, const int16_t sleep, const int16_t clock) {
  haierAcStateReset(ac);
  haierAcSetMode(ac, haierAcConvertMode(mode));
  haierAcSetTemp(ac, degrees);
  haierAcSetFan(ac, haierAcConvertFan(fan));
  haierAcSetSwingV(ac, haierAcConvertSwingV(swingv));

  haierAcSetHealth(ac, filter);

  haierAcSetSleep(ac, sleep >= 0);
  if (clock >= 0) {
      haierAcSetCurrTime(ac, clock);
  }
  if (on) {
    haierAcSetCommand(ac, kHaierAcCmdOn);
  }
  else {
    haierAcSetCommand(ac, kHaierAcCmdOff);
  }
  haierAcSend(sctx, ac, 0);
}
#endif

#if SEND_HAIER_AC160

void haier160(ir_send_ctx_t *sctx, HaierAc160Protocol *ac,
                    const bool on, const opmode_t mode,
                    const bool celsius, const float degrees,
                    const fanspeed_t fan,
                    const swingv_t swingv,
                    const bool turbo, const bool quiet, const bool filter,
                    const bool clean, const bool light, const bool prevlight,
                    const int16_t sleep) {
  haierAc160StateReset(ac);

  haierAc160SetMode(ac, haierAc160ConvertMode(mode));
  haierAc160SetUseFahrenheit(ac, !celsius);
  haierAc160SetTemp(ac, degrees, !celsius);
  haierAc160SetFan(ac, haierAc160ConvertFan(fan));
  haierAc160SetSwingV(ac, haierAc160ConvertSwingV(swingv));

  haierAc160SetQuiet(ac, quiet);
  haierAc160SetTurbo(ac, turbo);
  haierAc160SetHealth(ac, filter);
  haierAc160SetClean(ac, clean);

  haierAc160SetSleep(ac, sleep >= 0);
  haierAc160SetPower(ac, on);

  haierAc160SetLightToggle(ac, light ^ prevlight);
  haierAc160Send(sctx, ac, 0);
}
#endif

#if SEND_HAIER_AC176

void haier176(ir_send_ctx_t *sctx, HaierAc176Protocol *ac, const haier_ac176_remote_model_t model,
                    const bool on, const opmode_t mode,
                    const bool celsius, const float degrees,
                    const fanspeed_t fan,
                    const swingv_t swingv,
                    const swingh_t swingh,
                    const bool turbo, const bool quiet, const bool filter,
                    const int16_t sleep) {
  haierAc176StateReset(ac);
  haierAc176SetModel(ac, model);
  haierAc176SetMode(ac, haierAc176ConvertMode(mode));
  haierAc176SetUseFahrenheit(ac, !celsius);
  haierAc176SetTemp(ac, degrees, !celsius);
  haierAc176SetFan(ac, haierAc176ConvertFan(fan));
  haierAc176SetSwingV(ac, haierAc176ConvertSwingV(swingv));
  haierAc176SetSwingH(ac, haierAc176ConvertSwingH(swingh));
  haierAc176SetQuiet(ac, quiet);
  haierAc176SetTurbo(ac, turbo);

  haierAc176SetHealth(ac, filter);

  haierAc176SetSleep(ac, sleep >= 0);
  haierAc176SetPower(ac, on);
  haierAc176Send(sctx, ac, 0);
}
#endif

#if SEND_HAIER_AC_YRW02

void haierYrwo2(ir_send_ctx_t *sctx, HaierAc176Protocol *ac,
                      const bool on, const opmode_t mode,
                      const bool celsius, const float degrees,
                      const fanspeed_t fan,
                      const swingv_t swingv,
                      const swingh_t swingh,
                      const bool turbo, const bool quiet, const bool filter,
                      const int16_t sleep) {
  haierAcYrw02StateReset(ac);
  haierAc176SetMode(ac, haierAc176ConvertMode(mode));
  haierAc176SetUseFahrenheit(ac, !celsius);
  haierAc176SetTemp(ac, degrees, !celsius);
  haierAc176SetFan(ac, haierAc176ConvertFan(fan));
  haierAc176SetSwingV(ac, haierAc176ConvertSwingV(swingv));
  haierAc176SetSwingH(ac, haierAc176ConvertSwingH(swingh));
  haierAc176SetQuiet(ac, quiet);
  haierAc176SetTurbo(ac, turbo);

  haierAc176SetHealth(ac, filter);

  haierAc176SetSleep(ac, sleep >= 0);
  haierAc176SetPower(ac, on);
  haierAcYrw02Send(sctx, ac, 0);
}
#endif

#if SEND_HITACHI_AC

void hitachi(ir_send_ctx_t *sctx, HitachiProtocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv, const swingh_t swingh) {
  hitachiAcStateReset(ac);
  hitachiAcSetPower(ac, on);
  hitachiAcSetMode(ac, hitachiAcConvertMode(mode));
  hitachiAcSetTemp(ac, degrees);
  hitachiAcSetFan(ac, hitachiAcConvertFan(fan));
  hitachiAcSetSwingVertical(ac, swingv != kOffSwingV);
  hitachiAcSetSwingHorizontal(ac, swingh != kOffSwingH);

  hitachiAcSend(sctx, ac, 0);
}
#endif

#if SEND_HITACHI_AC1

void hitachi1(ir_send_ctx_t *sctx, Hitachi1Protocol *ac, const hitachi_ac1_remote_model_t model,
                    const bool on, const bool power_toggle,
                    const opmode_t mode,
                    const float degrees, const fanspeed_t fan,
                    const swingv_t swingv, const swingh_t swingh,
                    const bool swing_toggle, const int16_t sleep) {
  hitachiAc1StateReset(ac);
  hitachiAc1SetModel(ac, model);
  hitachiAc1SetPower(ac, on);
  hitachiAc1SetPowerToggle(ac, power_toggle);
  hitachiAc1SetMode(ac, hitachiAc1ConvertMode(mode));
  hitachiAc1SetTemp(ac, degrees);
  hitachiAc1SetFan(ac, hitachiAc1ConvertFan(fan), false);
  hitachiAc1SetSwingV(ac, swingv != kOffSwingV);
  hitachiAc1SetSwingH(ac, swingh != kOffSwingH);
  hitachiAc1SetSwingToggle(ac, swing_toggle);
  hitachiAc1SetSleep(ac, (sleep >= 0) ? kHitachiAc1Sleep2 : kHitachiAc1SleepOff);

  hitachiAc1Send(sctx, ac, 0);
}
#endif

#if SEND_HITACHI_AC264

void hitachi264(ir_send_ctx_t *sctx, HitachiAC264Protocol *ac,
                      const bool on, const opmode_t mode,
                      const float degrees, const fanspeed_t fan) {
  hitachiAc264StateReset((Hitachi424Protocol *)ac);

  hitachiAc424SetMode((Hitachi424Protocol *)ac, hitachiAc424ConvertMode(mode));
  hitachiAc424SetTemp((Hitachi424Protocol *)ac, degrees, false);
  hitachiAc264SetFan((Hitachi424Protocol *)ac, hitachiAc264ConvertFan(fan));
  hitachiAc424SetPower((Hitachi424Protocol *)ac, on);

  hitachiAc264Send(sctx, (Hitachi424Protocol *)ac, 0);
}
#endif

#if SEND_HITACHI_AC296

void hitachi296(ir_send_ctx_t *sctx, HitachiAC296Protocol *ac,
                      const bool on, const opmode_t mode,
                      const float degrees, const fanspeed_t fan) {
  hitachiAc296StateReset(ac);
  hitachiAc296SetMode(ac, hitachiAc296ConvertMode(mode));
  hitachiAc296SetTemp(ac, degrees);
  hitachiAc296SetFan(ac, hitachiAc296ConvertFan(fan));
  hitachiAc296SetPower(ac, on);

  hitachiAc296Send(sctx, ac, 0);
}
#endif

#if SEND_HITACHI_AC344

void hitachi344(ir_send_ctx_t *sctx, Hitachi424Protocol *ac,
                      const bool on, const opmode_t mode,
                      const float degrees, const fanspeed_t fan,
                      const swingv_t swingv,
                      const swingh_t swingh) {
  hitachiAc344StateReset(ac);
  hitachiAc424SetMode(ac, hitachiAc424ConvertMode(mode));
  hitachiAc424SetTemp(ac, degrees, false);
  hitachiAc424SetFan(ac, hitachiAc424ConvertFan(fan));
  hitachiAc344SetSwingH(ac, hitachiAc344ConvertSwingH(swingh));
  hitachiAc424SetPower(ac, on);

  hitachiAc344SetSwingV(ac, swingv != kOffSwingV);
  hitachiAc344Send(sctx, ac, 0);
}
#endif

#if SEND_HITACHI_AC424

void hitachi424(ir_send_ctx_t *sctx, Hitachi424Protocol *ac,
                      const bool on, const opmode_t mode,
                      const float degrees, const fanspeed_t fan,
                      const swingv_t swingv) {
  hitachiAc424StateReset(ac);
  hitachiAc424SetMode(ac, hitachiAc424ConvertMode(mode));
  hitachiAc424SetTemp(ac, degrees, false);
  hitachiAc424SetFan(ac, hitachiAc424ConvertFan(fan));
  hitachiAc424SetPower(ac, on);

  hitachiAc424SetSwingVToggle(ac, swingv != kOffSwingV);

  hitachiAc424Send(sctx, ac, 0);
}
#endif

#if SEND_KELON

void kelon(ir_send_ctx_t *sctx, KelonProtocol *ac, const bool togglePower,
                 const opmode_t mode, const int8_t dryGrade,
                 const float degrees, const fanspeed_t fan,
                 const bool toggleSwing, const bool superCool,
                 const int16_t sleep) {
  kelonAcStateReset(ac);
  kelonAcSetMode(ac, kelonAcConvertMode(mode));
  kelonAcSetFan(ac, kelonAcConvertFan(fan));
  kelonAcSetTemp(ac, (uint8_t)degrees);
  kelonAcSetSleep(ac, sleep >= 0);
  kelonAcSetSupercool(ac, superCool);
  kelonAcSetDryGrade(ac, dryGrade);

  kelonAcSetTogglePower(ac, togglePower);
  kelonAcSetToggleSwingVertical(ac, toggleSwing);

  kelonAcSend(sctx, ac, 0);
}
#endif

#if SEND_KELVINATOR

void kelvinator(ir_send_ctx_t *sctx, KelvinatorProtocol *ac,
                      const bool on, const opmode_t mode,
                      const float degrees, const fanspeed_t fan,
                      const swingv_t swingv,
                      const swingh_t swingh,
                      const bool quiet, const bool turbo, const bool light,
                      const bool filter, const bool clean) {
  kelvinatorAcStateReset(ac);
  kelvinatorAcSetPower(ac, on);
  kelvinatorAcSetMode(ac, kelvinatorAcConvertMode(mode));
  kelvinatorAcSetTemp(ac, degrees);
  kelvinatorAcSetFan(ac, (uint8_t)fan);
  kelvinatorAcSetSwingVertical(ac, swingv == kAutoSwingV,
                               kelvinatorAcConvertSwingV(swingv));
  kelvinatorAcSetSwingHorizontal(ac, (int8_t)swingh >= 0);
  kelvinatorAcSetQuiet(ac, quiet);
  kelvinatorAcSetTurbo(ac, turbo);
  kelvinatorAcSetLight(ac, light);
  kelvinatorAcSetIonFilter(ac, filter);
  kelvinatorAcSetXFan(ac, clean);

  kelvinatorAcSend(sctx, ac, 0);
}
#endif

#if SEND_LG

void lg(ir_send_ctx_t *sctx, LGProtocol *ac, const lg_ac_remote_model_t model,
              const bool on, const opmode_t mode,
              const float degrees, const fanspeed_t fan,
              const swingv_t swingv, const swingv_t swingv_prev,
              const swingh_t swingh, const bool light) {
  lgStateReset(ac);
  if ((int)model >= 0) {
      lgSetModel(ac, model);
  }
  lgSetPower(ac, on);
  lgSetMode(ac, lgConvertMode(mode));
  lgSetTemp(ac, degrees);
  lgSetFan(ac, lgConvertFan(fan));
  lgSetSwingV(ac, lgConvertSwingV(swingv_prev));
  lgUpdateSwingPrev(ac);
  lgSetSwingV(ac, lgConvertSwingV(swingv));
  const uint8_t pos = lgConvertVaneSwingV(swingv);
  for (uint8_t vane = 0; vane < kLgAcSwingVMaxVanes; vane++){
    lgSetVaneSwingV(ac, vane, pos);
  }

  if ((model == LG6711A20083V) &&((swingv == kOffSwingV) !=(swingv_prev == kOffSwingV))){
    lgSetSwingV(ac, kLgAcSwingVToggle);
  }
  lgSetSwingH(ac, swingh != kOffSwingH);

  lgSetLight(ac, light);

  lgSend(sctx, ac, kLgDefaultRepeat);
}
#endif

#if SEND_MIDEA

void midea(ir_send_ctx_t *sctx, MideaProtocol *ac,
                 const bool on, const opmode_t mode, const bool celsius,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv,
                 const bool quiet, const bool quiet_prev,
                 const bool turbo, const bool econo, const bool light,
                 const bool clean, const int16_t sleep) {
  mideaAcStateReset(ac);
  mideaAcSetPower(ac, on);
  mideaAcSetMode(ac, mideaAcConvertMode(mode));
  mideaAcSetUseCelsius(ac, celsius);
  mideaAcSetTemp(ac, degrees, celsius);
  mideaAcSetFan(ac, mideaAcConvertFan(fan));
  mideaAcSetSwingVToggle(ac, swingv != kOffSwingV);

  mideaAcSetQuietPrev(ac, quiet, quiet_prev);
  mideaAcSetTurboToggle(ac, turbo);
  mideaAcSetEconoToggle(ac, econo);
  mideaAcSetLightToggle(ac, light);

  mideaAcSetCleanToggle(ac, clean);

  mideaAcSetSleep(ac, sleep >= 0);

  mideaAcSend(sctx, ac, 0);
}
#endif

#if SEND_MIRAGE

void mirage(ir_send_ctx_t *sctx, MirageProtocol *ac, const state_t state) {
  mirageAcStateReset(ac);
  mirageAcFromCommon(ac, state);
  mirageAcSend(sctx, ac, 0);
}
#endif

#if SEND_MITSUBISHI_AC

void mitsubishi(ir_send_ctx_t *sctx, MitsubishiProtocol *ac,
                      const bool on, const opmode_t mode,
                      const float degrees,
                      const fanspeed_t fan, const swingv_t swingv,
                      const swingh_t swingh,
                      const bool quiet, const int16_t clock) {
  mitsubishiAcStateReset(ac);

  mitsubishiAcSetPower(ac, on);
  mitsubishiAcSetMode(ac, mitsubishiAcConvertMode(mode));
  mitsubishiAcSetTemp(ac, degrees);
  mitsubishiAcSetFan(ac, mitsubishiAcConvertFan(fan));
  mitsubishiAcSetVane(ac, mitsubishiAcConvertSwingV(swingv));
  mitsubishiAcSetVaneLeft(ac, mitsubishiAcConvertSwingV(swingv));
  mitsubishiAcSetWideVane(ac, mitsubishiAcConvertSwingH(swingh));
  if (quiet) {
      mitsubishiAcSetFan(ac, kMitsubishiAcFanSilent);
  }
  mitsubishiAcSetISave10C(ac, false);

  if (clock >= 0) {
      mitsubishiAcSetClock(ac, clock / 10);
  }
  mitsubishiAcSend(sctx, ac, 0);
}
#endif

#if SEND_MITSUBISHI112

void mitsubishi112(ir_send_ctx_t *sctx, Mitsubishi112Protocol *ac,
                         const bool on, const opmode_t mode,
                         const float degrees, const fanspeed_t fan,
                         const swingv_t swingv,
                         const swingh_t swingh,
                         const bool quiet) {
  mitsubishi112StateReset(ac);
  mitsubishi112SetPower(ac, on);
  mitsubishi112SetMode(ac, mitsubishi112ConvertMode(mode));
  mitsubishi112SetTemp(ac, degrees);
  mitsubishi112SetFan(ac, mitsubishi112ConvertFan(fan));
  mitsubishi112SetSwingV(ac, mitsubishi112ConvertSwingV(swingv));
  mitsubishi112SetSwingH(ac, mitsubishi112ConvertSwingH(swingh));
  mitsubishi112SetQuiet(ac, quiet);

  mitsubishi112Send(sctx, ac, 0);
}
#endif

#if SEND_MITSUBISHI136

void mitsubishi136(ir_send_ctx_t *sctx, Mitsubishi136Protocol *ac,
                         const bool on, const opmode_t mode,
                         const float degrees, const fanspeed_t fan,
                         const swingv_t swingv, const bool quiet) {
  mitsubishi136StateReset(ac);
  mitsubishi136SetPower(ac, on);
  mitsubishi136SetMode(ac, mitsubishi136ConvertMode(mode));
  mitsubishi136SetTemp(ac, degrees);
  mitsubishi136SetFan(ac, mitsubishi136ConvertFan(fan));
  mitsubishi136SetSwingV(ac, mitsubishi136ConvertSwingV(swingv));

  mitsubishi136SetQuiet(ac, quiet);

  mitsubishi136Send(sctx, ac, 0);
}
#endif

#if SEND_MITSUBISHIHEAVY

void mitsubishiHeavy88(ir_send_ctx_t *sctx, MitsubishiHeavy88Protocol *ac,
                             const bool on, const opmode_t mode,
                             const float degrees,
                             const fanspeed_t fan,
                             const swingv_t swingv,
                             const swingh_t swingh,
                             const bool turbo, const bool econo,
                             const bool clean) {
  mitsubishiHeavy88StateReset(ac);
  mitsubishiHeavy88SetPower(ac, on);
  mitsubishiHeavy88SetMode(ac, mitsubishiHeavy88ConvertMode(mode));
  mitsubishiHeavy88SetTemp(ac, degrees);
  mitsubishiHeavy88SetFan(ac, mitsubishiHeavy88ConvertFan(fan));
  mitsubishiHeavy88SetSwingVertical(ac, mitsubishiHeavy88ConvertSwingV(swingv));
  mitsubishiHeavy88SetSwingHorizontal(ac, mitsubishiHeavy88ConvertSwingH(swingh));

  mitsubishiHeavy88SetTurbo(ac, turbo);

  mitsubishiHeavy88SetEcono(ac, econo);

  mitsubishiHeavy88SetClean(ac, clean);

  mitsubishiHeavy88Send(sctx, ac, 0);
}

void mitsubishiHeavy152(ir_send_ctx_t *sctx, MitsubishiHeavy152Protocol *ac,
                              const bool on, const opmode_t mode,
                              const float degrees,
                              const fanspeed_t fan,
                              const swingv_t swingv,
                              const swingh_t swingh,
                              const bool quiet, const bool turbo,
                              const bool econo, const bool filter,
                              const bool clean, const int16_t sleep) {
  mitsubishiHeavy152StateReset(ac);
  mitsubishiHeavy152SetPower(ac, on);
  mitsubishiHeavy152SetMode(ac, mitsubishiHeavy152ConvertMode(mode));
  mitsubishiHeavy152SetTemp(ac, degrees);
  mitsubishiHeavy152SetFan(ac, mitsubishiHeavy152ConvertFan(fan));
  mitsubishiHeavy152SetSwingVertical(ac, mitsubishiHeavy152ConvertSwingV(swingv));
  mitsubishiHeavy152SetSwingHorizontal(ac, mitsubishiHeavy152ConvertSwingH(swingh));
  mitsubishiHeavy152SetSilent(ac, quiet);
  mitsubishiHeavy152SetTurbo(ac, turbo);

  mitsubishiHeavy152SetEcono(ac, econo);
  mitsubishiHeavy152SetClean(ac, clean);
  mitsubishiHeavy152SetFilter(ac, filter);

  mitsubishiHeavy152SetNight(ac, sleep >= 0);

  mitsubishiHeavy152Send(sctx, ac, 0);
}
#endif

#if SEND_NEOCLIMA

void neoclima(ir_send_ctx_t *sctx, NeoclimaProtocol *ac,
                    const bool on, const opmode_t mode,
                    const bool celsius, const float degrees,
                    const fanspeed_t fan,
                    const swingv_t swingv, const swingh_t swingh,
                    const bool turbo, const bool econo, const bool light,
                    const bool filter, const int16_t sleep) {
  neoclimaAcStateReset(ac);
  neoclimaAcSetMode(ac, neoclimaAcConvertMode(mode));
  neoclimaAcSetTemp(ac, degrees, celsius);
  neoclimaAcSetFan(ac, neoclimaAcConvertFan(fan));
  neoclimaAcSetSwingV(ac, swingv != kOffSwingV);
  neoclimaAcSetSwingH(ac, swingh != kOffSwingH);

  neoclimaAcSetTurbo(ac, turbo);
  neoclimaAcSetLight(ac, light);
  neoclimaAcSetEcono(ac, econo);
  neoclimaAcSetIon(ac, filter);

  neoclimaAcSetSleep(ac, sleep >= 0);

  neoclimaAcSetPower(ac, on);
  neoclimaAcSend(sctx, ac, 0);
}
#endif

#if SEND_PANASONIC_AC

void panasonic(ir_send_ctx_t *sctx, PanasonicProtocol *ac, const panasonic_ac_remote_model_t model,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv, const swingh_t swingh,
                     const bool quiet, const bool turbo, const bool filter,
                     const int16_t clock) {
  panasonicAcStateReset(ac);
  panasonicAcSetModel(ac, model);
  panasonicAcSetPower(ac, on);
  panasonicAcSetMode(ac, panasonicAcConvertMode(mode));
  panasonicAcSetTemp(ac, degrees, false);
  panasonicAcSetFan(ac, panasonicAcConvertFan(fan));
  panasonicAcSetSwingVertical(ac, panasonicAcConvertSwingV(swingv));
  panasonicAcSetSwingHorizontal(ac, panasonicAcConvertSwingH(swingh));
  panasonicAcSetQuiet(ac, quiet);
  panasonicAcSetPowerful(ac, turbo);
  panasonicAcSetIon(ac, filter);

  if (clock >= 0) {
      panasonicAcSetClock(ac, clock);
  }
  panasonicAcSend(sctx, ac, 0);
}
#endif

#if SEND_PANASONIC_AC32

void panasonic32(ir_send_ctx_t *sctx, PanasonicAc32Protocol *ac,
                       const bool on, const opmode_t mode,
                       const float degrees, const fanspeed_t fan,
                       const swingv_t swingv,
                       const swingh_t swingh) {
  panasonicAc32StateReset(ac);
  panasonicAc32SetPowerToggle(ac, on);
  panasonicAc32SetMode(ac, panasonicAc32ConvertMode(mode));
  panasonicAc32SetTemp(ac, degrees);
  panasonicAc32SetFan(ac, panasonicAc32ConvertFan(fan));
  panasonicAc32SetSwingVertical(ac, panasonicAc32ConvertSwingV(swingv));
  panasonicAc32SetSwingHorizontal(ac, swingh != kOffSwingH);

  panasonicAc32Send(sctx, ac, 0);
}
#endif

#if SEND_SAMSUNG_AC

void samsung(SamsungProtocol *ac, ir_send_ctx_t *sctx,
                   const bool on, const opmode_t mode,
                   const float degrees,
                   const fanspeed_t fan,
                   const swingv_t swingv, const swingh_t swingh,
                   const bool quiet, const bool turbo, const bool econo,
                   const bool light,
                   const bool filter, const bool clean,
                   const bool beep, const int16_t sleep,
                   const bool prevpower, const int16_t prevsleep,
                   const bool forceextended) {
  samsungStateReset(ac, forceextended || (sleep != prevsleep), prevpower);
  samsungSetPower(ac, on);
  samsungSetMode(ac, samsungConvertMode(mode));
  samsungSetTemp(ac, degrees);
  samsungSetFan(ac, samsungConvertFan(fan));
  samsungSetSwing(ac, swingv != kOffSwingV);
  samsungSetSwingH(ac, swingh != kOffSwingH);
  samsungSetQuiet(ac, quiet);
  samsungSetPowerful(ac, turbo);
  samsungSetDisplay(ac, light);
  samsungSetEcono(ac, econo);
  samsungSetIon(ac, filter);
  samsungSetClean(ac, clean);
  samsungSetBeep(ac, beep);
  samsungSetSleepTimer(ac, (sleep <= 0) ? 0 : sleep);

  samsungSetMode(ac, samsungConvertMode(mode));
  samsungSend(ac, sctx, kSamsungAcDefaultRepeat);
}
#endif

#if SEND_SANYO_AC

void sanyo(ir_send_ctx_t *sctx, SanyoProtocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv, const bool beep,
                 const int16_t sleep) {
  sanyoAcStateReset(ac);
  sanyoAcSetPower(ac, on);
  sanyoAcSetMode(ac, sanyoAcConvertMode(mode));
  sanyoAcSetTemp(ac, degrees);
  sanyoAcSetFan(ac, sanyoAcConvertFan(fan));
  sanyoAcSetSwingV(ac, sanyoAcConvertSwingV(swingv));

  sanyoAcSetBeep(ac, beep);
  sanyoAcSetSleep(ac, sleep >= 0);

  sanyoAcSetSensor(ac, true);
  sanyoAcSetSensorTemp(ac, degrees);
  sanyoAcSend(sctx, ac, 0);
}
#endif

#if SEND_SANYO_AC88

void sanyo88(ir_send_ctx_t *sctx, SanyoAc88Protocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv, const bool turbo,
                   const bool filter, const int16_t sleep,
                   const int16_t clock) {
  sanyoAc88StateReset(ac);
  sanyoAc88SetPower(ac, on);
  sanyoAc88SetMode(ac, sanyoAc88ConvertMode(mode));
  sanyoAc88SetTemp(ac, degrees);
  sanyoAc88SetFan(ac, sanyoAc88ConvertFan(fan));
  sanyoAc88SetSwingV(ac, swingv != kOffSwingV);

  sanyoAc88SetTurbo(ac, turbo);

  sanyoAc88SetFilter(ac, filter);

  sanyoAc88SetSleep(ac, sleep >= 0);
  if (clock >= 0) {
      sanyoAc88SetClock(ac, clock);
  }
  sanyoAc88Send(sctx, ac, 0);
}
#endif

#if SEND_SHARP_AC

void sharp(ir_send_ctx_t *sctx, SharpProtocol *ac, const sharp_ac_remote_model_t model,
                 const bool on, const bool prev_power,
                 const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv,
                 const swingv_t swingv_prev, const bool turbo,
                 const bool light, const bool filter, const bool clean) {
  sharpAcStateReset(ac);
  sharpAcSetModel(ac, model);
  sharpAcSetMode(ac, sharpAcConvertMode(mode), false);
  sharpAcSetTemp(ac, degrees, false);
  sharpAcSetFan(ac, sharpAcConvertFan(fan, model), false);
  if (swingv != swingv_prev) {
      sharpAcSetSwingV(ac, sharpAcConvertSwingV(swingv), false);
  }
  sharpAcSetIon(ac, filter);

  sharpAcSetLightToggle(ac, light);

  sharpAcSetMode(ac, sharpAcConvertMode(mode), false);

  if (clean) {

    sharpAcSetPower(ac, false, prev_power);
    sharpAcSend(sctx, ac, 0);
  }
  sharpAcSetClean(ac, clean);
  sharpAcSetPower(ac, on, prev_power);
  if (turbo) {
    sharpAcSend(sctx, ac, 0);

    sharpAcSetTurbo(ac, true);
  }
  sharpAcSend(sctx, ac, 0);
}
#endif

#if SEND_TCL112AC

void tcl112(ir_send_ctx_t *sctx, Tcl112Protocol *ac, const tcl_ac_remote_model_t model,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const swingh_t swingh,
                  const bool quiet, const bool turbo, const bool light,
                  const bool econo, const bool filter) {
  tcl112AcStateReset(ac);
  tcl112AcSetModel(ac, model);
  tcl112AcSetPower(ac, on);
  tcl112AcSetMode(ac, tcl112AcConvertMode(mode));
  tcl112AcSetTemp(ac, degrees);
  tcl112AcSetFan(ac, tcl112AcConvertFan(fan));
  tcl112AcSetSwingVertical(ac, tcl112AcConvertSwingV(swingv));
  tcl112AcSetSwingHorizontal(ac, swingh != kOffSwingH);
  tcl112AcSetQuiet(ac, quiet);
  tcl112AcSetTurbo(ac, turbo);
  tcl112AcSetLight(ac, light);
  tcl112AcSetEcono(ac, econo);
  tcl112AcSetHealth(ac, filter);

  tcl112AcSend(sctx, ac, 0);
}
#endif

#if SEND_TECHNIBEL_AC

void technibel(ir_send_ctx_t *sctx, TechnibelProtocol *ac,
                const bool on, const opmode_t mode, const bool celsius,
                const float degrees, const fanspeed_t fan,
                const swingv_t swingv, const int16_t sleep) {
  technibelAcStateReset(ac);
  technibelAcSetPower(ac, on);
  technibelAcSetMode(ac, technibelAcConvertMode(mode));
  technibelAcSetTemp(ac, degrees, !celsius);
  technibelAcSetFan(ac, technibelAcConvertFan(fan));
  technibelAcSetSwing(ac, swingv != kOffSwingV);

  technibelAcSetSleep(ac, sleep >= 0);

  technibelAcSend(sctx, ac, 0);
}
#endif

#if SEND_TECO

void teco(ir_send_ctx_t *sctx, TecoProtocol *ac,
                const bool on, const opmode_t mode, const float degrees,
                const fanspeed_t fan, const swingv_t swingv,
                const bool light, const int16_t sleep) {
  tecoAcStateReset(ac);
  tecoAcSetPower(ac, on);
  tecoAcSetMode(ac, tecoAcConvertMode(mode));
  tecoAcSetTemp(ac, degrees);
  tecoAcSetFan(ac, tecoAcConvertFan(fan));
  tecoAcSetSwing(ac, swingv != kOffSwingV);

  tecoAcSetLight(ac, light);

  tecoAcSetSleep(ac, sleep >= 0);

  tecoAcSend(sctx, ac, 0);
}
#endif

#if SEND_TOSHIBA_AC

void toshiba(ir_send_ctx_t *sctx, ToshibaProtocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv,
                   const bool turbo, const bool econo, const bool filter) {
  toshibaAcStateReset(ac);
  toshibaAcSetMode(ac, toshibaAcConvertMode(mode));
  toshibaAcSetTemp(ac, degrees);
  toshibaAcSetFan(ac, toshibaAcConvertFan(fan));
  toshibaAcSetSwing(ac, (swingv == kOffSwingV) ? kToshibaAcSwingOff
                                               : kToshibaAcSwingOn);

  toshibaAcSetTurbo(ac, turbo);
  toshibaAcSetEcono(ac, econo);

  toshibaAcSetFilter(ac, filter);

  toshibaAcSetPower(ac, on);
  toshibaAcSend(sctx, ac, 0);
}
#endif

#if SEND_TROTEC

void trotec(ir_send_ctx_t *sctx, TrotecProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const int16_t sleep) {
  trotecStateReset(ac);
  trotecSetPower(ac, on);
  trotecSetMode(ac, trotecConvertMode(mode));
  trotecSetTemp(ac, degrees);
  trotecSetSpeed(ac, trotecConvertFan(fan));

  trotecSetSleep(ac, sleep >= 0);

  trotecSend(sctx, ac, 0);
}
#endif

#if SEND_TROTEC_3550

void trotec3550(ir_send_ctx_t *sctx, Trotec3550Protocol *ac,
                      const bool on, const opmode_t mode,
                      const bool celsius, const float degrees,
                      const fanspeed_t fan,
                      const swingv_t swingv) {
  trotec3550StateReset(ac);
  trotec3550SetPower(ac, on);
  trotec3550SetMode(ac, trotec3550ConvertMode(mode));
  trotec3550SetTemp(ac, degrees, celsius);
  trotec3550SetFan(ac, trotec3550ConvertFan(fan));
  trotec3550SetSwingV(ac, swingv != kOffSwingV);

  trotec3550Send(sctx, ac, 0);
}
#endif

#if SEND_TRUMA

void truma(ir_send_ctx_t *sctx, TrumaProtocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const bool quiet) {
  trumaAcStateReset(ac);
  trumaAcSetPower(ac, on);
  trumaAcSetMode(ac, trumaAcConvertMode(mode));
  trumaAcSetTemp(ac, degrees);
  trumaAcSetFan(ac, trumaAcConvertFan(fan));
  trumaAcSetQuiet(ac, quiet);

  trumaAcSend(sctx, ac, 0);
}
#endif

#if SEND_VESTEL_AC

void vestel(ir_send_ctx_t *sctx, VestelProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees,
                  const fanspeed_t fan, const swingv_t swingv,
                  const bool turbo, const bool filter, const int16_t sleep,
                  const int16_t clock, const bool sendNormal) {
  vestelAcStateReset(ac);
  vestelAcSetPower(ac, on);
  vestelAcSetMode(ac, vestelAcConvertMode(mode));
  vestelAcSetTemp(ac, degrees);
  vestelAcSetFan(ac, vestelAcConvertFan(fan));
  vestelAcSetSwing(ac, swingv != kOffSwingV);

  vestelAcSetTurbo(ac, turbo);

  vestelAcSetIon(ac, filter);

  vestelAcSetSleep(ac, sleep >= 0);
  if (sendNormal) {
      vestelAcSend(sctx, ac, 0);
  }
  if (clock >= 0) {
    vestelAcSetTime(ac, clock);
    vestelAcSend(sctx, ac, 0);
  }
}
#endif

#if SEND_VOLTAS

void voltas(ir_send_ctx_t *sctx, VoltasProtocol *ac,
                  const voltas_ac_remote_model_t model,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const swingh_t swingh,
                  const bool turbo, const bool econo, const bool light,
                  const int16_t sleep) {
  voltasStateReset(ac);
  voltasSetModel(ac, model);
  voltasSetPower(ac, on);
  voltasSetMode(ac, voltasConvertMode(mode));
  voltasSetTemp(ac, degrees);
  voltasSetFan(ac, voltasConvertFan(fan));
  voltasSetSwingV(ac, swingv != kOffSwingV);
  voltasSetSwingH(ac, swingh != kOffSwingH);

  voltasSetTurbo(ac, turbo);
  voltasSetEcono(ac, econo);
  voltasSetLight(ac, light);

  voltasSetSleep(ac, sleep >= 0);

  voltasSend(sctx, ac, 0);
}
#endif

#if SEND_WHIRLPOOL_AC

void whirlpool(ir_send_ctx_t *sctx, WhirlpoolProtocol *ac, const whirlpool_ac_remote_model_t model,
                     const bool on, const opmode_t mode,
                     const float degrees,
                     const fanspeed_t fan, const swingv_t swingv,
                     const bool turbo, const bool light,
                     const int16_t sleep, const int16_t clock) {
  whirlpoolAcStateReset(ac);
  whirlpoolAcSetModel(ac, model);
  whirlpoolAcSetMode(ac, whirlpoolAcConvertMode(mode));
  whirlpoolAcSetTemp(ac, degrees);
  whirlpoolAcSetFan(ac, whirlpoolAcConvertFan(fan));
  whirlpoolAcSetSwing(ac, swingv != kOffSwingV);

  whirlpoolAcSetSuper(ac, turbo);
  whirlpoolAcSetLight(ac, light);

  whirlpoolAcSetSleep(ac, sleep >= 0);
  if (clock >= 0) {
      whirlpoolAcSetClock(ac, clock);
  }
  whirlpoolAcSetPowerToggle(ac, on);
  whirlpoolAcSend(sctx, ac, 0, false);
}
#endif

#if SEND_TRANSCOLD

void transcold(ir_send_ctx_t *sctx, TranscoldProtocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv,
                     const swingh_t swingh)  {
  transcoldAcStateReset(ac);
  transcoldAcSetPower(ac, on);
  if (!on) {

      transcoldAcSend(sctx, ac, 0);
      return;
  }
  transcoldAcSetMode(ac, transcoldAcConvertMode(mode));
  transcoldAcSetTemp(ac, degrees);
  transcoldAcSetFan(ac, transcoldAcConvertFan(fan), false);

  if (swingv != kOffSwingV || swingh != kOffSwingH) {

    transcoldAcSetSwing(ac);
    transcoldAcSend(sctx, ac, 0);
  }

  transcoldAcSend(sctx, ac, 0);
}
#endif

#if SEND_RHOSS

void rhoss(ir_send_ctx_t *sctx, RhossProtocol *ac,
                const bool on, const opmode_t mode, const float degrees,
                const fanspeed_t fan, const swingv_t swing) {
  rhossAcStateReset(ac);
  rhossAcSetPower(ac, on);
  rhossAcSetMode(ac, rhossAcConvertMode(mode));
  rhossAcSetSwing(ac, swing != kOffSwingV);
  rhossAcSetTemp(ac, degrees);
  rhossAcSetFan(ac, rhossAcConvertFan(fan));

  rhossAcSend(sctx, ac, 0);
}
#endif

state_t cleanState(const state_t state) {
  state_t result = (state_t)state;

  if (state.mode == kOffOpMode) {
      result.power = false;
  }
  return result;
}

state_t handleToggles(const state_t desired,
                                   const state_t *prev) {
  state_t result = desired;

  if (prev != NULL && desired.protocol == prev->protocol &&
      desired.model == prev->model) {

    switch (desired.protocol) {
      case COOLIX:
      case TRANSCOLD:
        if ((desired.swingv == kOffSwingV) ^
            (prev->swingv == kOffSwingV)) {
          result.swingv = kAutoSwingV;
        }
        else {
          result.swingv = kOffSwingV;
        }
        result.turbo = desired.turbo ^ prev->turbo;
        result.light = desired.light ^ prev->light;
        result.clean = desired.clean ^ prev->clean;
        result.sleep = ((desired.sleep >= 0) ^ (prev->sleep >= 0)) ? 0 : -1;
        break;
      case DAIKIN128:
        result.power = desired.power ^ prev->power;
        result.light = desired.light ^ prev->light;
        break;
      case ELECTRA_AC:
        result.light = desired.light ^ prev->light;
        break;
      case FUJITSU_AC:
        result.turbo = desired.turbo ^ prev->turbo;
        result.econo = desired.econo ^ prev->econo;
        break;
      case MIDEA:
        result.turbo = desired.turbo ^ prev->turbo;
        result.econo = desired.econo ^ prev->econo;
        result.light = desired.light ^ prev->light;
        result.clean = desired.clean ^ prev->clean;
        __attribute__((fallthrough));
      case CORONA_AC:
      case HITACHI_AC344:
      case HITACHI_AC424:
        if ((desired.swingv == kOffSwingV) ^
            (prev->swingv == kOffSwingV)) {
          result.swingv = kAutoSwingV;
        }
        else {
          result.swingv = kOffSwingV;
        }
        break;
      case SHARP_AC:
        result.light = desired.light ^ prev->light;
        if ((desired.swingv == kOffSwingV) ^
            (prev->swingv == kOffSwingV)) {
          result.swingv = kAutoSwingV;
        }
        else {
          result.swingv = kOffSwingV;
        }
        break;
      case KELON:
        if ((desired.swingv == kOffSwingV) ^
            (prev->swingv == kOffSwingV)) {
          result.swingv = kAutoSwingV;
        }
        else {
          result.swingv = kOffSwingV;
        }
        __attribute__((fallthrough));
      case AIRWELL:
      case DAIKIN64:
      case PANASONIC_AC32:
      case WHIRLPOOL_AC:
        result.power = desired.power ^ prev->power;
        break;
      case MIRAGE:
        if (desired.model == KKG29AC1) {
          result.light = desired.light ^ prev->light;
        }
        result.clean = desired.clean ^ prev->clean;
        break;
      case PANASONIC_AC:

        if (desired.model == kPanasonicCkp) {
          result.power = desired.power ^ prev->power;
        }
        break;
      case SAMSUNG_AC:
        result.beep = desired.beep ^ prev->beep;
        result.clean = desired.clean ^ prev->clean;
        break;
      default:
        {};
    }
  }
  return result;
}

bool sendAcFromValues(ir_send_ctx_t *sctx, ir_ac_protocol_t *ac, const decode_type_t vendor, const int16_t model,
                  const bool power, const opmode_t mode,
                  const float degrees, const bool celsius,
                  const fanspeed_t fan,
                  const swingv_t swingv, const swingh_t swingh,
                  const bool quiet, const bool turbo, const bool econo,
                  const bool light, const bool filter, const bool clean,
                  const bool beep, const int16_t sleep, const int16_t clock) {
  state_t to_send;
  initState(&to_send, vendor, model, power, mode, degrees, celsius, fan, swingv,
            swingh, quiet, turbo, econo, light, filter, clean, beep, sleep,
            clock);
  return sendAcFromState(sctx, ac, to_send, &to_send);
}

bool sendAcFromState(ir_send_ctx_t *sctx, ir_ac_protocol_t *ac, const state_t desired, const state_t *prev) {

  float degC __attribute__((unused)) = desired.celsius ? desired.degrees : fahrenheitToCelsius(desired.degrees);

  state_t send = handleToggles(cleanState(desired), prev);

#if (SEND_HITACHI_AC1 || SEND_SAMSUNG_AC || SEND_SHARP_AC)
  const bool prev_power = (prev != NULL) ? prev->power : !send.power;
  const int16_t prev_sleep = (prev != NULL) ? prev->sleep : -1;
#endif
#if (SEND_LG || SEND_SHARP_AC)
  const swingv_t prev_swingv = (prev != NULL) ? prev->swingv: kOffSwingV;
#endif
#if (SEND_HAIER_AC160)
  const bool prev_light = (prev != NULL) ? prev->light : !send.light;
#endif
#if SEND_MIDEA
  const bool prev_quiet = (prev != NULL) ? prev->quiet : !send.quiet;
#endif

  switch (send.protocol) {
#if SEND_AIRTON
    case AIRTON:
      airton(sctx, &ac->airton, send.power, send.mode, degC, send.fanspeed,
             send.swingv, send.turbo, send.light, send.econo, send.filter,
             send.sleep);
      break;
#endif
#if SEND_AIRWELL
    case AIRWELL:
      airwell(sctx, &ac->airwell, send.power, send.mode, degC, send.fanspeed);
      break;
#endif
#if SEND_AMCOR
    case AMCOR:
      amcor(sctx, &ac->amcor, send.power, send.mode, degC, send.fanspeed);
      break;
#endif
#if SEND_ARGO
    case ARGO:
      argo(sctx, &ac->argo, send.power, send.mode, degC, send.fanspeed, send.swingv,
           send.turbo, send.sleep);
      break;
#endif
#if SEND_BOSCH144
    case BOSCH144:
      bosch144(sctx, &ac->bosch144, send.power, send.mode, degC, send.fanspeed, send.quiet);
      break;
#endif
#if SEND_CARRIER_AC64
    case CARRIER_AC64:
      carrier64(sctx, &ac->carrier, send.power, send.mode, degC, send.fanspeed, send.swingv,
                send.sleep);
      break;
#endif
#if SEND_COOLIX
    case COOLIX:
      coolix(sctx, &ac->coolix, send.power, send.mode, degC, send.fanspeed, send.swingv,
             send.swingh, send.turbo, send.light, send.clean, send.sleep);
      break;
#endif
#if SEND_CORONA_AC
    case CORONA_AC:
      corona(sctx, &ac->corona, send.power, send.mode, degC, send.fanspeed, send.swingv,
             send.econo);
      break;
#endif
#if SEND_DAIKIN
    case DAIKIN:
      daikin(sctx, &ac->daikin, send.power, send.mode, degC, send.fanspeed, send.swingv,
             send.swingh, send.quiet, send.turbo, send.econo, send.clean);
      break;
#endif
#if SEND_DAIKIN128
    case DAIKIN128:
      daikin128(sctx, &ac->daikin128, send.power, send.mode, degC, send.fanspeed, send.swingv,
                send.quiet, send.turbo, send.light, send.econo, send.sleep,
                send.clock);
      break;
#endif
#if SEND_DAIKIN152
    case DAIKIN152:
      daikin152(sctx, &ac->daikin152, send.power, send.mode, degC, send.fanspeed, send.swingv,
                send.quiet, send.turbo, send.econo);
      break;
#endif
#if SEND_DAIKIN160
    case DAIKIN160:
      daikin160(sctx, &ac->daikin160, send.power, send.mode, degC, send.fanspeed, send.swingv);
      break;
#endif
#if SEND_DAIKIN176
    case DAIKIN176:
      daikin176(sctx, &ac->daikin176, send.power, send.mode, degC, send.fanspeed, send.swingh);
      break;
#endif
#if SEND_DAIKIN2
    case DAIKIN2:
      daikin2(sctx, &ac->daikin2, send.power, send.mode, degC, send.fanspeed, send.swingv,
              send.swingh, send.quiet, send.turbo, send.light, send.econo,
              send.filter, send.clean, send.beep, send.sleep, send.clock);
      break;
#endif
#if SEND_DAIKIN216
    case DAIKIN216:
      daikin216(sctx, &ac->daikin216, send.power, send.mode, degC, send.fanspeed, send.swingv,
                send.swingh, send.quiet, send.turbo);
      break;
#endif
#if SEND_DAIKIN64
    case DAIKIN64:
      daikin64(sctx, &ac->daikin64, send.power, send.mode, degC, send.fanspeed, send.swingv,
               send.quiet, send.turbo, send.sleep, send.clock);
      break;
#endif
#if SEND_DELONGHI_AC
    case DELONGHI_AC:
      delonghiac(sctx, &ac->delonghi, send.power, send.mode, send.celsius, degC, send.fanspeed,
                 send.turbo, send.sleep);
      break;
#endif
#if SEND_ECOCLIM
    case ECOCLIM:
      ecoclim(sctx, &ac->ecoclim, send.power, send.mode, degC, send.fanspeed, send.sleep, send.clock);
      break;
#endif
#if SEND_ELECTRA_AC
    case ELECTRA_AC:
      electra(sctx, &ac->electra, send.power, send.mode, degC, send.fanspeed, send.swingv,
              send.swingh, send.turbo, send.light, send.clean);
      break;
#endif
#if SEND_FUJITSU_AC
    case FUJITSU_AC:
      fujitsu(sctx, &ac->fujitsu, (fujitsu_ac_remote_model_t)send.model, send.power, send.mode,
              send.celsius, send.degrees, send.fanspeed,
              send.swingv, send.swingh, send.quiet,
              send.turbo, send.econo, send.filter, send.clean, send.sleep);
      break;
#endif
#if SEND_GOODWEATHER
    case GOODWEATHER:
      goodweather(sctx, &ac->goodweather, send.power, send.mode, degC, send.fanspeed, send.swingv,
                  send.turbo, send.light, send.sleep);
      break;
#endif
#if SEND_GREE
    case GREE:
      gree(sctx, &ac->gree, (gree_ac_remote_model_t)send.model, send.power, send.mode,
           send.celsius, send.degrees, send.fanspeed, send.swingv, send.swingh,
           send.turbo, send.econo, send.light, send.clean, send.sleep);
      break;
#endif
#if SEND_HAIER_AC
    case HAIER_AC:
      haier(sctx, &ac->haier, send.power, send.mode, degC, send.fanspeed, send.swingv,
            send.filter, send.sleep, send.clock);
      break;
#endif
#if SEND_HAIER_AC160
    case HAIER_AC160:
      haier160(sctx, &ac->haier160, send.power, send.mode, send.celsius, send.degrees,
               send.fanspeed, send.swingv, send.turbo, send.quiet, send.filter,
               send.clean, send.light, prev_light, send.sleep);
      break;
#endif
#if SEND_HAIER_AC176
    case HAIER_AC176:
      haier176(sctx, &ac->haier176, (haier_ac176_remote_model_t)send.model, send.power,
               send.mode, send.celsius, send.degrees, send.fanspeed,
               send.swingv, send.swingh, send.turbo, send.quiet, send.filter,
               send.sleep);
      break;
#endif
#if SEND_HAIER_AC_YRW02
    case HAIER_AC_YRW02:
      haierYrwo2(sctx, &ac->haier176, send.power, send.mode, send.celsius, send.degrees,
                 send.fanspeed, send.swingv, send.swingh, send.turbo,
                 send.quiet, send.filter, send.sleep);
      break;
#endif
#if SEND_HITACHI_AC
    case HITACHI_AC:
      hitachi(sctx, &ac->hitachi, send.power, send.mode, degC, send.fanspeed, send.swingv,
              send.swingh);
      break;
#endif
#if SEND_HITACHI_AC1
    case HITACHI_AC1:
    {
      bool power_toggle = false;
      bool swing_toggle = false;
      if (prev != NULL) {
        power_toggle = (send.power != prev->power);
        swing_toggle = (send.swingv != prev->swingv) ||
                       (send.swingh != prev->swingh);
      }
      hitachi1(sctx, &ac->hitachi1, (hitachi_ac1_remote_model_t)send.model, send.power,
               power_toggle, send.mode, degC, send.fanspeed, send.swingv,
               send.swingh, swing_toggle, send.sleep);
      break;
    }
#endif
#if SEND_HITACHI_AC264
    case HITACHI_AC264:
      hitachi264(sctx, &ac->hitachi264, send.power, send.mode, degC, send.fanspeed);
      break;
#endif
#if SEND_HITACHI_AC296
    case HITACHI_AC296:
      hitachi296(sctx, &ac->hitachi296, send.power, send.mode, degC, send.fanspeed);
      break;
#endif
#if SEND_HITACHI_AC344
    case HITACHI_AC344:
      hitachi344(sctx, &ac->hitachi424, send.power, send.mode, degC, send.fanspeed,
                 send.swingv, send.swingh);
      break;
#endif
#if SEND_HITACHI_AC424
    case HITACHI_AC424:
      hitachi424(sctx, &ac->hitachi424, send.power, send.mode, degC, send.fanspeed, send.swingv);
      break;
#endif
#if SEND_KELON
    case KELON:
      kelon(sctx, &ac->kelon, send.power, send.mode, 0, send.degrees, send.fanspeed,
            send.swingv != kOffSwingV, send.turbo, send.sleep);
      break;
#endif
#if SEND_KELVINATOR
    case KELVINATOR:
      kelvinator(sctx, &ac->kelvinator, send.power, send.mode, degC, send.fanspeed, send.swingv,
                 send.swingh, send.quiet, send.turbo, send.light, send.filter,
                 send.clean);
      break;
#endif
#if SEND_LG
    case LG:
    case LG2:
    {
      lg_ac_remote_model_t lg_model = (lg_ac_remote_model_t)send.model;

      if (send.model < 0) {
        lg_model = (send.protocol == LG2) ? AKB75215403 : GE6711AR2853M;
      }
      lg(sctx, &ac->lg, lg_model, send.power, send.mode,
         send.degrees, send.fanspeed, send.swingv, prev_swingv, send.swingh,
         send.light);
      break;
    }
#endif
#if SEND_MIDEA
    case MIDEA:
      midea(sctx, &ac->midea, send.power, send.mode, send.celsius, send.degrees,
            send.fanspeed, send.swingv, send.quiet, prev_quiet, send.turbo,
            send.econo, send.light, send.clean, send.sleep);
      break;
#endif
#if SEND_MIRAGE
    case MIRAGE:
      mirage(sctx, &ac->mirage, send);
      break;
#endif
#if SEND_MITSUBISHI_AC
    case MITSUBISHI_AC:
      mitsubishi(sctx, &ac->mitsubishi, send.power, send.mode, degC, send.fanspeed, send.swingv,
                 send.swingh, send.quiet, send.clock);
      break;
#endif
#if SEND_MITSUBISHI112
    case MITSUBISHI112:
      mitsubishi112(sctx, &ac->mitsubishi112, send.power, send.mode, degC, send.fanspeed,
                    send.swingv, send.swingh, send.quiet);
      break;
#endif
#if SEND_MITSUBISHI136
    case MITSUBISHI136:
      mitsubishi136(sctx, &ac->mitsubishi136, send.power, send.mode, degC, send.fanspeed,
                    send.swingv, send.quiet);
      break;
#endif
#if SEND_MITSUBISHIHEAVY
    case MITSUBISHI_HEAVY_88:
      mitsubishiHeavy88(sctx, &ac->mitsubishi_heavy_88, send.power, send.mode, degC, send.fanspeed,
                        send.swingv, send.swingh, send.turbo, send.econo,
                        send.clean);
      break;
    case MITSUBISHI_HEAVY_152:
      mitsubishiHeavy152(sctx, &ac->mitsubishi_heavy_152, send.power, send.mode, degC, send.fanspeed,
                         send.swingv, send.swingh, send.quiet, send.turbo,
                         send.econo, send.filter, send.clean, send.sleep);
      break;
#endif
#if SEND_NEOCLIMA
    case NEOCLIMA:
      neoclima(sctx, &ac->neoclima, send.power, send.mode, send.celsius, send.degrees,
               send.fanspeed, send.swingv, send.swingh, send.turbo,
               send.econo, send.light, send.filter, send.sleep);
      break;
#endif
#if SEND_PANASONIC_AC
    case PANASONIC_AC:
      panasonic(sctx, &ac->panasonic, (panasonic_ac_remote_model_t)send.model, send.power,
                send.mode, degC, send.fanspeed, send.swingv, send.swingh,
                send.quiet, send.turbo, send.filter, send.clock);
      break;
#endif
#if SEND_PANASONIC_AC32
    case PANASONIC_AC32:
      panasonic32(sctx, &ac->panasonic32, send.power, send.mode, degC, send.fanspeed,
                  send.swingv, send.swingh);
      break;
#endif
#if SEND_RHOSS
    case RHOSS:
      rhoss(sctx, &ac->rhoss, send.power, send.mode, degC, send.fanspeed, send.swingv);
      break;
#endif
#if SEND_SAMSUNG_AC
    case SAMSUNG_AC:
      IRSamsungAc(&ac->samsung, sctx, kGpioUnused, false, true);
      samsung(&ac->samsung, sctx, send.power, send.mode, degC, send.fanspeed, send.swingv,
              send.swingh, send.quiet, send.turbo, send.econo, send.light,
              send.filter, send.clean, send.beep, send.sleep,
              prev_power, prev_sleep, true);
      break;
#endif
#if SEND_SANYO_AC
    case SANYO_AC:
      sanyo(sctx, &ac->sanyo, send.power, send.mode, degC, send.fanspeed, send.swingv,
            send.beep, send.sleep);
      break;
#endif
#if SEND_SANYO_AC88
    case SANYO_AC88:
      sanyo88(sctx, &ac->sanyo88, send.power, send.mode, degC, send.fanspeed, send.swingv,
              send.turbo, send.filter, send.sleep, send.clock);
      break;
#endif
#if SEND_SHARP_AC
    case SHARP_AC:
      sharp(sctx, &ac->sharp, (sharp_ac_remote_model_t)send.model, send.power, prev_power,
            send.mode, degC, send.fanspeed, send.swingv, prev_swingv,
            send.turbo, send.light, send.filter, send.clean);
      break;
#endif
#if (SEND_TCL112AC || SEND_TEKNOPOINT)
    case TCL112AC:
    case TEKNOPOINT:
    {
      tcl_ac_remote_model_t model = (tcl_ac_remote_model_t)send.model;
      if (send.protocol == TEKNOPOINT) {
        model = GZ055BE1;
      }
      tcl112(sctx, &ac->tcl112, model, send.power, send.mode,
             degC, send.fanspeed, send.swingv, send.swingh, send.quiet,
             send.turbo, send.light, send.econo, send.filter);
      break;
    }
#endif
#if SEND_TECHNIBEL_AC
    case TECHNIBEL_AC:
      technibel(sctx, &ac->technibel, send.power, send.mode, send.celsius, send.degrees,
                send.fanspeed, send.swingv, send.sleep);
      break;
#endif
#if SEND_TECO
    case TECO:
      teco(sctx, &ac->teco, send.power, send.mode, degC, send.fanspeed, send.swingv,
           send.light, send.sleep);
      break;
#endif
#if SEND_TOSHIBA_AC
    case TOSHIBA_AC:
      toshiba(sctx, &ac->toshiba, send.power, send.mode, degC, send.fanspeed, send.swingv,
              send.turbo, send.econo, send.filter);
      break;
#endif
#if SEND_TROTEC
    case TROTEC:
      trotec(sctx, &ac->trotec, send.power, send.mode, degC, send.fanspeed, send.sleep);
      break;
#endif
#if SEND_TROTEC_3550
    case TROTEC_3550:
      trotec3550(sctx, &ac->trotec3550, send.power, send.mode, send.celsius, send.degrees,
                 send.fanspeed, send.swingv);
      break;
#endif
#if SEND_TRUMA
    case TRUMA:
      truma(sctx, &ac->truma, send.power, send.mode, degC, send.fanspeed, send.quiet);
      break;
#endif
#if SEND_VESTEL_AC
    case VESTEL_AC:
      vestel(sctx, &ac->vestel, send.power, send.mode, degC, send.fanspeed, send.swingv,
             send.turbo, send.filter, send.sleep, send.clock, true);
      break;
#endif
#if SEND_VOLTAS
    case VOLTAS:
      voltas(sctx, &ac->voltas, (voltas_ac_remote_model_t)send.model, send.power, send.mode,
             degC, send.fanspeed, send.swingv, send.swingh, send.turbo,
             send.econo, send.light, send.sleep);
      break;
#endif
#if SEND_WHIRLPOOL_AC
    case WHIRLPOOL_AC:
      whirlpool(sctx, &ac->whirlpool, (whirlpool_ac_remote_model_t)send.model, send.power,
                send.mode, degC, send.fanspeed, send.swingv, send.turbo,
                send.light, send.sleep, send.clock);
      break;
#endif
#if SEND_TRANSCOLD
    case TRANSCOLD:
      transcold(sctx, &ac->transcold, send.power, send.mode, degC, send.fanspeed, send.swingv,
                send.swingh);
      break;
#endif
    default:
      return false;
  }
  return true;
}

void markAsSent(ir_ac_ctx_t *ctx) {
  ctx->prev = ctx->next;
}

bool sendAcFromMem(ir_send_ctx_t *sctx, ir_ac_ctx_t *ctx) {
  bool success = sendAcFromState(sctx, &ctx->ac, ctx->next, &ctx->prev);
  if (success) {
      markAsSent(ctx);
  }
  return success;
}

bool cmpStates(const state_t a, const state_t b) {
  return a.protocol != b.protocol || a.model != b.model || a.power != b.power ||
      a.mode != b.mode || a.degrees != b.degrees || a.celsius != b.celsius ||
      a.fanspeed != b.fanspeed || a.swingv != b.swingv ||
      a.swingh != b.swingh || a.quiet != b.quiet || a.turbo != b.turbo ||
      a.econo != b.econo || a.light != b.light || a.filter != b.filter ||
      a.clean != b.clean || a.beep != b.beep || a.sleep != b.sleep;
}

bool hasStateChanged(const ir_ac_ctx_t *ctx) {
  return cmpStates(ctx->next, ctx->prev);
}

opmode_t strToOpmode(const char *str,
                                  const opmode_t def) {
  if (!strcasecmp(str, kAutoStr) ||
      !strcasecmp(str, kAutomaticStr)) {
    return kAutoOpMode;
  }
  else if (!strcasecmp(str, kOffStr) ||
           !strcasecmp(str, kStopStr)) {
    return kOffOpMode;
  }
  else if (!strcasecmp(str, kCoolStr) ||
           !strcasecmp(str, kCoolingStr)) {
    return kCoolOpMode;
  }
  else if (!strcasecmp(str, kHeatStr) ||
           !strcasecmp(str, kHeatingStr)) {
    return kHeatOpMode;
  }
  else if (!strcasecmp(str, kDryStr) ||
           !strcasecmp(str, kDryingStr) ||
           !strcasecmp(str, kDehumidifyStr)) {
    return kDryOpMode;
  }
  else if (!strcasecmp(str, kFanStr) ||
           !strcasecmp(str, kFanOnlyStr) ||
           !strcasecmp(str, kFan_OnlyStr) ||
           !strcasecmp(str, kFanOnlyWithSpaceStr) ||
           !strcasecmp(str, kFanOnlyNoSpaceStr)) {
    return kFanOpMode;
  }
  else {
    return def;
  }
}

fanspeed_t strToFanspeed(const char *str,
                                      const fanspeed_t def) {
  if (!strcasecmp(str, kAutoStr) ||
      !strcasecmp(str, kAutomaticStr)) {
    return kAutoFanSpeed;
  }
  else if (!strcasecmp(str, kMinStr) ||
           !strcasecmp(str, kMinimumStr) ||
           !strcasecmp(str, kLowestStr)) {
    return kMinFanSpeed;
  }
  else if (!strcasecmp(str, kLowStr) ||
           !strcasecmp(str, kLoStr)) {
    return kLowFanSpeed;
  }
  else if (!strcasecmp(str, kMedStr) ||
           !strcasecmp(str, kMediumStr) ||
           !strcasecmp(str, kMidStr)) {
    return kMediumFanSpeed;
  }
  else if (!strcasecmp(str, kHighStr) ||
           !strcasecmp(str, kHiStr)) {
    return kHighFanSpeed;
  }
  else if (!strcasecmp(str, kMaxStr) ||
           !strcasecmp(str, kMaximumStr) ||
           !strcasecmp(str, kHighestStr)) {
    return kMaxFanSpeed;
  }
  else {
    return def;
  }
}

swingv_t strToSwingV(const char *str,
                                  const swingv_t def) {
  if (!strcasecmp(str, kAutoStr) ||
      !strcasecmp(str, kAutomaticStr) ||
      !strcasecmp(str, kOnStr) ||
      !strcasecmp(str, kSwingStr)) {
    return kAutoSwingV;
  }
  else if (!strcasecmp(str, kOffStr) ||
           !strcasecmp(str, kStopStr)) {
    return kOffSwingV;
  }
  else if (!strcasecmp(str, kMinStr) ||
           !strcasecmp(str, kMinimumStr) ||
           !strcasecmp(str, kLowestStr) ||
           !strcasecmp(str, kBottomStr) ||
           !strcasecmp(str, kDownStr)) {
    return kLowestSwingV;
  }
  else if (!strcasecmp(str, kLowStr)) {
    return kLowSwingV;
  }
  else if (!strcasecmp(str, kMidStr) ||
           !strcasecmp(str, kMiddleStr) ||
           !strcasecmp(str, kMedStr) ||
           !strcasecmp(str, kMediumStr) ||
           !strcasecmp(str, kCentreStr)) {
    return kMiddleSwingV;
  }
  else if (!strcasecmp(str, kHighStr) ||
           !strcasecmp(str, kHiStr)) {
    return kHighSwingV;
  }
  else if (!strcasecmp(str, kHighestStr) ||
           !strcasecmp(str, kMaxStr) ||
           !strcasecmp(str, kMaximumStr) ||
           !strcasecmp(str, kTopStr) ||
           !strcasecmp(str, kUpStr)) {
    return kHighestSwingV;
  }
  else {
    return def;
  }
}

swingh_t strToSwingH(const char *str,
                                  const swingh_t def) {
  if (!strcasecmp(str, kAutoStr) ||
      !strcasecmp(str, kAutomaticStr) ||
      !strcasecmp(str, kOnStr) || !strcasecmp(str, kSwingStr)) {
    return kAutoSwingH;
  }
  else if (!strcasecmp(str, kOffStr) ||
           !strcasecmp(str, kStopStr)) {
    return kOffSwingH;
  }
  else if (!strcasecmp(str, kLeftMaxNoSpaceStr) ||
           !strcasecmp(str, kLeftMaxStr) ||
           !strcasecmp(str, kMaxLeftNoSpaceStr) ||
           !strcasecmp(str, kMaxLeftStr)) {
    return kLeftMaxSwingH;
  }
  else if (!strcasecmp(str, kLeftStr)) {
    return kLeftSwingH;
  }
  else if (!strcasecmp(str, kMidStr) ||
           !strcasecmp(str, kMiddleStr) ||
           !strcasecmp(str, kMedStr) ||
           !strcasecmp(str, kMediumStr) ||
           !strcasecmp(str, kCentreStr)) {
    return kMiddleSwingH;
  }
  else if (!strcasecmp(str, kRightStr)) {
    return kRightSwingH;
  }
  else if (!strcasecmp(str, kRightMaxNoSpaceStr) ||
           !strcasecmp(str, kRightMaxStr) ||
           !strcasecmp(str, kMaxRightNoSpaceStr) ||
           !strcasecmp(str, kMaxRightStr)) {
    return kRightMaxSwingH;
  }
  else if (!strcasecmp(str, kWideStr)) {
    return kWideSwingH;
  }
  else {
    return def;
  }
}

int16_t strToModel(const char *str, const int16_t def) {

  if (!strcasecmp(str, kYaw1fStr)) {
    return YAW1F;
  } else if (!strcasecmp(str, kYbofbStr)) {
    return  YBOFB;
  } else if (!strcasecmp(str, kYx1fsfStr)) {
    return  YX1FSF;
  } else if (!strcasecmp(str, kV9014557AStr)) {
    return  V9014557_A;
  } else if (!strcasecmp(str, kV9014557BStr)) {
    return  V9014557_B;
  } else if (!strcasecmp(str, kRlt0541htaaStr)) {
    return  R_LT0541_HTA_A;
  } else if (!strcasecmp(str, kRlt0541htabStr)) {
    return  R_LT0541_HTA_B;
  } else if (!strcasecmp(str, kArrah2eStr)) {
    return  ARRAH2E;
  } else if (!strcasecmp(str, kArdb1Str)) {
    return  ARDB1;
  } else if (!strcasecmp(str, kArreb1eStr)) {
    return  ARREB1E;
  } else if (!strcasecmp(str, kArjw2Str)) {
    return  ARJW2;
  } else if (!strcasecmp(str, kArry4Str)) {
    return  ARRY4;
  } else if (!strcasecmp(str, kArrew4eStr)) {
    return  ARREW4E;
  } else if (!strcasecmp(str, kGe6711ar2853mStr)) {
    return  GE6711AR2853M;
  } else if (!strcasecmp(str, kAkb75215403Str)) {
    return  AKB75215403;
  } else if (!strcasecmp(str, kAkb74955603Str)) {
    return  AKB74955603;
  } else if (!strcasecmp(str, kAkb73757604Str)) {
    return  AKB73757604;
  } else if (!strcasecmp(str, kLg6711a20083vStr)) {
    return  LG6711A20083V;
  } else if (!strcasecmp(str, kLkeStr) ||
             !strcasecmp(str, kPanasonicLkeStr)) {
    return  kPanasonicLke;
  } else if (!strcasecmp(str, kNkeStr) ||
             !strcasecmp(str, kPanasonicNkeStr)) {
    return  kPanasonicNke;
  } else if (!strcasecmp(str, kDkeStr) ||
             !strcasecmp(str, kPanasonicDkeStr) ||
             !strcasecmp(str, kPkrStr) ||
             !strcasecmp(str, kPanasonicPkrStr)) {
    return  kPanasonicDke;
  } else if (!strcasecmp(str, kJkeStr) ||
             !strcasecmp(str, kPanasonicJkeStr)) {
    return  kPanasonicJke;
  } else if (!strcasecmp(str, kCkpStr) ||
             !strcasecmp(str, kPanasonicCkpStr)) {
    return  kPanasonicCkp;
  } else if (!strcasecmp(str, kRkrStr) ||
             !strcasecmp(str, kPanasonicRkrStr)) {
    return  kPanasonicRkr;
  } else if (!strcasecmp(str, kA907Str)) {
    return  A907;
  } else if (!strcasecmp(str, kA705Str)) {
    return  A705;
  } else if (!strcasecmp(str, kA903Str)) {
    return  A903;
  } else if (!strcasecmp(str, kTac09chsdStr)) {
    return  TAC09CHSD;
  } else if (!strcasecmp(str, kGz055be1Str)) {
    return  GZ055BE1;
  } else if (!strcasecmp(str, k122lzfStr)) {
    return  kVoltas122LZF;
  } else if (!strcasecmp(str, kDg11j13aStr) ||
             !strcasecmp(str, kDg11j104Str)) {
    return  DG11J13A;
  } else if (!strcasecmp(str, kDg11j191Str)) {
    return  DG11J191;
  } else {
    int16_t number = atoi(str);
    if (number > 0) {
      return number;
    }
    else {
      return def;
    }
  }
}

bool strToBool(const char *str, const bool def) {
  if (!strcasecmp(str, kOnStr) ||
      !strcasecmp(str, k1Str) ||
      !strcasecmp(str, kYesStr) ||
      !strcasecmp(str, kTrueStr)) {
    return true;
  }
  else if (!strcasecmp(str, kOffStr) ||
           !strcasecmp(str, k0Str) ||
           !strcasecmp(str, kNoStr) ||
           !strcasecmp(str, kFalseStr)) {
    return false;
  }
  else {
    return def;
  }
}

void boolToString(char *buf, size_t cap, const bool value) {
  if (value) {
    strncat(buf, kOnStr, cap - strlen(buf) - 1);
  }
  else {
    strncat(buf, kOffStr, cap - strlen(buf) - 1);
  }
}

void opmodeToString(char *buf, size_t cap, const opmode_t mode, const bool ha) {
  switch (mode) {
    case kOffOpMode:
      strncat(buf, kOffStr, cap - strlen(buf) - 1);
      return;
    case kAutoOpMode:
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
      return;
    case kCoolOpMode:
      strncat(buf, kCoolStr, cap - strlen(buf) - 1);
      return;
    case kHeatOpMode:
      strncat(buf, kHeatStr, cap - strlen(buf) - 1);
      return;
    case kDryOpMode:
      strncat(buf, kDryStr, cap - strlen(buf) - 1);
      return;
    case kFanOpMode:
      if (ha) {
        strncat(buf, kFan_OnlyStr, cap - strlen(buf) - 1);
      }
      else {
        strncat(buf, kFanStr, cap - strlen(buf) - 1);
      }
      return;
    default:
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
      return;
  }
}

void fanspeedToString(char *buf, size_t cap, const fanspeed_t speed) {
  switch (speed) {
    case kAutoFanSpeed:
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
      return;
    case kMaxFanSpeed:
      strncat(buf, kMaxStr, cap - strlen(buf) - 1);
      return;
    case kHighFanSpeed:
      strncat(buf, kHighStr, cap - strlen(buf) - 1);
      return;
    case kMediumFanSpeed:
      strncat(buf, kMediumStr, cap - strlen(buf) - 1);
      return;
    case kLowFanSpeed:
      strncat(buf, kLowStr, cap - strlen(buf) - 1);
      return;
    case kMinFanSpeed:
      strncat(buf, kMinStr, cap - strlen(buf) - 1);
      return;
    default:
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
      return;
  }
}

void swingvToString(char *buf, size_t cap, const swingv_t swingv) {
  switch (swingv) {
    case kOffSwingV:
      strncat(buf, kOffStr, cap - strlen(buf) - 1);
      return;
    case kAutoSwingV:
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
      return;
    case kHighestSwingV:
      strncat(buf, kHighestStr, cap - strlen(buf) - 1);
      return;
    case kHighSwingV:
      strncat(buf, kHighStr, cap - strlen(buf) - 1);
      return;
    case kMiddleSwingV:
      strncat(buf, kMiddleStr, cap - strlen(buf) - 1);
      return;
    case kLowSwingV:
      strncat(buf, kLowStr, cap - strlen(buf) - 1);
      return;
    case kLowestSwingV:
      strncat(buf, kLowestStr, cap - strlen(buf) - 1);
      return;
    default:
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
      return;
  }
}

void swinghToString(char *buf, size_t cap, const swingh_t swingh) {
  switch (swingh) {
    case kOffSwingH:
      strncat(buf, kOffStr, cap - strlen(buf) - 1);
      return;
    case kAutoSwingH:
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
      return;
    case kLeftMaxSwingH:
      strncat(buf, kLeftMaxStr, cap - strlen(buf) - 1);
      return;
    case kLeftSwingH:
      strncat(buf, kLeftStr, cap - strlen(buf) - 1);
      return;
    case kMiddleSwingH:
      strncat(buf, kMiddleStr, cap - strlen(buf) - 1);
      return;
    case kRightSwingH:
      strncat(buf, kRightStr, cap - strlen(buf) - 1);
      return;
    case kRightMaxSwingH:
      strncat(buf, kRightMaxStr, cap - strlen(buf) - 1);
      return;
    case kWideSwingH:
      strncat(buf, kWideStr, cap - strlen(buf) - 1);
      return;
    default:
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
      return;
  }
}

  void resultAcToString(ir_ac_protocol_t *ac, char *buf, size_t cap, const decode_results * const result) {
    memset(ac, 0, sizeof(*ac));
    switch (result->decode_type) {
#if DECODE_AIRTON
      case AIRTON: {
        airtonStateReset(&ac->airton);
        airtonSetRaw(&ac->airton, result->value);
        airtonToString(&ac->airton, buf, cap);
        return;
      }
#endif
#if DECODE_AIRWELL
      case AIRWELL: {
        airwellStateReset(&ac->airwell);
        airwellSetRaw(&ac->airwell, result->value);
        airwellToString(&ac->airwell, buf, cap);
        return;
      }
#endif
#if DECODE_AMCOR
      case AMCOR: {
        amcorStateReset(&ac->amcor);
        amcorSetRaw(&ac->amcor, result->state);
        amcorToString(&ac->amcor, buf, cap);
        return;
      }
#endif
#if DECODE_ARGO
      case ARGO: {
        argoStateReset(&ac->argo);
        argoSetRaw(&ac->argo, result->state);
        argoToString(&ac->argo, buf, cap);
        return;
      }
#endif
#if DECODE_BOSCH144
      case BOSCH144: {
        bosch144StateReset(&ac->bosch144);
        bosch144SetRaw(&ac->bosch144, result->state, kBosch144StateLength);
        bosch144ToString(&ac->bosch144, buf, cap);
        return;
      }
#endif
#if DECODE_CARRIER_AC64
      case CARRIER_AC64: {
        carrierAc64StateReset(&ac->carrier);
        carrierAc64SetRaw(&ac->carrier, result->value);
        carrierAc64ToString(&ac->carrier, buf, cap);
        return;
      }
#endif
#if DECODE_COOLIX
      case COOLIX: {
        coolixStateReset(&ac->coolix);
        coolixOn(&ac->coolix);
        coolixSetRaw(&ac->coolix, result->value);
        coolixToString(&ac->coolix, buf, cap);
        return;
      }
#endif
#if DECODE_CORONA_AC
      case CORONA_AC: {
        coronaAcStateReset(&ac->corona);
        coronaAcSetRaw(&ac->corona, result->state, result->bits / 8);
        coronaAcToString(&ac->corona, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN
      case DAIKIN: {
        daikinESPstateReset(&ac->daikin);
        daikinESPsetRaw(&ac->daikin, result->state, kDaikinStateLength);
        daikinESPtoString(&ac->daikin, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN128
      case DAIKIN128: {
        daikin128StateReset(&ac->daikin128);
        daikin128SetRaw(&ac->daikin128, result->state);
        daikin128ToString(&ac->daikin128, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN152
      case DAIKIN152: {
        daikin152StateReset(&ac->daikin152);
        daikin152SetRaw(&ac->daikin152, result->state);
        daikin152ToString(&ac->daikin152, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN160
      case DAIKIN160: {
        daikin160StateReset(&ac->daikin160);
        daikin160SetRaw(&ac->daikin160, result->state);
        daikin160ToString(&ac->daikin160, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN176
      case DAIKIN176: {
        daikin176StateReset(&ac->daikin176);
        daikin176SetRaw(&ac->daikin176, result->state);
        daikin176ToString(&ac->daikin176, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN2
      case DAIKIN2: {
        daikin2StateReset(&ac->daikin2);
        daikin2SetRaw(&ac->daikin2, result->state);
        daikin2ToString(&ac->daikin2, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN216
      case DAIKIN216: {
        daikin216StateReset(&ac->daikin216);
        daikin216SetRaw(&ac->daikin216, result->state);
        daikin216ToString(&ac->daikin216, buf, cap);
        return;
      }
#endif
#if DECODE_DAIKIN64
      case DAIKIN64: {
        daikin64StateReset(&ac->daikin64);
        daikin64SetRaw(&ac->daikin64, result->value);
        daikin64ToString(&ac->daikin64, buf, cap);
        return;
      }
#endif
#if DECODE_DELONGHI_AC
      case DELONGHI_AC: {
        delonghiAcStateReset(&ac->delonghi);
        delonghiAcSetRaw(&ac->delonghi, result->value);
        delonghiAcToString(&ac->delonghi, buf, cap);
        return;
      }
#endif
#if DECODE_ECOCLIM
      case ECOCLIM: {
        if (result->bits == kEcoclimBits) {
          ecoclimAcStateReset(&ac->ecoclim);
          ecoclimAcSetRaw(&ac->ecoclim, result->value);
          ecoclimAcToString(&ac->ecoclim, buf, cap);
        }
        return;
      }
#endif
#if DECODE_ELECTRA_AC
      case ELECTRA_AC: {
        electraAcStateReset(&ac->electra);
        electraAcSetRaw(&ac->electra, result->state, kElectraAcStateLength);
        electraAcToString(&ac->electra, buf, cap);
        return;
      }
#endif
#if DECODE_FUJITSU_AC
      case FUJITSU_AC: {
        fujitsuAcStateReset(&ac->fujitsu);
        fujitsuAcSetRaw(&ac->fujitsu, result->state, result->bits / 8);
        fujitsuAcToString(&ac->fujitsu, buf, cap);
        return;
      }
#endif
#if DECODE_GOODWEATHER
      case GOODWEATHER: {
        goodweatherAcStateReset(&ac->goodweather);
        goodweatherAcSetRaw(&ac->goodweather, result->value);
        goodweatherAcToString(&ac->goodweather, buf, cap);
        return;
      }
#endif
#if DECODE_GREE
      case GREE: {
        greeAcStateReset(&ac->gree);
        greeAcSetRaw(&ac->gree, result->state);
        greeAcToString(&ac->gree, buf, cap);
        return;
      }
#endif
#if DECODE_HAIER_AC
      case HAIER_AC: {
        haierAcStateReset(&ac->haier);
        haierAcSetRaw(&ac->haier, result->state);
        haierAcToString(&ac->haier, buf, cap);
        return;
      }
#endif
#if DECODE_HAIER_AC160
      case HAIER_AC160: {
        haierAc160StateReset(&ac->haier160);
        haierAc160SetRaw(&ac->haier160, result->state);
        haierAc160ToString(&ac->haier160, buf, cap);
        return;
      }
#endif
#if DECODE_HAIER_AC176
      case HAIER_AC176: {
        haierAc176StateReset(&ac->haier176);
        haierAc176SetRaw(&ac->haier176, result->state);
        haierAc176ToString(&ac->haier176, buf, cap);
        return;
      }
#endif
#if DECODE_HAIER_AC_YRW02
      case HAIER_AC_YRW02: {
        haierAcYrw02StateReset(&ac->haier176);
        haierAcYrw02SetRaw(&ac->haier176, result->state);
        haierAc176ToString(&ac->haier176, buf, cap);
        return;
      }
#endif
#if DECODE_HITACHI_AC
      case HITACHI_AC: {
        hitachiAcStateReset(&ac->hitachi);
        hitachiAcSetRaw(&ac->hitachi, result->state, kHitachiAcStateLength);
        hitachiAcToString(&ac->hitachi, buf, cap);
        return;
      }
#endif
#if DECODE_HITACHI_AC1
      case HITACHI_AC1: {
        hitachiAc1StateReset(&ac->hitachi1);
        hitachiAc1SetRaw(&ac->hitachi1, result->state, kHitachiAc1StateLength);
        hitachiAc1ToString(&ac->hitachi1, buf, cap);
        return;
      }
#endif
#if DECODE_HITACHI_AC264
      case HITACHI_AC264: {
        hitachiAc264StateReset(&ac->hitachi424);
        hitachiAc264SetRaw(&ac->hitachi424, result->state, kHitachiAc264StateLength);
        hitachiAc264ToString(&ac->hitachi424, buf, cap);
        return;
      }
#endif
#if DECODE_HITACHI_AC296
      case HITACHI_AC296: {
        hitachiAc296StateReset(&ac->hitachi296);
        hitachiAc296SetRaw(&ac->hitachi296, result->state, kHitachiAc296StateLength);
        hitachiAc296ToString(&ac->hitachi296, buf, cap);
        return;
      }
#endif
#if DECODE_HITACHI_AC344
      case HITACHI_AC344: {
        hitachiAc344StateReset(&ac->hitachi424);
        hitachiAc344SetRaw(&ac->hitachi424, result->state, kHitachiAc344StateLength);
        hitachiAc344ToString(&ac->hitachi424, buf, cap);
        return;
      }
#endif
#if DECODE_HITACHI_AC424
      case HITACHI_AC424: {
        hitachiAc424StateReset(&ac->hitachi424);
        hitachiAc424SetRaw(&ac->hitachi424, result->state, kHitachiAc424StateLength);
        hitachiAc424ToString(&ac->hitachi424, buf, cap);
        return;
      }
#endif
#if DECODE_KELON
      case KELON: {
        kelonAcStateReset(&ac->kelon);
        kelonAcSetRaw(&ac->kelon, result->value);
        kelonAcToString(&ac->kelon, buf, cap);
        return;
      }
#endif
#if DECODE_KELVINATOR
      case KELVINATOR: {
        kelvinatorAcStateReset(&ac->kelvinator);
        kelvinatorAcSetRaw(&ac->kelvinator, result->state);
        kelvinatorAcToString(&ac->kelvinator, buf, cap);
        return;
      }
#endif
#if DECODE_LG
      case LG:
      case LG2: {
        lgStateReset(&ac->lg);
        lgSetRaw(&ac->lg, result->value, result->decode_type);
        if (lgIsValidLgAc(&ac->lg)) {
          lgToString(&ac->lg, buf, cap);
        }
        return;
      }
#endif
#if DECODE_MIDEA
      case MIDEA: {
        mideaAcStateReset(&ac->midea);
        mideaAcSetRaw(&ac->midea, result->value);
        mideaAcToString(&ac->midea, buf, cap);
        return;
      }
#endif
#if DECODE_MIRAGE
      case MIRAGE: {
        mirageAcStateReset(&ac->mirage);
        mirageAcSetRaw(&ac->mirage, result->state);
        mirageAcToString(&ac->mirage, buf, cap);
        return;
      }
#endif
#if DECODE_MITSUBISHI_AC
      case MITSUBISHI_AC: {
        mitsubishiAcStateReset(&ac->mitsubishi);
        mitsubishiAcSetRaw(&ac->mitsubishi, result->state);
        mitsubishiAcToString(&ac->mitsubishi, buf, cap);
        return;
      }
#endif
#if DECODE_MITSUBISHI112
      case MITSUBISHI112: {
        mitsubishi112StateReset(&ac->mitsubishi112);
        mitsubishi112SetRaw(&ac->mitsubishi112, result->state);
        mitsubishi112ToString(&ac->mitsubishi112, buf, cap);
        return;
      }
#endif
#if DECODE_MITSUBISHI136
      case MITSUBISHI136: {
        mitsubishi136StateReset(&ac->mitsubishi136);
        mitsubishi136SetRaw(&ac->mitsubishi136, result->state);
        mitsubishi136ToString(&ac->mitsubishi136, buf, cap);
        return;
      }
#endif
#if DECODE_MITSUBISHIHEAVY
      case MITSUBISHI_HEAVY_88: {
        mitsubishiHeavy88StateReset(&ac->mitsubishi_heavy_88);
        mitsubishiHeavy88SetRaw(&ac->mitsubishi_heavy_88, result->state);
        mitsubishiHeavy88ToString(&ac->mitsubishi_heavy_88, buf, cap);
        return;
      }
      case MITSUBISHI_HEAVY_152: {
        mitsubishiHeavy152StateReset(&ac->mitsubishi_heavy_152);
        mitsubishiHeavy152SetRaw(&ac->mitsubishi_heavy_152, result->state);
        mitsubishiHeavy152ToString(&ac->mitsubishi_heavy_152, buf, cap);
        return;
      }
#endif
#if DECODE_NEOCLIMA
      case NEOCLIMA: {
        neoclimaAcStateReset(&ac->neoclima);
        neoclimaAcSetRaw(&ac->neoclima, result->state, kNeoclimaStateLength);
        neoclimaAcToString(&ac->neoclima, buf, cap);
        return;
      }
#endif
#if DECODE_PANASONIC_AC
      case PANASONIC_AC: {
        if (result->bits > kPanasonicAcShortBits) {
          panasonicAcStateReset(&ac->panasonic);
          panasonicAcSetRaw(&ac->panasonic, result->state);
          panasonicAcToString(&ac->panasonic, buf, cap);
        }
        return;
      }
#endif
#if DECODE_PANASONIC_AC32
      case PANASONIC_AC32: {
        if (result->bits >= kPanasonicAc32Bits) {
          panasonicAc32StateReset(&ac->panasonic32);
          panasonicAc32SetRaw(&ac->panasonic32, result->value);
          panasonicAc32ToString(&ac->panasonic32, buf, cap);
        }
        return;
      }
#endif
#if DECODE_RHOSS
    case RHOSS: {
      rhossAcStateReset(&ac->rhoss);
      rhossAcSetRaw(&ac->rhoss, result->state);
      rhossAcToString(&ac->rhoss, buf, cap);
      return;
    }
#endif
#if DECODE_SAMSUNG_AC
      case SAMSUNG_AC: {
        samsungStateReset(&ac->samsung, true, true);
        samsungSetRaw(&ac->samsung, result->state, result->bits / 8);
        samsungToString(&ac->samsung, buf, cap);
        return;
      }
#endif
#if DECODE_SANYO_AC
      case SANYO_AC: {
        sanyoAcStateReset(&ac->sanyo);
        sanyoAcSetRaw(&ac->sanyo, result->state);
        sanyoAcToString(&ac->sanyo, buf, cap);
        return;
      }
#endif
#if DECODE_SANYO_AC88
      case SANYO_AC88: {
        sanyoAc88StateReset(&ac->sanyo88);
        sanyoAc88SetRaw(&ac->sanyo88, result->state);
        sanyoAc88ToString(&ac->sanyo88, buf, cap);
        return;
      }
#endif
#if DECODE_SHARP_AC
      case SHARP_AC: {
        sharpAcStateReset(&ac->sharp);
        sharpAcSetRaw(&ac->sharp, result->state, result->bits / 8);
        sharpAcToString(&ac->sharp, buf, cap);
        return;
      }
#endif
#if (DECODE_TCL112AC || DECODE_TEKNOPOINT)
      case TCL112AC:
      case TEKNOPOINT: {
        tcl112AcStateReset(&ac->tcl112);
        tcl112AcSetRaw(&ac->tcl112, result->state, result->bits / 8);
        tcl112AcToString(&ac->tcl112, buf, cap);
        return;
      }
#endif
#if DECODE_TECHNIBEL_AC
      case TECHNIBEL_AC: {
        technibelAcStateReset(&ac->technibel);
        technibelAcSetRaw(&ac->technibel, result->value);
        technibelAcToString(&ac->technibel, buf, cap);
        return;
      }
#endif
#if DECODE_TECO
      case TECO: {
        tecoAcStateReset(&ac->teco);
        tecoAcSetRaw(&ac->teco, result->value);
        tecoAcToString(&ac->teco, buf, cap);
        return;
      }
#endif
#if DECODE_TOSHIBA_AC
      case TOSHIBA_AC: {
        toshibaAcStateReset(&ac->toshiba);
        toshibaAcSetRaw(&ac->toshiba, result->state, result->bits / 8);
        toshibaAcToString(&ac->toshiba, buf, cap);
        return;
      }
#endif
#if DECODE_TRANSCOLD
      case TRANSCOLD: {
        transcoldAcStateReset(&ac->transcold);
        transcoldAcOn(&ac->transcold);
        // Bypass setRaw() to avoid kTranscoldCmdFan collision
        ac->transcold.raw = result->value;
        ac->transcold.special_state = kTranscoldKnownGoodState;
        transcoldAcToString(&ac->transcold, buf, cap);
        return;
      }
#endif
#if DECODE_TROTEC
      case TROTEC: {
        trotecStateReset(&ac->trotec);
        trotecSetRaw(&ac->trotec, result->state);
        trotecToString(&ac->trotec, buf, cap);
        return;
      }
#endif
#if DECODE_TROTEC_3550
      case TROTEC_3550: {
        trotec3550StateReset(&ac->trotec3550);
        trotec3550SetRaw(&ac->trotec3550, result->state);
        trotec3550ToString(&ac->trotec3550, buf, cap);
        return;
      }
#endif
#if DECODE_TRUMA
      case TRUMA: {
        trumaAcStateReset(&ac->truma);
        trumaAcSetRaw(&ac->truma, result->value);
        trumaAcToString(&ac->truma, buf, cap);
        return;
      }
#endif
#if DECODE_VESTEL_AC
      case VESTEL_AC: {
        vestelAcStateReset(&ac->vestel);
        vestelAcSetRaw(&ac->vestel, result->value);
        vestelAcToString(&ac->vestel, buf, cap);
        return;
      }
#endif
#if DECODE_VOLTAS
      case VOLTAS: {
        voltasStateReset(&ac->voltas);
        voltasSetRaw(&ac->voltas, result->state);
        voltasToString(&ac->voltas, buf, cap);
        return;
      }
#endif
#if DECODE_WHIRLPOOL_AC
      case WHIRLPOOL_AC: {
        whirlpoolAcStateReset(&ac->whirlpool);
        whirlpoolAcSetRaw(&ac->whirlpool, result->state, kWhirlpoolAcStateLength);
        whirlpoolAcToString(&ac->whirlpool, buf, cap);
        return;
      }
#endif
      default:
        return;
    }
  }

  bool decodeToState(ir_ac_protocol_t *ac, const decode_results *decode, state_t *result,
                     const state_t *prev
                                                __attribute__((unused))
                    ) {
    if (ac == NULL || decode == NULL || result == NULL) {
        return false;
    }
    memset(ac, 0, sizeof(*ac));
    switch (decode->decode_type) {
#if DECODE_AIRTON
      case AIRTON: {
        airtonStateReset(&ac->airton);
        airtonSetRaw(&ac->airton, decode->value);
        *result = airtonToCommon(&ac->airton);
        break;
      }
#endif
#if DECODE_AIRWELL
      case AIRWELL: {
        airwellStateReset(&ac->airwell);
        airwellSetRaw(&ac->airwell, decode->value);
        *result = airwellToCommon(&ac->airwell, prev);
        break;
      }
#endif
#if DECODE_AMCOR
      case AMCOR: {
        amcorStateReset(&ac->amcor);
        amcorSetRaw(&ac->amcor, decode->state);
        *result = amcorToCommon(&ac->amcor);
        break;
      }
#endif
#if DECODE_ARGO
      case ARGO: {
        argoStateReset(&ac->argo);
        argoSetRaw(&ac->argo, decode->state);
        *result = argoToCommon(&ac->argo);
        break;
      }
#endif
#if DECODE_BOSCH144
      case BOSCH144: {
        bosch144StateReset(&ac->bosch144);
        bosch144SetRaw(&ac->bosch144, decode->state, kBosch144StateLength);
        *result = bosch144ToCommon(&ac->bosch144);
        break;
      }
#endif
#if DECODE_CARRIER_AC64
      case CARRIER_AC64: {
        carrierAc64StateReset(&ac->carrier);
        carrierAc64SetRaw(&ac->carrier, decode->value);
        *result = carrierAc64ToCommon(&ac->carrier);
        break;
      }
#endif
#if DECODE_COOLIX
      case COOLIX: {
        coolixStateReset(&ac->coolix);
        coolixSetRaw(&ac->coolix, decode->value);
        *result = coolixToCommon(&ac->coolix, prev);
        break;
      }
#endif
#if DECODE_CORONA_AC
      case CORONA_AC: {
        coronaAcStateReset(&ac->corona);
        coronaAcSetRaw(&ac->corona, decode->state, decode->bits / 8);
        *result = coronaAcToCommon(&ac->corona);
        break;
      }
#endif
#if DECODE_DAIKIN
      case DAIKIN: {
        daikinESPstateReset(&ac->daikin);
        daikinESPsetRaw(&ac->daikin, decode->state, kDaikinStateLength);
        *result = daikinESPtoCommon(&ac->daikin);
        break;
      }
#endif
#if DECODE_DAIKIN128
      case DAIKIN128: {
        daikin128StateReset(&ac->daikin128);
        daikin128SetRaw(&ac->daikin128, decode->state);
        *result = daikin128ToCommon(&ac->daikin128, prev);
        break;
      }
#endif
#if DECODE_DAIKIN152
      case DAIKIN152: {
        daikin152StateReset(&ac->daikin152);
        daikin152SetRaw(&ac->daikin152, decode->state);
        *result = daikin152ToCommon(&ac->daikin152);
        break;
      }
#endif
#if DECODE_DAIKIN160
      case DAIKIN160: {
        daikin160StateReset(&ac->daikin160);
        daikin160SetRaw(&ac->daikin160, decode->state);
        *result = daikin160ToCommon(&ac->daikin160);
        break;
      }
#endif
#if DECODE_DAIKIN176
      case DAIKIN176: {
        daikin176StateReset(&ac->daikin176);
        daikin176SetRaw(&ac->daikin176, decode->state);
        *result = daikin176ToCommon(&ac->daikin176);
        break;
      }
#endif
#if DECODE_DAIKIN2
      case DAIKIN2: {
        daikin2StateReset(&ac->daikin2);
        daikin2SetRaw(&ac->daikin2, decode->state);
        *result = daikin2ToCommon(&ac->daikin2);
        break;
      }
#endif
#if DECODE_DAIKIN216
      case DAIKIN216: {
        daikin216StateReset(&ac->daikin216);
        daikin216SetRaw(&ac->daikin216, decode->state);
        *result = daikin216ToCommon(&ac->daikin216);
        break;
      }
#endif
#if DECODE_DAIKIN64
      case DAIKIN64: {
        daikin64StateReset(&ac->daikin64);
        daikin64SetRaw(&ac->daikin64, decode->value);
        *result = daikin64ToCommon(&ac->daikin64, prev);
        break;
      }
#endif
#if DECODE_DELONGHI_AC
      case DELONGHI_AC: {
        delonghiAcStateReset(&ac->delonghi);
        delonghiAcSetRaw(&ac->delonghi, decode->value);
        *result = delonghiAcToCommon(&ac->delonghi);
        break;
      }
#endif
#if DECODE_ECOCLIM
      case ECOCLIM: {
        if (decode->bits == kEcoclimBits) {
          ecoclimAcStateReset(&ac->ecoclim);
          ecoclimAcSetRaw(&ac->ecoclim, decode->value);
          *result = ecoclimAcToCommon(&ac->ecoclim);
        } else {
          return false;
        }
        break;
      }
#endif
#if DECODE_ELECTRA_AC
      case ELECTRA_AC: {
        electraAcStateReset(&ac->electra);
        electraAcSetRaw(&ac->electra, decode->state, kElectraAcStateLength);
        *result = electraAcToCommon(&ac->electra);
        break;
      }
#endif
#if DECODE_FUJITSU_AC
      case FUJITSU_AC: {
        fujitsuAcStateReset(&ac->fujitsu);
        fujitsuAcSetRaw(&ac->fujitsu, decode->state, decode->bits / 8);
        *result = fujitsuAcToCommon(&ac->fujitsu, prev);
        break;
      }
#endif
#if DECODE_GOODWEATHER
      case GOODWEATHER: {
        goodweatherAcStateReset(&ac->goodweather);
        goodweatherAcSetRaw(&ac->goodweather, decode->value);
        *result = goodweatherAcToCommon(&ac->goodweather);
        break;
      }
#endif
#if DECODE_GREE
      case GREE: {
        greeAcStateReset(&ac->gree);
        greeAcSetRaw(&ac->gree, decode->state);
        *result = greeAcToCommon(&ac->gree);
        break;
      }
#endif
#if DECODE_HAIER_AC
      case HAIER_AC: {
        haierAcStateReset(&ac->haier);
        haierAcSetRaw(&ac->haier, decode->state);
        *result = haierAcToCommon(&ac->haier);
        break;
      }
#endif
#if DECODE_HAIER_AC160
      case HAIER_AC160: {
        haierAc160StateReset(&ac->haier160);
        haierAc160SetRaw(&ac->haier160, decode->state);
        *result = haierAc160ToCommon(&ac->haier160, prev);
        break;
      }
#endif
#if DECODE_HAIER_AC176
      case HAIER_AC176: {
        haierAc176StateReset(&ac->haier176);
        haierAc176SetRaw(&ac->haier176, decode->state);
        *result = haierAc176ToCommon(&ac->haier176);
        break;
      }
#endif
#if DECODE_HAIER_AC_YRW02
      case HAIER_AC_YRW02: {
        haierAcYrw02StateReset(&ac->haier176);
        haierAcYrw02SetRaw(&ac->haier176, decode->state);
        *result = haierAc176ToCommon(&ac->haier176);
        break;
      }
#endif
#if (DECODE_HITACHI_AC || DECODE_HITACHI_AC2)
      case HITACHI_AC: {
        hitachiAcStateReset(&ac->hitachi);
        hitachiAcSetRaw(&ac->hitachi, decode->state, kHitachiAcStateLength);
        *result = hitachiAcToCommon(&ac->hitachi);
        break;
      }
#endif
#if DECODE_HITACHI_AC1
      case HITACHI_AC1: {
        hitachiAc1StateReset(&ac->hitachi1);
        hitachiAc1SetRaw(&ac->hitachi1, decode->state, kHitachiAc1StateLength);
        *result = hitachiAc1ToCommon(&ac->hitachi1);
        break;
      }
#endif
#if DECODE_HITACHI_AC264
      case HITACHI_AC264: {
        hitachiAc264StateReset(&ac->hitachi424);
        hitachiAc264SetRaw(&ac->hitachi424, decode->state, kHitachiAc264StateLength);
        *result = hitachiAc264ToCommon(&ac->hitachi424);
        break;
      }
#endif
#if DECODE_HITACHI_AC296
      case HITACHI_AC296: {
        hitachiAc296StateReset(&ac->hitachi296);
        hitachiAc296SetRaw(&ac->hitachi296, decode->state, kHitachiAc296StateLength);
        *result = hitachiAc296ToCommon(&ac->hitachi296);
        break;
      }
#endif
#if DECODE_HITACHI_AC344
      case HITACHI_AC344: {
        hitachiAc344StateReset(&ac->hitachi424);
        hitachiAc344SetRaw(&ac->hitachi424, decode->state, kHitachiAc344StateLength);
        *result = hitachiAc344ToCommon(&ac->hitachi424);
        break;
      }
#endif
#if DECODE_HITACHI_AC424
      case HITACHI_AC424: {
        hitachiAc424StateReset(&ac->hitachi424);
        hitachiAc424SetRaw(&ac->hitachi424, decode->state, kHitachiAc424StateLength);
        *result = hitachiAc424ToCommon(&ac->hitachi424);
        break;
      }
#endif
#if DECODE_KELON
      case KELON: {
        kelonAcStateReset(&ac->kelon);
        kelonAcSetRaw(&ac->kelon, decode->value);
        *result = kelonAcToCommon(&ac->kelon, prev);
        break;
      }
#endif
#if DECODE_KELVINATOR
      case KELVINATOR: {
        kelvinatorAcStateReset(&ac->kelvinator);
        kelvinatorAcSetRaw(&ac->kelvinator, decode->state);
        *result = kelvinatorAcToCommon(&ac->kelvinator);
        break;
      }
#endif
#if DECODE_LG
      case LG:
      case LG2: {
        lgStateReset(&ac->lg);
        lgSetRaw(&ac->lg, decode->value, decode->decode_type);
        if (!lgIsValidLgAc(&ac->lg)) {
            return false;
        }
        *result = lgToCommon(&ac->lg, prev);
        break;
      }
#endif
#if DECODE_MIDEA
      case MIDEA: {
        mideaAcStateReset(&ac->midea);
        mideaAcSetRaw(&ac->midea, decode->value);
        *result = mideaAcToCommon(&ac->midea, prev);
        break;
      }
#endif
#if DECODE_MIRAGE
      case MIRAGE: {
        mirageAcStateReset(&ac->mirage);
        mirageAcSetRaw(&ac->mirage, decode->state);
        *result = mirageAcToCommon(&ac->mirage);
        break;
      }
#endif
#if DECODE_MITSUBISHI_AC
      case MITSUBISHI_AC: {
        mitsubishiAcStateReset(&ac->mitsubishi);
        mitsubishiAcSetRaw(&ac->mitsubishi, decode->state);
        *result = mitsubishiAcToCommon(&ac->mitsubishi);
        break;
      }
#endif
#if DECODE_MITSUBISHI112
      case MITSUBISHI112: {
        mitsubishi112StateReset(&ac->mitsubishi112);
        mitsubishi112SetRaw(&ac->mitsubishi112, decode->state);
        *result = mitsubishi112ToCommon(&ac->mitsubishi112);
        break;
      }
#endif
#if DECODE_MITSUBISHI136
      case MITSUBISHI136: {
        mitsubishi136StateReset(&ac->mitsubishi136);
        mitsubishi136SetRaw(&ac->mitsubishi136, decode->state);
        *result = mitsubishi136ToCommon(&ac->mitsubishi136);
        break;
      }
#endif
#if DECODE_MITSUBISHIHEAVY
      case MITSUBISHI_HEAVY_88: {
        mitsubishiHeavy88StateReset(&ac->mitsubishi_heavy_88);
        mitsubishiHeavy88SetRaw(&ac->mitsubishi_heavy_88, decode->state);
        *result = mitsubishiHeavy88ToCommon(&ac->mitsubishi_heavy_88);
        break;
      }
      case MITSUBISHI_HEAVY_152: {
        mitsubishiHeavy152StateReset(&ac->mitsubishi_heavy_152);
        mitsubishiHeavy152SetRaw(&ac->mitsubishi_heavy_152, decode->state);
        *result = mitsubishiHeavy152ToCommon(&ac->mitsubishi_heavy_152);
        break;
      }
#endif
#if DECODE_NEOCLIMA
      case NEOCLIMA: {
        neoclimaAcStateReset(&ac->neoclima);
        neoclimaAcSetRaw(&ac->neoclima, decode->state, kNeoclimaStateLength);
        *result = neoclimaAcToCommon(&ac->neoclima);
        break;
      }
#endif
#if DECODE_PANASONIC_AC
      case PANASONIC_AC: {
        panasonicAcStateReset(&ac->panasonic);
        panasonicAcSetRaw(&ac->panasonic, decode->state);
        *result = panasonicAcToCommon(&ac->panasonic);
        break;
      }
#endif
#if DECODE_PANASONIC_AC32
      case PANASONIC_AC32: {
        panasonicAc32StateReset(&ac->panasonic32);
        if (decode->bits >= kPanasonicAc32Bits) {
          panasonicAc32SetRaw(&ac->panasonic32, decode->value);
          *result = panasonicAc32ToCommon(&ac->panasonic32, prev);
        } else {
          return false;
        }
        break;
      }
#endif
#if DECODE_RHOSS
      case RHOSS: {
        rhossAcStateReset(&ac->rhoss);
        rhossAcSetRaw(&ac->rhoss, decode->state);
        *result = rhossAcToCommon(&ac->rhoss);
        break;
      }
#endif
#if DECODE_SAMSUNG_AC
      case SAMSUNG_AC: {
        samsungStateReset(&ac->samsung, true, true);
        samsungSetRaw(&ac->samsung, decode->state, decode->bits / 8);
        *result = samsungToCommon(&ac->samsung);
        break;
      }
#endif
#if DECODE_SANYO_AC
      case SANYO_AC: {
        sanyoAcStateReset(&ac->sanyo);
        sanyoAcSetRaw(&ac->sanyo, decode->state);
        *result = sanyoAcToCommon(&ac->sanyo);
        break;
      }
#endif
#if DECODE_SANYO_AC88
      case SANYO_AC88: {
        sanyoAc88StateReset(&ac->sanyo88);
        sanyoAc88SetRaw(&ac->sanyo88, decode->state);
        *result = sanyoAc88ToCommon(&ac->sanyo88);
        break;
      }
#endif
#if DECODE_SHARP_AC
      case SHARP_AC: {
        sharpAcStateReset(&ac->sharp);
        sharpAcSetRaw(&ac->sharp, decode->state, decode->bits / 8);
        *result = sharpAcToCommon(&ac->sharp);
        break;
      }
#endif
#if (DECODE_TCL112AC || DECODE_TEKNOPOINT)
      case TCL112AC:
      case TEKNOPOINT: {
        tcl112AcStateReset(&ac->tcl112);
        tcl112AcSetRaw(&ac->tcl112, decode->state, decode->bits / 8);
        *result = tcl112AcToCommon(&ac->tcl112, prev);

        result->protocol = decode->decode_type;
        break;
      }
#endif
#if DECODE_TECHNIBEL_AC
      case TECHNIBEL_AC: {
        technibelAcStateReset(&ac->technibel);
        technibelAcSetRaw(&ac->technibel, decode->value);
        *result = technibelAcToCommon(&ac->technibel);
        break;
      }
#endif
#if DECODE_TECO
      case TECO: {
        tecoAcStateReset(&ac->teco);
        tecoAcSetRaw(&ac->teco, decode->value);
        *result = tecoAcToCommon(&ac->teco);
        break;
      }
#endif
#if DECODE_TOSHIBA_AC
      case TOSHIBA_AC: {
        toshibaAcStateReset(&ac->toshiba);
        toshibaAcSetRaw(&ac->toshiba, decode->state, decode->bits / 8);
        *result = toshibaAcToCommon(&ac->toshiba, prev);
        break;
      }
#endif
#if DECODE_TRANSCOLD
      case TRANSCOLD: {
        transcoldAcStateReset(&ac->transcold);
        // Bypass setRaw() to avoid kTranscoldCmdFan collision:
        // Cool/24C/FanAuto encodes to 0xEF6154 == kTranscoldCmdFan,
        // and setRaw() would force mode to Fan, corrupting the decode.
        ac->transcold.raw = decode->value;
        ac->transcold.special_state = kTranscoldKnownGoodState;
        *result = transcoldAcToCommon(&ac->transcold, prev);
        break;
      }
#endif
#if DECODE_TROTEC
      case TROTEC: {
        trotecStateReset(&ac->trotec);
        trotecSetRaw(&ac->trotec, decode->state);
        *result = trotecToCommon(&ac->trotec);
        break;
      }
#endif
#if DECODE_TROTEC_3550
      case TROTEC_3550: {
        trotec3550StateReset(&ac->trotec3550);
        trotec3550SetRaw(&ac->trotec3550, decode->state);
        *result = trotec3550ToCommon(&ac->trotec3550);
        break;
      }
#endif
#if DECODE_TRUMA
      case TRUMA: {
        trumaAcStateReset(&ac->truma);
        trumaAcSetRaw(&ac->truma, decode->value);
        *result = trumaAcToCommon(&ac->truma);
        break;
      }
#endif
#if DECODE_VESTEL_AC
      case VESTEL_AC: {
        vestelAcStateReset(&ac->vestel);
        vestelAcSetRaw(&ac->vestel, decode->value);
        *result = vestelAcToCommon(&ac->vestel);
        break;
      }
#endif
#if DECODE_VOLTAS
      case VOLTAS: {
        voltasStateReset(&ac->voltas);
        voltasSetRaw(&ac->voltas, decode->state);
        *result = voltasToCommon(&ac->voltas, prev);
        break;
      }
#endif
#if DECODE_WHIRLPOOL_AC
      case WHIRLPOOL_AC: {
        whirlpoolAcStateReset(&ac->whirlpool);
        whirlpoolAcSetRaw(&ac->whirlpool, decode->state, kWhirlpoolAcStateLength);
        *result = whirlpoolAcToCommon(&ac->whirlpool, prev);
        break;
      }
#endif
      default:
        return false;
    }
    return true;
  }
