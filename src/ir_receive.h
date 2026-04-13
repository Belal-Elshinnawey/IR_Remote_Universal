#ifndef IRRECV_H_
#define IRRECV_H_

#include "stdbool.h"
#include "stdint.h"
#include "stdlib.h"
#include "ir_Class.h"

#define kHeader  2
#define kFooter  2
#define kStartOffset  1
#define MS_TO_USEC(x) ((x) * 1000U)

#define kMarkExcess  50
#define kRawBuf  100
#define kRepeat  UINT64_MAX

#define kUnknownThreshold 6

#define kIdleState  2
#define kMarkState  3
#define kSpaceState  4
#define kStopState  5
#define kTolerance  25
#define  kUseDefTol  255
#define  kRawTick  2
#define RAWTICK kRawTick

#define kTimeoutMs  100
#define TIMEOUT_MS kTimeoutMs
#define kMaxTimeoutMs  (kRawTick * (UINT16_MAX / MS_TO_USEC(1)))
#define kDefaultTimeoutUs  MS_TO_USEC(kTimeoutMs)

#define kFnvPrime32  16777619UL
#define  kFnvBasis32 2166136261UL

#ifndef GETBITS64
#define GETBITS64(data, offset, size) \
    (((data) & (((uint64_t)UINT64_MAX >> (64 - (size))) << (offset))) >> \
     (offset))
#endif

typedef int (*ir_recv_hal_fn)(uint16_t *raw_buffer, uint16_t buffer_size,
                              uint16_t *out_length, uint32_t timeout_ms,
                              void *user_ctx);

typedef struct ir_recv_ctx ir_recv_ctx_t;

void ir_set_recv_hal(ir_recv_ctx_t *rctx, ir_recv_hal_fn fn, void *user_ctx);

bool ir_recv_pull(ir_recv_ctx_t *rctx, uint16_t *raw_buffer,
                  uint16_t buffer_size, uint16_t *out_length,
                  uint32_t timeout_ms);

uint64_t reverseBits(uint64_t input, uint16_t nbits);

#define kStateSizeMax  53U

typedef struct {
  uint8_t recvpin;
  uint8_t rcvstate;
  uint16_t timer;
  uint16_t bufsize;
  uint16_t *rawbuf;

  uint16_t rawlen;
  uint8_t overflow;
  uint8_t timeout;
} irparams_t;

struct ir_recv_ctx {
    irparams_t params;
    irparams_t *params_save;
    uint8_t tolerance;
    uint16_t unknown_threshold;
    ir_recv_hal_fn recv_hal;
    void *hal_ctx;
};

typedef struct {
  bool success;
  uint64_t data;
  uint16_t used;
} match_result_t;

struct decode_results {
  decode_type_t decode_type;
  union {
    struct {
      uint64_t value;
      uint32_t address;
      uint32_t command;
    };
    uint8_t state[kStateSizeMax];
  } ;
  uint16_t bits;
  volatile uint16_t *rawbuf;
  uint16_t rawlen;
  bool overflow;
  bool repeat;
};

