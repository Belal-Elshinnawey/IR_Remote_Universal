#ifndef IR_AC_H
#define IR_AC_H

#include "stdbool.h"
#include "stddef.h"
#include "stdint.h"
#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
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
#include "ir_protocol.h"

#define kGpioUnused  -1

typedef struct {
  state_t next;
  state_t prev;
  ir_ac_protocol_t ac;
  uint16_t pin;
  bool inverted;
  bool modulation;
} ir_ac_ctx_t;

void IRac(ir_send_ctx_t *sctx, ir_ac_ctx_t *ctx, const uint16_t pin, const bool inverted,const bool use_modulation);
   bool isProtocolSupported(const decode_type_t protocol);
   void initState(state_t *state,
                        const decode_type_t vendor, const int16_t model,
                        const bool power, const opmode_t mode,
                        const float degrees, const bool celsius,
                        const fanspeed_t fan,
                        const swingv_t swingv,
                        const swingh_t swingh,
                        const bool quiet, const bool turbo, const bool econo,
                        const bool light, const bool filter, const bool clean,
                        const bool beep, const int16_t sleep,
                        const int16_t clock);
   void initStateObj(state_t *state);
  void markAsSent(ir_ac_ctx_t *ctx);
  bool sendAcFromMem(ir_send_ctx_t *sctx, ir_ac_ctx_t *ctx);
  bool sendAcFromState(ir_send_ctx_t *sctx, ir_ac_protocol_t *ac, const state_t desired, const state_t *prev);
  bool sendAcFromValues(ir_send_ctx_t *sctx, ir_ac_protocol_t *ac, const decode_type_t vendor, const int16_t model,
              const bool power, const opmode_t mode, const float degrees,
              const bool celsius, const fanspeed_t fan,
              const swingv_t swingv, const swingh_t swingh,
              const bool quiet, const bool turbo, const bool econo,
              const bool light, const bool filter, const bool clean,
              const bool beep, const int16_t sleep ,
              const int16_t clock);
   bool cmpStates(const state_t a, const state_t b);
   bool strToBool(const char *str, const bool def);
   int16_t strToModel(const char *str, const int16_t def);
   opmode_t strToOpmode(
      const char *str, const opmode_t def);
   fanspeed_t strToFanspeed(
      const char *str,
      const fanspeed_t def);
   swingv_t strToSwingV(
      const char *str, const swingv_t def);
   swingh_t strToSwingH(
      const char *str, const swingh_t def);
   void boolToString(char *buf, size_t cap, const bool value);
   void opmodeToString(char *buf, size_t cap, const opmode_t mode,
                               const bool ha);
   void fanspeedToString(char *buf, size_t cap, const fanspeed_t speed);
   void swingvToString(char *buf, size_t cap, const swingv_t swingv);
   void swinghToString(char *buf, size_t cap, const swingh_t swingh);
  state_t getState(const ir_ac_ctx_t *ctx);
  state_t getStatePrev(const ir_ac_ctx_t *ctx);
  bool hasStateChanged(const ir_ac_ctx_t *ctx);

    #if SEND_AIRTON
  void airton(ir_send_ctx_t *sctx, AirtonProtocol *ac,
              const bool on, const opmode_t mode,
              const float degrees, const fanspeed_t fan,
              const swingv_t swingv, const bool turbo,
              const bool light, const bool econo, const bool filter,
              const int16_t sleep );
#endif
#if SEND_AIRWELL
  void airwell(ir_send_ctx_t *sctx, AirwellProtocol *ac,
               const bool on, const opmode_t mode, const float degrees,
               const fanspeed_t fan);
#endif
#if SEND_AMCOR
  void amcor(ir_send_ctx_t *sctx, AmcorProtocol *ac,
             const bool on, const opmode_t mode, const float degrees,
             const fanspeed_t fan);
#endif
#if SEND_ARGO
  void argo(ir_send_ctx_t *sctx, ArgoProtocol *ac,
            const bool on, const opmode_t mode, const float degrees,
            const fanspeed_t fan, const swingv_t swingv,
            const bool turbo, const int16_t sleep );
#endif
#if SEND_BOSCH144
  void bosch144(ir_send_ctx_t *sctx, Bosch144Protocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan,
              const bool quiet);
