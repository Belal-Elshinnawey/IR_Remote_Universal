#ifndef IRUTILS_H_
#define IRUTILS_H_

#define __STDC_LIMIT_MACROS
#include <stdint.h>
#include <stddef.h>
#include "stdbool.h"
#include "ir_receive.h"

#ifndef MAX
#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#endif

#ifndef MIN
#define MIN(x, y) (((x) < (y)) ? (x) : (y))
#endif
#define kNibbleSize  4U
#define kLowNibble  0U
#define kHighNibble 4U
#define kModeBitsSize  3U
uint64_t reverseBits(uint64_t input, uint16_t nbits);
void uint64ToString(char *buf, size_t cap, uint64_t input, uint8_t base);
void int64ToString(char *buf, size_t cap, int64_t input, uint8_t base);
void typeToString(char *buf, size_t cap, const decode_type_t protocol,
                    const bool isRepeat);
void resultToTimingInfo(char *output, size_t cap, const decode_results * const results);
void  resultToHumanReadableBasic(char *buf, size_t cap, const decode_results * const results);
void resultToHexidecimal(char *buf, size_t cap, const decode_results * const result);
bool hasACState(const decode_type_t protocol);
uint16_t getCorrectedRawLength(const decode_results * const results);
uint16_t *resultToRawArray(const decode_results * const decode, uint16_t *buf, size_t cap);
uint8_t sumBytes8(const uint8_t * const start, const uint16_t length,
                 const uint8_t init);
uint8_t xorBytes(const uint8_t * const start, const uint16_t length,
                 const uint8_t init);
uint16_t countBits64(const uint64_t data, const uint8_t length,
                   const bool ones, const uint16_t init);
uint16_t countBits8(const uint8_t * const start, const uint16_t length,
                   const bool ones, const uint16_t init);
uint64_t invertBits(const uint64_t data, const uint16_t nbits);
decode_type_t strToDecodeType(const char *str);
float celsiusToFahrenheit(const float deg);
float fahrenheitToCelsius(const float deg);

  void addBoolToString(char *buf, size_t cap, const bool value, const char *  label,
                         const bool precomma);
  void addToggleToString(char *buf, size_t cap, const bool toggle, const char *  label,
                           const bool precomma);
  void  addIntToString(char *buf, size_t cap, const uint16_t value, const char *  label,
                        const bool precomma);
  void addSignedIntToString(char *buf, size_t cap, const int16_t value, const char *  label,
                              const bool precomma);
  void modelToStr(char *buf, size_t cap, const decode_type_t protocol, const int16_t model);
  void addModelToString(char *buf, size_t cap, const decode_type_t protocol, const int16_t model,
                          const bool precomma);
  void addLabeledString(char *buf, size_t cap, const char * value, const char * label,
                          const bool precomma);
  void addTempToString(char *buf, size_t cap, const uint16_t degrees, const bool celsius,
                         const bool precomma);
  void addTempFloatToString(char *buf, size_t cap, const float degrees, const bool celsius,
                              const bool precomma);
  void addModeToString(char *buf, size_t cap, const uint8_t mode, const uint8_t automatic,
                         const uint8_t cool, const uint8_t heat,
                         const uint8_t dry, const uint8_t fan);
  void addFanToString(char *buf, size_t cap, const uint8_t speed, const uint8_t high,
                        const uint8_t low, const uint8_t automatic,
                        const uint8_t quiet, const uint8_t medium,
                        const uint8_t maximum);
  void addSwingHToString(char *buf, size_t cap, const uint8_t position, const uint8_t automatic,
                           const uint8_t maxleft, const uint8_t left,
                           const uint8_t middle,
                           const uint8_t right, const uint8_t maxright,
                           const uint8_t off,
                           const uint8_t leftright, const uint8_t rightleft,
                           const uint8_t threed, const uint8_t wide);
  void addSwingVToString(char *buf, size_t cap, const uint8_t position, const uint8_t automatic,
                           const uint8_t highest, const uint8_t high,
                           const uint8_t uppermiddle,
                           const uint8_t middle,
                           const uint8_t lowermiddle,
                           const uint8_t low, const uint8_t lowest,
                           const uint8_t off, const uint8_t swing,
                           const uint8_t breeze, const uint8_t circulate);
  void addDayToString(char *buf, size_t cap, const uint8_t day_of_week, const int8_t offset,
                        const bool precomma);
  void msToString(char *buf, size_t cap, uint32_t const msecs);
  void minsToString(char *buf, size_t cap, const uint16_t mins);
  uint8_t sumNibbles8(const uint8_t * const start, const uint16_t length,
                     const uint8_t init);
  uint8_t sumNibbles64(const uint64_t data, const uint8_t count,
                     const uint8_t init, const bool nibbleonly);
  uint16_t sumBytes64(const uint64_t data, const uint8_t count,
                    const uint8_t init, const bool byteonly);
  uint8_t bcdToUint8(const uint8_t bcd);
  uint8_t uint8ToBcd(const uint8_t integer);
  bool getBit64(const uint64_t data, const uint8_t position,
              const uint8_t size);
  bool getBit8(const uint8_t data, const uint8_t position);
#define GETBIT8(a, b) ((a) & ((uint8_t)1 << (b)))
#define GETBIT16(a, b) ((a) & ((uint16_t)1 << (b)))
#define GETBIT32(a, b) ((a) & ((uint32_t)1 << (b)))
#define GETBIT64(a, b) ((a) & ((uint64_t)1 << (b)))
#define GETBITS8(data, offset, size) (((data) & (((uint8_t)UINT8_MAX >> (8 - (size))) << (offset))) >> (offset))
#define GETBITS16(data, offset, size) \
    (((data) & (((uint16_t)UINT16_MAX >> (16 - (size))) << (offset))) >> \
     (offset))
#define GETBITS32(data, offset, size) \
    (((data) & (((uint32_t)UINT32_MAX >> (32 - (size))) << (offset))) >> \
     (offset))
#define GETBITS64(data, offset, size) \
    (((data) & (((uint64_t)UINT64_MAX >> (64 - (size))) << (offset))) >> \
     (offset))
  uint64_t setBit64(const uint64_t data, const uint8_t position,
                  const bool on, const uint8_t size);
  uint8_t setBit8(const uint8_t data, const uint8_t position,
                 const bool on);
  void setBit8PTR(uint8_t * const data, const uint8_t position,
              const bool on);
  void setBit32PTR(uint32_t * const data, const uint8_t position,
              const bool on);
  void setBit64PTR(uint64_t * const data, const uint8_t position,
              const bool on);
  void setBits8(uint8_t * const dst, const uint8_t offset, const uint8_t nbits,
               const uint8_t data);
  void setBits32(uint32_t * const dst, const uint8_t offset, const uint8_t nbits,
               const uint32_t data);
  void setBits64(uint64_t * const dst, const uint8_t offset, const uint8_t nbits,
               const uint64_t data);
  uint8_t * invertBytePairs(uint8_t *ptr, const uint16_t length);
  bool checkInvertedBytePairs(const uint8_t * const ptr, const uint16_t length);
  uint8_t lowLevelSanityCheck(void);
#endif