void  IRrecv(ir_recv_ctx_t *rctx, const uint16_t recvpin, uint16_t *rawbuf,
               const uint16_t bufsize, const uint8_t timeout);
  void setTolerance(ir_recv_ctx_t *rctx, const uint8_t percent);
  uint8_t getTolerance(const ir_recv_ctx_t *rctx);
  bool decode(ir_recv_ctx_t *rctx, decode_results *results, irparams_t *save,
              uint8_t max_skip, uint16_t noise_floor);
  void resume(ir_recv_ctx_t *rctx);
  uint16_t getBufSize(const ir_recv_ctx_t *rctx);
  void setUnknownThreshold(ir_recv_ctx_t *rctx, const uint16_t length);
  bool match(const uint32_t measured, const uint32_t desired,
             const uint8_t local_tolerance,
             const uint16_t delta);
  bool matchMark(const uint32_t measured, const uint32_t desired,
                 const uint8_t tolerance,
                 const int16_t excess);
  bool matchMarkRange(const uint32_t measured, const uint32_t desired,
                      const uint16_t range,
                      const int16_t excess);
  bool matchSpace(const uint32_t measured, const uint32_t desired,
                  const uint8_t tolerance,
                  const int16_t excess);
  bool matchSpaceRange(const uint32_t measured, const uint32_t desired,
                       const uint16_t range,
                       const int16_t excess);

  uint8_t _validTolerance(const uint8_t percentage,
                          const uint8_t default_tolerance);
  void copyIrParams(volatile irparams_t *src, irparams_t *dst);
  uint16_t compare(const uint16_t oldval, const uint16_t newval);
  uint32_t ticksLow(const uint32_t usecs,
                    const uint8_t tolerance,
                    const uint16_t delta);
  uint32_t ticksHigh(const uint32_t usecs,
                     const uint8_t tolerance,
                     const uint16_t delta);
  bool matchAtLeast(const uint32_t measured, const uint32_t desired,
                    const uint8_t tolerance,
                    const uint16_t delta,
                    const uint32_t timeout_us);
  uint16_t _matchGeneric(volatile uint16_t *data_ptr,
                         uint64_t *result_bits_ptr,
                         uint8_t *result_ptr,
                         const bool use_bits,
                         const uint16_t remaining,
                         const uint16_t required,
                         const uint16_t hdrmark,
                         const uint32_t hdrspace,
                         const uint16_t onemark,
                         const uint32_t onespace,
                         const uint16_t zeromark,
                         const uint32_t zerospace,
                         const uint16_t footermark,
                         const uint32_t footerspace,
                         const bool atleast,
                         const uint8_t tolerance,
                         const int16_t excess,
                         const bool MSBfirst);
  match_result_t matchData(volatile uint16_t *data_ptr, const uint16_t nbits,
                           const uint16_t onemark, const uint32_t onespace,
                           const uint16_t zeromark, const uint32_t zerospace,
                           const uint8_t tolerance,
                           const int16_t excess,
                           const bool MSBfirst,
                           const bool expectlastspace);
  uint16_t matchBytes(volatile uint16_t *data_ptr, uint8_t *result_ptr,
                      const uint16_t remaining, const uint16_t nbytes,
                      const uint16_t onemark, const uint32_t onespace,
                      const uint16_t zeromark, const uint32_t zerospace,
                      const uint8_t tolerance,
                      const int16_t excess,
                      const bool MSBfirst,
                      const bool expectlastspace);
  uint16_t matchGeneric64(volatile uint16_t *data_ptr,
                        uint64_t *result_ptr,
                        const uint16_t remaining, const uint16_t nbits,
                        const uint16_t hdrmark, const uint32_t hdrspace,
                        const uint16_t onemark, const uint32_t onespace,
                        const uint16_t zeromark, const uint32_t zerospace,
                        const uint16_t footermark, const uint32_t footerspace,
                        const bool atleast,
                        const uint8_t tolerance,
                        const int16_t excess,
                        const bool MSBfirst);
  uint16_t matchGeneric8(volatile uint16_t *data_ptr, uint8_t *result_ptr,
                        const uint16_t remaining, const uint16_t nbits,
                        const uint16_t hdrmark, const uint32_t hdrspace,
                        const uint16_t onemark, const uint32_t onespace,
                        const uint16_t zeromark, const uint32_t zerospace,
                        const uint16_t footermark,
                        const uint32_t footerspace,
                        const bool atleast,
                        const uint8_t tolerance,
                        const int16_t excess,
                        const bool MSBfirst);
  uint16_t matchGenericConstBitTime(volatile uint16_t *data_ptr,
                                    uint64_t *result_ptr,
                                    const uint16_t remaining,
                                    const uint16_t nbits,
                                    const uint16_t hdrmark,
                                    const uint32_t hdrspace,
                                    const uint16_t one,
                                    const uint32_t zero,
                                    const uint16_t footermark,
                                    const uint32_t footerspace,
                                    const bool atleast,
                                    const uint8_t tolerance,
                                    const int16_t excess,
                                    const bool MSBfirst);
  uint16_t matchManchesterData(volatile const uint16_t *data_ptr,
                               uint64_t *result_ptr,
                               const uint16_t remaining,
                               const uint16_t nbits,
                               const uint16_t half_period,
                               const uint16_t starting_balance,
                               const uint8_t tolerance,
                               const int16_t excess,
                               const bool MSBfirst,
                               const bool GEThomas);
  uint16_t matchManchester(volatile const uint16_t *data_ptr,
                           uint64_t *result_ptr,
                           const uint16_t remaining,
                           const uint16_t nbits,
                           const uint16_t hdrmark,
                           const uint32_t hdrspace,
                           const uint16_t clock_period,
                           const uint16_t footermark,
                           const uint32_t footerspace,
                           const bool atleast,
                           const uint8_t tolerance,
                           const int16_t excess,
                           const bool MSBfirst,
                           const bool GEThomas);
  void crudeNoiseFilter(const ir_recv_ctx_t *rctx, decode_results *results,
                        const uint16_t floor);
  bool decodeHash(const ir_recv_ctx_t *rctx, decode_results *results);
  bool decodeVoltas(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict);
  bool decodeNEC(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);
  bool decodeArgo(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);
  bool decodeArris(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);
  bool decodeSony(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict);

  bool decodeSanyoLC7461(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict);
  bool decodeSanyoAc(decode_results *results,
                     uint16_t offset,
                     const uint16_t nbits,
                     const bool strict);
  bool decodeSanyoAc88(decode_results *results,
                       uint16_t offset,
                       const uint16_t nbits,
                       const bool strict);
  bool decodeSanyoAc152(decode_results *results,
                        uint16_t offset,
                        const uint16_t nbits,
                        const bool strict);
  bool decodeMitsubishi(decode_results *results, uint16_t offset,
                        const uint16_t nbits,
                        const bool strict);
  bool decodeMitsubishi2(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict);
  bool decodeMitsubishiAC(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict);
  bool decodeMitsubishi136(decode_results *results,
                           uint16_t offset,
                           const uint16_t nbits,
                           const bool strict);
  bool decodeMitsubishi112(decode_results *results,
                           uint16_t offset,
                           const uint16_t nbits,
                           const bool strict);
  bool decodeMitsubishiHeavy(decode_results *results,
                             uint16_t offset,
                             const uint16_t nbits,
                             const bool strict);
  int16_t getRClevel(decode_results *results, uint16_t *offset, uint16_t *used,
                     uint16_t bitTime, const uint8_t tolerance,
                     const int16_t excess,
                     const uint16_t delta, const uint8_t maxwidth);
  bool decodeRC5(decode_results *results, uint16_t offset,
                 const uint16_t nbits,
                 const bool strict);
  bool decodeRC6(decode_results *results, uint16_t offset,
                 const uint16_t nbits,
                 const bool strict);
  bool decodeRCMM(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict);
  bool decodePanasonic(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict,
                       const uint32_t manufacturer);
  bool decodeLG(decode_results *results, uint16_t offset,
                const uint16_t nbits,
                const bool strict);
  bool decodeInax(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict);
  bool decodeJVC(decode_results *results, uint16_t offset,
                 const uint16_t nbits,
                 const bool strict);
  bool decodeSAMSUNG(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeSamsung36(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeSamsungAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeWhynter(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeCOOLIX(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeCoolix48(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeDenon(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict );
  bool decodeDISH(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict );
  bool decodeSharp(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict, const bool expansion);
  bool decodeSharpAc(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeAiwaRCT501(decode_results *results, uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeNikai(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict );
  bool decodeMagiQuest(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeKelvinator(decode_results *results, uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeDaikin(decode_results *results, uint16_t offset ,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeDaikin64(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeDaikin128(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeDaikin152(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict);
  bool decodeDaikin160(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeDaikin176(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeDaikin2(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeDaikin200(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeDaikin216(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeDaikin312(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeToshibaAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeTrotec(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict);
  bool decodeTrotec3550(decode_results *results, uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeMidea(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict );
  bool decodeMidea24(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeFujitsuAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeLasertag(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeMilestag2(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict);
  bool decodeCarrierAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeCarrierAC40(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict );
  bool decodeCarrierAC64(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict );
  bool decodeCarrierAC128(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict );
  bool decodeGoodweather(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict);
  bool decodeGree(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict );
  bool decodeHaierAC(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeHaierACYRW02(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict );
  bool decodeHaierAC160(decode_results *results,
                        uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeHaierAC176(decode_results *results,
                        uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeHitachiAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict, const bool MSBfirst );

  bool decodeHitachiAC1(decode_results *results, uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeHitachiAc3(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict );
  bool decodeHitachiAc296(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict );
  bool decodeHitachiAc424(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict );
  bool decodeGICable(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict);
  bool decodeWhirlpoolAC(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict);
  bool decodeLutron(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeElectraAC(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodePanasonicAC(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict );
  bool decodePanasonicAC32(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict);
  bool decodePioneer(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeMWM(decode_results *results, uint16_t offset,
                 const uint16_t nbits,
                 const bool strict);
  bool decodeVestelAc(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict);
  bool decodeTeco(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict);
  bool decodeLegoPf(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict);
  bool decodeNeoclima(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeAmcor(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict );
  bool decodeEpson(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict );
  bool decodeSymphony(decode_results *results, uint16_t offset,
                   const uint16_t nbits,
                   const bool strict);
  bool decodeAirwell(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict);
  bool decodeDelonghiAc(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeDoshisha(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeMultibrackets(decode_results *results,
                           uint16_t offset,
                           const uint16_t nbits,
                           const bool strict );
  bool decodeTechnibelAc(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits,
                         const bool strict );
  bool decodeCoronaAc(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeZepeal(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeMetz(decode_results *results, uint16_t offset,
                  const uint16_t nbits,
                  const bool strict);
  bool decodeTranscold(decode_results *results, uint16_t offset,
                       const uint16_t nbits,
                       const bool strict );
  bool decodeMirage(decode_results *results,
                    uint16_t offset,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeElitescreens(decode_results *results,
                          uint16_t offset,
                          const uint16_t nbits,
                          const bool strict );
  bool decodeEcoclim(decode_results *results, uint16_t offset,
                     const uint16_t nbits,
                     const bool strict );
  bool decodeXmp(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict );
  bool decodeTruma(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict );
  bool decodeTeknopoint(decode_results *results, uint16_t offset,
                        const uint16_t nbits,
                        const bool strict );
  bool decodeKelon(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict );
  bool decodeKelon168(decode_results *results, uint16_t offset,
                      const uint16_t nbits,
                      const bool strict );
  bool decodeBose(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict );
  bool decodeRhoss(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict );
  bool decodeAirton(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeToto(decode_results *results, uint16_t offset,
                    const uint16_t nbits,
                    const bool strict );
  bool decodeClimaButler(decode_results *results,
                         uint16_t offset,
                         const uint16_t nbits ,
                         const bool strict );
  bool decodeTcl96Ac(decode_results *results,
                     uint16_t offset,
                     const uint16_t ,
                     const bool strict );
  bool decodeBosch144(decode_results *results,
                      uint16_t offset,
                      const uint16_t nbits,
                      const bool strict);

#endif