#endif
#if SEND_CARRIER_AC64
void carrier64(ir_send_ctx_t *sctx, CarrierProtocol *ac,
               const bool on, const opmode_t mode,
               const float degrees, const fanspeed_t fan,
               const swingv_t swingv, const int16_t sleep );
#endif
#if SEND_COOLIX
  void coolix(ir_send_ctx_t *sctx, CoolixProtocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan,
              const swingv_t swingv, const swingh_t swingh,
              const bool turbo, const bool light, const bool clean,
              const int16_t sleep );
#endif
#if SEND_CORONA_AC
  void corona(ir_send_ctx_t *sctx, CoronaProtocol *ac,
              const bool on, const opmode_t mode,
              const float degrees, const fanspeed_t fan,
              const swingv_t swingv, const bool econo);
#endif
#if SEND_DAIKIN
  void daikin(ir_send_ctx_t *sctx, DaikinESPProtocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan,
              const swingv_t swingv, const swingh_t swingh,
              const bool quiet, const bool turbo, const bool econo,
              const bool clean);
#endif
#if SEND_DAIKIN128
  void daikin128(ir_send_ctx_t *sctx, Daikin128Protocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv,
                 const bool quiet, const bool turbo, const bool light,
                 const bool econo, const int16_t sleep ,
                 const int16_t clock );
#endif
#if SEND_DAIKIN152
  void daikin152(ir_send_ctx_t *sctx, Daikin152Protocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv,
                 const bool quiet, const bool turbo, const bool econo);
#endif
#if SEND_DAIKIN160
  void daikin160(ir_send_ctx_t *sctx, Daikin160Protocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv);
#endif
#if SEND_DAIKIN176
  void daikin176(ir_send_ctx_t *sctx, Daikin176Protocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingh_t swingh);
#endif
#if SEND_DAIKIN2
  void daikin2(ir_send_ctx_t *sctx, Daikin2Protocol *ac,
               const bool on, const opmode_t mode,
               const float degrees, const fanspeed_t fan,
               const swingv_t swingv, const swingh_t swingh,
               const bool quiet, const bool turbo, const bool light,
               const bool econo, const bool filter, const bool clean,
               const bool beep, const int16_t sleep ,
               const int16_t clock );
#endif
#if SEND_DAIKIN216
void daikin216(ir_send_ctx_t *sctx, Daikin216Protocol *ac,
               const bool on, const opmode_t mode,
               const float degrees, const fanspeed_t fan,
               const swingv_t swingv, const swingh_t swingh,
               const bool quiet, const bool turbo);
#endif
#if SEND_DAIKIN64
  void daikin64(ir_send_ctx_t *sctx, Daikin64Protocol *ac,
                 const bool on, const opmode_t mode,
                 const float degrees, const fanspeed_t fan,
                 const swingv_t swingv,
                 const bool quiet, const bool turbo,
                 const int16_t sleep , const int16_t clock );
#endif
#if SEND_DELONGHI_AC
  void delonghiac(ir_send_ctx_t *sctx, DelonghiProtocol *ac,
                  const bool on, const opmode_t mode, const bool celsius,
                  const float degrees, const fanspeed_t fan,
                  const bool turbo, const int16_t sleep );
#endif
#if SEND_ECOCLIM
void ecoclim(ir_send_ctx_t *sctx, EcoclimProtocol *ac,
             const bool on, const opmode_t mode,
             const float degrees, const fanspeed_t fan,
             const int16_t sleep , const int16_t clock );
#endif
#if SEND_ELECTRA_AC
void electra(ir_send_ctx_t *sctx, ElectraProtocol *ac,
             const bool on, const opmode_t mode,
             const float degrees, const fanspeed_t fan,
             const swingv_t swingv,
             const swingh_t swingh, const bool turbo,
             const bool lighttoggle, const bool clean);
#endif
#if SEND_FUJITSU_AC
  void fujitsu(ir_send_ctx_t *sctx, FujitsuProtocol *ac, const fujitsu_ac_remote_model_t model,
               const bool on, const opmode_t mode,
               const bool celsius, const float degrees,
               const fanspeed_t fan,
               const swingv_t swingv, const swingh_t swingh,
               const bool quiet, const bool turbo, const bool econo,
               const bool filter, const bool clean, const int16_t sleep );
#endif
#if SEND_GOODWEATHER
  void goodweather(ir_send_ctx_t *sctx, GoodweatherProtocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees,
                   const fanspeed_t fan,
                   const swingv_t swingv,
                   const bool turbo, const bool light,
                   const int16_t sleep );
#endif
#if SEND_GREE
  void gree(ir_send_ctx_t *sctx, GreeProtocol *ac, const gree_ac_remote_model_t model,
            const bool on, const opmode_t mode, const bool celsius,
            const float degrees, const fanspeed_t fan,
            const swingv_t swingv, const swingh_t swingh,
            const bool turbo, const bool econo, const bool light,
            const bool clean, const int16_t sleep );
#endif
#if SEND_HAIER_AC
  void haier(ir_send_ctx_t *sctx, HaierProtocol *ac,
             const bool on, const opmode_t mode, const float degrees,
             const fanspeed_t fan, const swingv_t swingv,
             const bool filter, const int16_t sleep ,
             const int16_t clock );
#endif
#if SEND_HAIER_AC160
  void haier160(ir_send_ctx_t *sctx, HaierAc160Protocol *ac,
                const bool on, const opmode_t mode, const bool celsius,
                const float degrees, const fanspeed_t fan,
                const swingv_t swingv,
                const bool turbo, const bool quiet, const bool filter,
                const bool clean, const bool light, const bool prevlight,
                const int16_t sleep );
#endif
#if SEND_HAIER_AC176
  void haier176(ir_send_ctx_t *sctx, HaierAc176Protocol *ac, const haier_ac176_remote_model_t model,
                const bool on, const opmode_t mode, const bool celsius,
                const float degrees, const fanspeed_t fan,
                const swingv_t swingv, const swingh_t swingh,
                const bool turbo, const bool quiet, const bool filter,
                const int16_t sleep );
#endif
#if SEND_HAIER_AC_YRW02
  void haierYrwo2(ir_send_ctx_t *sctx, HaierAc176Protocol *ac,
                  const bool on, const opmode_t mode,
                  const bool celsius, const float degrees,
                  const fanspeed_t fan, const swingv_t swingv,
                  const swingh_t swingh, const bool turbo,
                  const bool quiet, const bool filter,
                  const int16_t sleep );
#endif
#if SEND_HITACHI_AC
  void hitachi(ir_send_ctx_t *sctx, HitachiProtocol *ac,
               const bool on, const opmode_t mode,
               const float degrees, const fanspeed_t fan,
               const swingv_t swingv, const swingh_t swingh);
#endif
#if SEND_HITACHI_AC1
  void hitachi1(ir_send_ctx_t *sctx, Hitachi1Protocol *ac, const hitachi_ac1_remote_model_t model,
                const bool on, const bool power_toggle,
                const opmode_t mode,
                const float degrees, const fanspeed_t fan,
                const swingv_t swingv, const swingh_t swingh,
                const bool swing_toggle, const int16_t sleep );
#endif
#if SEND_HITACHI_AC264
  void hitachi264(ir_send_ctx_t *sctx, HitachiAC264Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan);
#endif
#if SEND_HITACHI_AC296
  void hitachi296(ir_send_ctx_t *sctx, HitachiAC296Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan);
#endif
#if SEND_HITACHI_AC344
  void hitachi344(ir_send_ctx_t *sctx, Hitachi424Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv,
                  const swingh_t swingh);
#endif
#if SEND_HITACHI_AC424
  void hitachi424(ir_send_ctx_t *sctx, Hitachi424Protocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv);
#endif
#if SEND_KELON
  void kelon(ir_send_ctx_t *sctx, KelonProtocol *ac, const bool togglePower,
             const opmode_t mode, const int8_t dryGrade,
             const float degrees, const fanspeed_t fan,
             const bool toggleSwing, const bool superCool,
             const int16_t sleep);
#endif
#if SEND_KELVINATOR
  void kelvinator(ir_send_ctx_t *sctx, KelvinatorProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees, const fanspeed_t fan,
                  const swingv_t swingv, const swingh_t swingh,
                  const bool quiet, const bool turbo, const bool light,
                  const bool filter, const bool clean);
#endif
#if SEND_LG
  void lg(ir_send_ctx_t *sctx, LGProtocol *ac, const lg_ac_remote_model_t model,
          const bool on, const opmode_t mode,
          const float degrees, const fanspeed_t fan,
          const swingv_t swingv, const swingv_t swingv_prev,
          const swingh_t swingh, const bool light);
#endif
#if SEND_MIDEA
  void midea(ir_send_ctx_t *sctx, MideaProtocol *ac,
             const bool on, const opmode_t mode, const bool celsius,
             const float degrees, const fanspeed_t fan,
             const swingv_t swingv,
             const bool quiet, const bool quiet_prev, const bool turbo,
             const bool econo, const bool light, const bool clean,
             const int16_t sleep );
#endif
#if SEND_MIRAGE
  void mirage(ir_send_ctx_t *sctx, MirageProtocol *ac, const state_t state);
#endif
#if SEND_MITSUBISHI_AC
  void mitsubishi(ir_send_ctx_t *sctx, MitsubishiProtocol *ac,
                  const bool on, const opmode_t mode,
                  const float degrees,
                  const fanspeed_t fan, const swingv_t swingv,
                  const swingh_t swingh,
                  const bool quiet, const int16_t clock );
#endif
#if SEND_MITSUBISHI112
  void mitsubishi112(ir_send_ctx_t *sctx, Mitsubishi112Protocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv,
                     const swingh_t swingh,
                     const bool quiet);
#endif
#if SEND_MITSUBISHI136
  void mitsubishi136(ir_send_ctx_t *sctx, Mitsubishi136Protocol *ac,
                     const bool on, const opmode_t mode,
                     const float degrees, const fanspeed_t fan,
                     const swingv_t swingv, const bool quiet);
#endif
#if SEND_MITSUBISHIHEAVY
  void mitsubishiHeavy88(ir_send_ctx_t *sctx, MitsubishiHeavy88Protocol *ac,
                         const bool on, const opmode_t mode,
                         const float degrees, const fanspeed_t fan,
                         const swingv_t swingv,
                         const swingh_t swingh,
                         const bool turbo, const bool econo, const bool clean);
  void mitsubishiHeavy152(ir_send_ctx_t *sctx, MitsubishiHeavy152Protocol *ac,
                          const bool on, const opmode_t mode,
                          const float degrees, const fanspeed_t fan,
                          const swingv_t swingv,
                          const swingh_t swingh,
                          const bool quiet, const bool turbo, const bool econo,
                          const bool filter, const bool clean,
                          const int16_t sleep );
#endif
#if SEND_NEOCLIMA
  void neoclima(ir_send_ctx_t *sctx, NeoclimaProtocol *ac,
                const bool on, const opmode_t mode,
                const bool celsius, const float degrees,
                const fanspeed_t fan,
                const swingv_t swingv, const swingh_t swingh,
                const bool turbo, const bool econo, const bool light,
                const bool filter, const int16_t sleep );
#endif
#if SEND_PANASONIC_AC
  void panasonic(ir_send_ctx_t *sctx, PanasonicProtocol *ac, const panasonic_ac_remote_model_t model,
                 const bool on, const opmode_t mode, const float degrees,
                 const fanspeed_t fan,
                 const swingv_t swingv, const swingh_t swingh,
                 const bool quiet, const bool turbo, const bool filter,
                 const int16_t clock );
#endif
#if SEND_PANASONIC_AC32
  void panasonic32(ir_send_ctx_t *sctx, PanasonicAc32Protocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv, const swingh_t swingh);
#endif
#if SEND_RHOSS
  void rhoss(ir_send_ctx_t *sctx, RhossProtocol *ac,
                const bool on, const opmode_t mode, const float degrees,
                const fanspeed_t fan, const swingv_t swing);
#endif
#if SEND_SAMSUNG_AC
  void samsung(SamsungProtocol *ac, ir_send_ctx_t *sctx,
               const bool on, const opmode_t mode, const float degrees,
               const fanspeed_t fan,
               const swingv_t swingv, const swingh_t swingh,
               const bool quiet, const bool turbo, const bool econo,
               const bool light, const bool filter, const bool clean,
               const bool beep, const int16_t sleep ,
               const bool prevpower, const int16_t prevsleep,
               const bool forceextended);
#endif
#if SEND_SANYO_AC
  void sanyo(ir_send_ctx_t *sctx, SanyoProtocol *ac,
             const bool on, const opmode_t mode, const float degrees,
             const fanspeed_t fan, const swingv_t swingv,
             const bool beep, const int16_t sleep );
#endif
#if SEND_SANYO_AC88
  void sanyo88(ir_send_ctx_t *sctx, SanyoAc88Protocol *ac,
                   const bool on, const opmode_t mode,
                   const float degrees, const fanspeed_t fan,
                   const swingv_t swingv, const bool turbo,
                   const bool filter,
                   const int16_t sleep , const int16_t clock );
#endif
#if SEND_SHARP_AC
  void sharp(ir_send_ctx_t *sctx, SharpProtocol *ac, const sharp_ac_remote_model_t model,
             const bool on, const bool prev_power, const opmode_t mode,
             const float degrees, const fanspeed_t fan,
             const swingv_t swingv, const swingv_t swingv_prev,
             const bool turbo, const bool light,
             const bool filter, const bool clean);
#endif
#if SEND_TCL112AC
  void tcl112(ir_send_ctx_t *sctx, Tcl112Protocol *ac, const tcl_ac_remote_model_t model,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan,
              const swingv_t swingv, const swingh_t swingh,
              const bool quiet, const bool turbo, const bool light,
              const bool econo, const bool filter);
#endif
#if SEND_TECHNIBEL_AC
  void technibel(ir_send_ctx_t *sctx, TechnibelProtocol *ac,
            const bool on, const opmode_t mode, const bool celsius,
            const float degrees, const fanspeed_t fan,
            const swingv_t swingv, const int16_t sleep );
#endif
#if SEND_TECO
  void teco(ir_send_ctx_t *sctx, TecoProtocol *ac,
            const bool on, const opmode_t mode, const float degrees,
            const fanspeed_t fan, const swingv_t swingv,
            const bool light, const int16_t sleep );
#endif
#if SEND_TOSHIBA_AC
  void toshiba(ir_send_ctx_t *sctx, ToshibaProtocol *ac,
               const bool on, const opmode_t mode, const float degrees,
               const fanspeed_t fan, const swingv_t swingv,
               const bool turbo, const bool econo, const bool filter);
#endif
#if SEND_TROTEC
  void trotec(ir_send_ctx_t *sctx, TrotecProtocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan, const int16_t sleep );
#endif
#if SEND_TROTEC_3550
  void trotec3550(ir_send_ctx_t *sctx, Trotec3550Protocol *ac,
                  const bool on, const opmode_t mode,
                  const bool celsius, const float degrees,
                  const fanspeed_t fan, const swingv_t swingv);
#endif
#if SEND_TRUMA
  void truma(ir_send_ctx_t *sctx, TrumaProtocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan, const bool quiet);
#endif
#if SEND_VESTEL_AC
  void vestel(ir_send_ctx_t *sctx, VestelProtocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan, const swingv_t swingv,
              const bool turbo, const bool filter,
              const int16_t sleep , const int16_t clock ,
              const bool sendNormal);
#endif
#if SEND_VOLTAS
  void voltas(ir_send_ctx_t *sctx, VoltasProtocol *ac,
              const voltas_ac_remote_model_t model,
              const bool on, const opmode_t mode,
              const float degrees, const fanspeed_t fan,
              const swingv_t swingv, const swingh_t swingh,
              const bool turbo, const bool econo, const bool light,
              const int16_t sleep );
#endif
#if SEND_WHIRLPOOL_AC
  void whirlpool(ir_send_ctx_t *sctx, WhirlpoolProtocol *ac, const whirlpool_ac_remote_model_t model,
                 const bool on, const opmode_t mode, const float degrees,
                 const fanspeed_t fan, const swingv_t swingv,
                 const bool turbo, const bool light,
                 const int16_t sleep , const int16_t clock );
#endif
#if SEND_TRANSCOLD
  void transcold(ir_send_ctx_t *sctx, TranscoldProtocol *ac,
              const bool on, const opmode_t mode, const float degrees,
              const fanspeed_t fan,
              const swingv_t swingv, const swingh_t swingh);
#endif

  void resultAcToString(ir_ac_protocol_t *ac, char *buf, size_t cap, const decode_results * const results);
  bool decodeToState(ir_ac_protocol_t *ac, const decode_results *decode, state_t *result,
                     const state_t *prev);
  #endif
