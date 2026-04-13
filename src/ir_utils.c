#include "ir_utils.h"
#include "stdio.h"
#include "irtext.h"
#include <stdio.h>
#include <string.h>
#include "strings.h"
#include "stddef.h"
#include <stdint.h>
#include "irtext.h"
#include "ir_Class.h"
#include "ir_Send.h"

uint64_t reverseBits(uint64_t input, uint16_t nbits) {
  if (nbits <= 1) {
      return input;
  }

  nbits = MIN(nbits, (uint16_t)(sizeof(input) * 8));
  uint64_t output = 0;
  for (uint16_t i = 0; i < nbits; i++) {
    output <<= 1;
    output |= (input & 1);
    input >>= 1;
  }

  return (input << nbits) | output;
}

void uint64ToString(char *buf, size_t cap, uint64_t input, uint8_t base) {
  if(!input){
    strncat(buf, "0", cap - strlen(buf) - 1);
    return;
  }
    int charcount = 0;
    uint64_t temp_input = input;

  if (base < 2) {
      base = 10;
  }

  if (base > 36) {
      base = 10;
  }

  while (temp_input){
      temp_input /= base;
      charcount++;
  }

  char temp_str[65];
  int i = 0;

  while(input){
    char c = input % base;
    input /= base;
    if (c < 10) {
      c += '0';
    }
    else {
      c += 'A' - 10;
    }
    temp_str[i]=c;
    i++;
  }
  temp_str[i] = '\0';

  size_t pos = strlen(buf);
  for(int k = charcount-1; k >=0 && pos < cap - 1; k--){
      buf[pos] = temp_str[k];
      pos++;
  }
  buf[pos] = '\0';
}

void  int64ToString(char *buf, size_t cap, int64_t input, uint8_t base) {
  if (input < 0) {
    uint64ToString(buf, cap, -input, base);
  }
  uint64ToString(buf, cap, input, base);
}

decode_type_t strToDecodeType(const char * const str) {
  for (uint16_t i = 0; i <= kLastDecodeType; i++) {
    if (strcasecmp(str, kAllProtocolNamesStr[i])==0) {
        return (decode_type_t)i;
    }
  }

  char string_val[64];
  string_val[0] = '\0';
  typeToString(string_val, sizeof(string_val), (decode_type_t)atoi(str), false);
  decode_type_t result = strToDecodeType(string_val);
  if (result > 0) {
    return result;
  }
  return UNKNOWN;
}

void typeToString(char *buf, size_t cap, const decode_type_t protocol, const bool isRepeat) {
  if (protocol > kLastDecodeType || protocol == UNKNOWN) {
    strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
  } else {
    strncat(buf, kAllProtocolNamesStr[protocol], cap - strlen(buf) - 1);
  }
}

bool hasACState(const decode_type_t protocol) {
  switch (protocol) {

    case AMCOR:
    case ARGO:
    case BOSCH144:
    case CARRIER_AC128:
    case CORONA_AC:
    case DAIKIN:
    case DAIKIN128:
    case DAIKIN152:
    case DAIKIN160:
    case DAIKIN176:
    case DAIKIN2:
    case DAIKIN200:
    case DAIKIN216:
    case DAIKIN312:
    case ELECTRA_AC:
    case FUJITSU_AC:
    case GREE:
    case HAIER_AC:
    case HAIER_AC_YRW02:
    case HAIER_AC160:
    case HAIER_AC176:
    case HITACHI_AC:
    case HITACHI_AC1:
    case HITACHI_AC2:
    case HITACHI_AC3:
    case HITACHI_AC264:
    case HITACHI_AC296:
    case HITACHI_AC344:
    case HITACHI_AC424:
    case KELON168:
    case KELVINATOR:
    case MIRAGE:
    case MITSUBISHI136:
    case MITSUBISHI112:
    case MITSUBISHI_AC:
    case MITSUBISHI_HEAVY_88:
    case MITSUBISHI_HEAVY_152:
    case MWM:
    case NEOCLIMA:
    case PANASONIC_AC:
    case RHOSS:
    case SAMSUNG_AC:
    case SANYO_AC:
    case SANYO_AC88:
    case SANYO_AC152:
    case SHARP_AC:
    case TCL96AC:
    case TCL112AC:
    case TEKNOPOINT:
    case TOSHIBA_AC:
    case TROTEC:
    case TROTEC_3550:
    case VOLTAS:
    case WHIRLPOOL_AC:
      return true;
    default:
      return false;
  }
}

uint16_t getCorrectedRawLength(const decode_results * const results) {
  uint16_t extended_length = results->rawlen - 1;
  for (uint16_t i = 0; i < results->rawlen - 1; i++) {
    uint32_t usecs = results->rawbuf[i] * kRawTick;

    extended_length += (usecs / (UINT16_MAX + 1)) * 2;
  }
  return extended_length;
}

void resultToTimingInfo(char *buf, size_t cap, const decode_results * const results) {
  strncat(buf, "Raw Timing[", cap - strlen(buf) - 1);
  uint64ToString(buf, cap, results->rawlen - 1, 10);
  strncat(buf, "]:\n", cap - strlen(buf) - 1);
  for (uint16_t i = 1; i < results->rawlen; i++) {
    if (i % 2 == 0){
      strncat(buf, kDashStr, cap - strlen(buf) - 1);
    }
    else{
      strncat(buf, "   +", cap - strlen(buf) - 1);
    }
    char value[16];
    value[0] = '\0';
    uint64ToString(value, sizeof(value), results->rawbuf[i] * kRawTick, 10);

    while (strlen(value) < 6){
      strncat(value, " ", sizeof(value) - strlen(value) - 1);
    }
    strncat(buf, value, cap - strlen(buf) - 1);
    if (i < results->rawlen - 1){
      strncat(buf, kCommaSpaceStr, cap - strlen(buf) - 1);
    }

    if (!(i % 8)){
      strncat(buf, "\n", cap - strlen(buf) - 1);
    }
  }
  strncat(buf, "\n", cap - strlen(buf) - 1);
}

void resultToHexidecimal(char *buf, size_t cap, const decode_results * const result) {
  if (hasACState(result->decode_type)) {
    for (uint16_t i = 0; result->bits > i * 8; i++) {
      if (result->state[i] < 0x10){
        strncat(buf, "0", cap - strlen(buf) - 1);
      }
      uint64ToString(buf, cap, result->state[i], 16);
    }
  } else {
    uint64ToString(buf, cap, result->value, 16);
  }
}

void  resultToHumanReadableBasic(char *buf, size_t cap, const decode_results * const results) {
  strncat(buf, kProtocolStr, cap - strlen(buf) - 1);
  strncat(buf, "  : ", cap - strlen(buf) - 1);

  typeToString(buf, cap, results->decode_type, results->repeat);
  strncat(buf, "\n", cap - strlen(buf) - 1);

  strncat(buf, kCodeStr, cap - strlen(buf) - 1);
  strncat(buf, "      : ", cap - strlen(buf) - 1);

  resultToHexidecimal(buf, cap, results);

  strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);

  uint64ToString(buf, cap, results->bits, 10);

  strncat(buf, " ", cap - strlen(buf) - 1);
  strncat(buf, kBitsStr, cap - strlen(buf) - 1);
  strncat(buf, ")\n", cap - strlen(buf) - 1);
}

uint16_t* resultToRawArray(const decode_results * const decode, uint16_t *buf, size_t cap) {
  uint16_t needed = getCorrectedRawLength(decode);
  if (needed > cap) {
      return NULL;
  }

  uint16_t pos = 0;
  for (uint16_t i = 1; i < decode->rawlen; i++) {
    uint32_t usecs = decode->rawbuf[i] * kRawTick;
    while (usecs > UINT16_MAX) {
      if (pos >= cap) {
          return NULL;
      }
      buf[pos++] = UINT16_MAX;
      if (pos >= cap) {
          return NULL;
      }
      buf[pos++] = 0;
      usecs -= UINT16_MAX;
    }
    if (pos >= cap) {
        return NULL;
    }
    buf[pos++] = usecs;
  }
  return buf;
}

uint8_t sumBytes8(const uint8_t * const start, const uint16_t length,
                 const uint8_t init) {
  uint8_t checksum = init;
  const uint8_t *ptr;
  for (ptr = start; ptr - start < length; ptr++) {
      checksum += *ptr;
  }
  return checksum;
}

uint8_t xorBytes(const uint8_t * const start, const uint16_t length,
                 const uint8_t init) {
  uint8_t checksum = init;
  const uint8_t *ptr;
  for (ptr = start; ptr - start < length; ptr++) {
      checksum ^= *ptr;
  }
  return checksum;
}

uint16_t countBits8(const uint8_t * const start, const uint16_t length,
                   const bool ones, const uint16_t init) {
    uint16_t count = init;
  for (uint16_t offset = 0; offset < length; offset++) {
    for (uint8_t currentbyte = *(start + offset);currentbyte; currentbyte = currentbyte >> 1){
      if (currentbyte & 1) {
          count++;
      }
    }
  }
  if (ones || length == 0) {
    return count;
  }
  else {
    return (length * 8) - count;
  }
}

uint16_t countBits64(const uint64_t data, const uint8_t length, const bool ones,
                   const uint16_t init) {
  uint16_t count = init;
  uint8_t bitsSoFar = length;
  for (uint64_t remainder = data; remainder && bitsSoFar;
       remainder >>= 1, bitsSoFar--) {
      if (remainder & 1) {
          count++;
      }
  }
  if (ones || length == 0) {
    return count;
  }
  else {
    return length - count;
  }
}

uint64_t invertBits(const uint64_t data, const uint16_t nbits) {

  if (nbits == 0) {
      return data;
  }
  uint64_t result = ~data;

  if (nbits >= sizeof(data) * 8) {
      return result;
  }

  return (result & ((1ULL << nbits) - 1));
}

float celsiusToFahrenheit(const float deg) { return (deg * 9.0f) / 5.0f + 32.0f; }

float fahrenheitToCelsius(const float deg) { return (deg - 32.0f) * 5.0f / 9.0f; }

  void addLabeledString(char *buf, size_t cap, const char * value, const char * label,
                          const bool precomma) {
    if (precomma) {
      strncat(buf, kCommaSpaceStr, cap - strlen(buf) - 1);
    }
    strncat(buf, label, cap - strlen(buf) - 1);
    strncat(buf, kColonSpaceStr, cap - strlen(buf) - 1);
    strncat(buf, value, cap - strlen(buf) - 1);
  }

  void addBoolToString(char *buf, size_t cap, const bool value, const char *  label,
                         const bool precomma) {
    addLabeledString(buf, cap, value ? kOnStr : kOffStr, label, precomma);
  }

  void addToggleToString(char *buf, size_t cap, const bool toggle, const char *  label,
                           const bool precomma) {
    addLabeledString(buf, cap, toggle ? kToggleStr : kDashStr, label, precomma);
  }

  void  addIntToString(char *buf, size_t cap, const uint16_t value, const char *  label,
                        const bool precomma) {
    char int_str[16];
    int_str[0] = '\0';
    uint64ToString(int_str, sizeof(int_str), value, 10);
    addLabeledString(buf, cap, int_str, label, precomma);
  }

  void addSignedIntToString(char *buf, size_t cap, const int16_t value, const char *  label,
                              const bool precomma) {
    char int_str[16];
    int_str[0] = '\0';
    int64ToString(int_str, sizeof(int_str), value, 10);
    addLabeledString(buf, cap, int_str, label, precomma);
  }

  void modelToStr(char *buf, size_t cap, const decode_type_t protocol, const int16_t model) {
    switch (protocol) {
      case FUJITSU_AC:
        switch (model) {
          case ARRAH2E:
            strncat(buf, kArrah2eStr, cap - strlen(buf) - 1);
            return;
          case ARDB1:
            strncat(buf, kArdb1Str, cap - strlen(buf) - 1);
            return;
          case ARREB1E:
            strncat(buf, kArreb1eStr, cap - strlen(buf) - 1);
            return;
          case ARJW2:
            strncat(buf, kArjw2Str, cap - strlen(buf) - 1);
            return;
          case ARRY4:
            strncat(buf, kArry4Str, cap - strlen(buf) - 1);
            return;
          case ARREW4E:
            strncat(buf, kArrew4eStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  GREE:
        switch (model) {
          case  YAW1F:
            strncat(buf, kArreb1eStr, cap - strlen(buf) - 1);
            return;
          case  YBOFB:
            strncat(buf, kYbofbStr, cap - strlen(buf) - 1);
            return;
          case  YX1FSF:
            strncat(buf, kYx1fsfStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  HAIER_AC176:
        switch (model) {
          case  V9014557_A:
            strncat(buf, kV9014557AStr, cap - strlen(buf) - 1);
            return;
          case  V9014557_B:
            strncat(buf, kV9014557BStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  HITACHI_AC1:
        switch (model) {
          case  R_LT0541_HTA_A:
            strncat(buf, kRlt0541htaaStr, cap - strlen(buf) - 1);
            return;
          case  R_LT0541_HTA_B:
            strncat(buf, kRlt0541htabStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  LG:
      case  LG2:
        switch (model) {
          case  GE6711AR2853M:
            strncat(buf, kGe6711ar2853mStr, cap - strlen(buf) - 1);
            return;
          case  AKB75215403:
            strncat(buf, kAkb75215403Str, cap - strlen(buf) - 1);
            return;
          case  AKB74955603:
            strncat(buf, kAkb74955603Str, cap - strlen(buf) - 1);
            return;
          case  AKB73757604:
            strncat(buf, kAkb73757604Str, cap - strlen(buf) - 1);
            return;
          case  LG6711A20083V:
            strncat(buf, kLg6711a20083vStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  MIRAGE:
        switch (model) {
          case  KKG9AC1:
            strncat(buf, kKkg9ac1Str, cap - strlen(buf) - 1);
            return;
          case  KKG29AC1:
            strncat(buf, kKkg29ac1Str, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  PANASONIC_AC:
        switch (model) {
          case  kPanasonicLke:
            strncat(buf, kLkeStr, cap - strlen(buf) - 1);
            return;
          case  kPanasonicNke:
            strncat(buf, kNkeStr, cap - strlen(buf) - 1);
            return;
          case  kPanasonicDke:
            strncat(buf, kDkeStr, cap - strlen(buf) - 1);
            return;
          case  kPanasonicJke:
            strncat(buf, kJkeStr, cap - strlen(buf) - 1);
            return;
          case  kPanasonicCkp:
            strncat(buf, kCkpStr, cap - strlen(buf) - 1);
            return;
          case  kPanasonicRkr:
            strncat(buf, kRkrStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  SHARP_AC:
        switch (model) {
          case  A907:
            strncat(buf, kA907Str, cap - strlen(buf) - 1);
            return;
          case  A705:
            strncat(buf, kA705Str, cap - strlen(buf) - 1);
            return;
          case  A903:
            strncat(buf, kA903Str, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  TCL112AC:
        switch (model) {
          case  TAC09CHSD:
            strncat(buf, kTac09chsdStr, cap - strlen(buf) - 1);
            return;
          case  GZ055BE1:
            strncat(buf, kGz055be1Str, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  VOLTAS:
        switch (model) {
          case  kVoltas122LZF:
            strncat(buf, k122lzfStr, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      case  WHIRLPOOL_AC:
        switch (model) {
          case  DG11J13A:
            strncat(buf, kDg11j13aStr, cap - strlen(buf) - 1);
            return;
          case  DG11J191:
            strncat(buf, kDg11j191Str, cap - strlen(buf) - 1);
            return;
          default:
            strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
            return;
        }
        break;
      default:
        strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
        return;
    }
  }

  void addModelToString(char *buf, size_t cap, const decode_type_t protocol, const int16_t model,
                          const bool precomma) {
    addIntToString(buf, cap, model, kModelStr, precomma);
    strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    modelToStr(buf, cap, protocol, model);
    strncat(buf, ")", cap - strlen(buf) - 1);
  }

  void addTempToString(char *buf, size_t cap, const uint16_t degrees, const bool celsius,
                         const bool precomma) {
    addIntToString(buf, cap, degrees, kTempStr, precomma);
    strncat(buf, celsius ? "C" : "F", cap - strlen(buf) - 1);
  }

  void addTempFloatToString(char *buf, size_t cap, const float degrees, const bool celsius,
                              const bool precomma) {

    if (((uint16_t)(2 * degrees)) & 1){
      strncat(buf, ".5", cap - strlen(buf) - 1);
    }
    strncat(buf, celsius ? "C" : "F", cap - strlen(buf) - 1);
  }

  void addModeToString(char *buf, size_t cap, const uint8_t mode, const uint8_t automatic,
                         const uint8_t cool, const uint8_t heat,
                         const uint8_t dry, const uint8_t fan) {
    addIntToString(buf, cap, mode, kModeStr, true);
    strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);

    if (mode == automatic) {
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
    }
    else if (mode == cool) {
      strncat(buf, kCoolStr, cap - strlen(buf) - 1);
    }
    else if (mode == heat) {
      strncat(buf, kHeatStr, cap - strlen(buf) - 1);
    }
    else if (mode == dry) {
      strncat(buf, kDryStr, cap - strlen(buf) - 1);
    }
    else if (mode == fan) {
      strncat(buf, kFanStr, cap - strlen(buf) - 1);
    }
    else {
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
    }
    strncat(buf, ")", cap - strlen(buf) - 1);
  }

  void addDayToString(char *buf, size_t cap, const uint8_t day_of_week, const int8_t offset,
                        const bool precomma) {
    addIntToString(buf, cap, day_of_week, kDayStr, precomma);
    strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);

    if ((uint8_t)(day_of_week + offset) < 7){
      const char *start = &kThreeLetterDayOfWeekStr[(day_of_week + offset) * 3];
      char substring[4];
      substring[0] = start[0];
      substring[1] = start[1];
      substring[2] = start[2];
      substring[3] = '\0';
      strncat(buf, substring, cap - strlen(buf) - 1);
    }
    else
    {
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
    }
      strncat(buf, ")", cap - strlen(buf) - 1);
  }

  void addFanToString(char *buf, size_t cap, const uint8_t speed, const uint8_t high,
                        const uint8_t low, const uint8_t automatic,
                        const uint8_t quiet, const uint8_t medium,
                        const uint8_t maximum) {
    addIntToString(buf, cap, speed, kFanStr, true);
    strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    if (speed == high) {
      strncat(buf, kHighStr, cap - strlen(buf) - 1);
    }
    else if (speed == low) {
      strncat(buf, kLowStr, cap - strlen(buf) - 1);
    }
    else if (speed == automatic) {
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
    }
    else if (speed == quiet) {
      strncat(buf, kQuietStr, cap - strlen(buf) - 1);
    }
    else if (speed == medium) {
      strncat(buf, kMediumStr, cap - strlen(buf) - 1);
    }
    else if (speed == maximum) {
      strncat(buf, kMaximumStr, cap - strlen(buf) - 1);
    }
    else {
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
    }
    strncat(buf, ")", cap - strlen(buf) - 1);
  }

  void addSwingHToString(char *buf, size_t cap, const uint8_t position, const uint8_t automatic,
                           const uint8_t maxleft, const uint8_t left,
                           const uint8_t middle,
                           const uint8_t right, const uint8_t maxright,
                           const uint8_t off,
                           const uint8_t leftright, const uint8_t rightleft,
                           const uint8_t threed, const uint8_t wide) {
      addIntToString(buf, cap, position, kSwingHStr, true);
      strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    if (position == automatic) {
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
    } else if (position == left) {
      strncat(buf, kLeftStr, cap - strlen(buf) - 1);
    } else if (position == middle) {
      strncat(buf, kMiddleStr, cap - strlen(buf) - 1);
    } else if (position == right) {
      strncat(buf, kRightStr, cap - strlen(buf) - 1);
    } else if (position == maxleft) {
      strncat(buf, kMaxLeftStr, cap - strlen(buf) - 1);
    } else if (position == maxright) {
      strncat(buf, kMaxRightStr, cap - strlen(buf) - 1);
    } else if (position == off) {
      strncat(buf, kOffStr, cap - strlen(buf) - 1);
    } else if (position == leftright) {
      strncat(buf, kLeftStr, cap - strlen(buf) - 1);
      strncat(buf, " ", cap - strlen(buf) - 1);
      strncat(buf, kRightStr, cap - strlen(buf) - 1);
      strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    } else if (position == rightleft) {
      strncat(buf, kRightStr, cap - strlen(buf) - 1);
      strncat(buf, " ", cap - strlen(buf) - 1);
      strncat(buf, kLeftStr, cap - strlen(buf) - 1);
      strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    } else if (position == threed) {
      strncat(buf, k3DStr, cap - strlen(buf) - 1);
    } else if (position == wide) {
      strncat(buf, kWideStr, cap - strlen(buf) - 1);
    } else {
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
    }
    strncat(buf, ")", cap - strlen(buf) - 1);
  }

  void addSwingVToString(char *buf, size_t cap, const uint8_t position, const uint8_t automatic,
                           const uint8_t highest, const uint8_t high,
                           const uint8_t uppermiddle,
                           const uint8_t middle,
                           const uint8_t lowermiddle,
                           const uint8_t low, const uint8_t lowest,
                           const uint8_t off, const uint8_t swing,
                           const uint8_t breeze, const uint8_t circulate) {
    addIntToString(buf, cap, position, kSwingVStr, true);
    strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
    if (position == automatic) {
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
    } else if (position == highest) {
      strncat(buf, kHighestStr, cap - strlen(buf) - 1);
    } else if (position == high) {
      strncat(buf, kHighStr, cap - strlen(buf) - 1);
    } else if (position == middle) {
      strncat(buf, kMiddleStr, cap - strlen(buf) - 1);
    } else if (position == low) {
      strncat(buf, kLowStr, cap - strlen(buf) - 1);
    } else if (position == lowest) {
      strncat(buf, kLowestStr, cap - strlen(buf) - 1);
    } else if (position == off) {
      strncat(buf, kOffStr, cap - strlen(buf) - 1);
    } else if (position == uppermiddle) {
      strncat(buf, kUpperStr, cap - strlen(buf) - 1);
      strncat(buf, " ", cap - strlen(buf) - 1);
      strncat(buf, kMiddleStr, cap - strlen(buf) - 1);
    } else if (position == lowermiddle) {
      strncat(buf, kLowerStr, cap - strlen(buf) - 1);
      strncat(buf, " ", cap - strlen(buf) - 1);
      strncat(buf, kMiddleStr, cap - strlen(buf) - 1);
    } else if (position == swing) {
      strncat(buf, kSwingStr, cap - strlen(buf) - 1);
    } else if (position == breeze) {
      strncat(buf, kBreezeStr, cap - strlen(buf) - 1);
    } else if (position == circulate) {
      strncat(buf, kCirculateStr, cap - strlen(buf) - 1);
    } else {
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
    }
    strncat(buf, ")", cap - strlen(buf) - 1);
  }

  void msToString(char *buf, size_t cap, uint32_t const msecs) {
    uint32_t totalseconds = msecs / 1000;
    if (totalseconds == 0) {
      strncat(buf, kNowStr, cap - strlen(buf) - 1);
      return;
    }

    uint8_t days = totalseconds / (60 * 60 * 24);
    uint8_t hours = (totalseconds / (60 * 60)) % 24;
    uint8_t minutes = (totalseconds / 60) % 60;
    uint8_t seconds = totalseconds % 60;

    if (days){
      uint64ToString(buf, cap, days, 10);
      strncat(buf, " ", cap - strlen(buf) - 1);
      if(days > 1) {
        strncat(buf, kDaysStr, cap - strlen(buf) - 1);
      }
      else {
        strncat(buf, kDayStr, cap - strlen(buf) - 1);
      }
      strncat(buf, " ", cap - strlen(buf) - 1);
    }

    if (hours) {
      uint64ToString(buf, cap, hours, 10);
      strncat(buf, " ", cap - strlen(buf) - 1);
      if(hours > 1) {
        strncat(buf, kHoursStr, cap - strlen(buf) - 1);
      }
      else {
        strncat(buf, kHourStr, cap - strlen(buf) - 1);
      }
      strncat(buf, " ", cap - strlen(buf) - 1);
    }

    if (minutes) {
      uint64ToString(buf, cap, minutes, 10);
      strncat(buf, " ", cap - strlen(buf) - 1);
      if(minutes > 1) {
        strncat(buf, kMinutesStr, cap - strlen(buf) - 1);
      }
      else {
        strncat(buf, kMinuteStr, cap - strlen(buf) - 1);
      }
      strncat(buf, " ", cap - strlen(buf) - 1);
    }
    if (seconds) {
      uint64ToString(buf, cap, seconds, 10);
      strncat(buf, " ", cap - strlen(buf) - 1);
      if(seconds > 1) {
        strncat(buf, kSecondsStr, cap - strlen(buf) - 1);
      }
      else {
        strncat(buf, kSecondStr, cap - strlen(buf) - 1);
      }
      strncat(buf, " ", cap - strlen(buf) - 1);
    }
  }

  void minsToString(char *buf, size_t cap, const uint16_t mins) {
    if (mins / 60 < 10) {
      strncat(buf, "0", cap - strlen(buf) - 1);
    }
    uint64ToString(buf, cap, mins / 60, 10);

    strncat(buf, " ", cap - strlen(buf) - 1);
    strncat(buf, kTimeSep, cap - strlen(buf) - 1);

    if (mins % 60 < 10) {
      strncat(buf, "0", cap - strlen(buf) - 1);
    }
    uint64ToString(buf, cap, mins % 60, 10);
  }

  uint8_t sumNibbles8(const uint8_t * const start, const uint16_t length,
                     const uint8_t init) {
    uint8_t sum = init;
    const uint8_t *ptr;
    for (ptr = start; ptr - start < length; ptr++) {
      sum += (*ptr >> 4) + (*ptr & 0xF);
    }
    return sum;
  }

  uint8_t sumNibbles64(const uint64_t data, const uint8_t count,
                     const uint8_t init, const bool nibbleonly) {
    uint8_t sum = init;
    uint64_t copy = data;
    const uint8_t nrofnibbles = (count < 16) ? count : (64 / 4);
    for (uint8_t i = 0; i < nrofnibbles; i++, copy >>= 4) {
        sum += copy & 0xF;
    }
    return nibbleonly ? sum & 0xF : sum;
  }

  uint16_t sumBytes64(const uint64_t data, const uint8_t count,
                    const uint8_t init, const bool byteonly) {
    uint16_t sum = init;
    uint64_t copy = data;
    const uint8_t nrofbytes = (count < 8) ? count : (64 / 8);
    for (uint8_t i = 0; i < nrofbytes; i++, copy >>= 8) {
        sum += (copy & 0xFF);
    }
    return byteonly ? sum & 0xFF : sum;
  }

  uint8_t bcdToUint8(const uint8_t bcd) {
    if (bcd > 0x99) {
        return 255;
    }
    return (bcd >> 4) * 10 + (bcd & 0xF);
  }

  uint8_t uint8ToBcd(const uint8_t integer) {
    if (integer > 99) {
        return 255;
    }
    return ((integer / 10) << 4) + (integer % 10);
  }

  bool getBit64(const uint64_t data, const uint8_t position, const uint8_t size) {
    if (position >= size) {
        return false;
    }
    return data & (1ULL << position);
  }

  bool getBit8(const uint8_t data, const uint8_t position) {
    if (position >= 8) {
        return false;
    }
    return data & (1 << position);
  }

  uint64_t setBit64(const uint64_t data, const uint8_t position, const bool on,
                  const uint8_t size) {
    if (position >= size) {
        return data;
    }
    uint64_t mask = 1ULL << position;
    if (on) {
      return data | mask;
    }
    else {
      return data & ~mask;
    }
  }

  uint8_t setBit8(const uint8_t data, const uint8_t position, const bool on) {
    if (position >= 8) {
        return data;
    }
    uint8_t mask = 1 << position;
    if (on) {
      return data | mask;
    }
    else {
      return data & ~mask;
    }
  }

  void setBit8PTR(uint8_t * const data, const uint8_t position, const bool on) {
    uint8_t mask = 1 << position;
    if (on) {
      *data |= mask;
    }
    else {
      *data &= ~mask;
    }
  }

  void setBit32PTR(uint32_t * const data, const uint8_t position, const bool on) {
    uint32_t mask = (uint32_t)1 << position;
    if (on) {
      *data |= mask;
    }
    else {
      *data &= ~mask;
    }
  }

  void setBit64PTR(uint64_t * const data, const uint8_t position, const bool on) {
    uint64_t mask = (uint64_t)1 << position;
    if (on) {
      *data |= mask;
    }
    else {
      *data &= ~mask;
    }
  }

  void setBits8(uint8_t * const dst, const uint8_t offset, const uint8_t nbits,
               const uint8_t data) {
    if (offset >= 8 || !nbits) {
        return;
    }

    uint8_t mask = UINT8_MAX >> (8 - ((nbits > 8) ? 8 : nbits));

    *dst &= ~(uint8_t)(mask << offset);

    *dst |= ((data & mask) << offset);
  }

  void setBits32(uint32_t * const dst, const uint8_t offset, const uint8_t nbits,
               const uint32_t data) {
    if (offset >= 32 || !nbits) {
        return;
    }

    uint32_t mask = UINT32_MAX >> (32 - ((nbits > 32) ? 32 : nbits));

    *dst &= ~(mask << offset);

    *dst |= ((data & mask) << offset);
  }

  void setBits64(uint64_t * const dst, const uint8_t offset, const uint8_t nbits,
               const uint64_t data) {
    if (offset >= 64 || !nbits) {
        return;
    }

    uint64_t mask = UINT64_MAX >> (64 - ((nbits > 64) ? 64 : nbits));

    *dst &= ~(mask << offset);

    *dst |= ((data & mask) << offset);
  }

  uint8_t * invertBytePairs(uint8_t *ptr, const uint16_t length) {
    for (uint16_t i = 1; i < length; i += 2) {

      uint8_t inv = ~*(ptr + i - 1);
      *(ptr + i) = inv;
    }
    return ptr;
  }

  bool checkInvertedBytePairs(const uint8_t * const ptr,
                              const uint16_t length) {
    for (uint16_t i = 1; i < length; i += 2) {

      uint8_t inv = ~*(ptr + i - 1);
      if (*(ptr + i) != inv) {
          return false;
      }
    }
    return true;
  }

  uint8_t lowLevelSanityCheck(void) {
    const uint64_t kExpectedBitFieldResult = 0x8000012340000039ULL;
    volatile uint32_t EndianTest = 0x12345678;
    const uint8_t kBitFieldError =   0b01;
    const uint8_t kEndiannessError = 0b10;
    uint8_t result = 0;
    typedef union  {
      struct {
        uint64_t lowestbit:1;
        uint64_t next7bits:7;
        uint64_t _unused_1:20;

        uint64_t crossbits:16;
        uint64_t _usused_2:18;
        uint64_t highest2bits:2;
      };
     uint64_t all;
    }bitpackdata;

    bitpackdata data;
    data.lowestbit = true;
    data.next7bits = 0b0011100;
    data._unused_1 = 0;
    data.crossbits = 0x1234;
    data._usused_2 = 0;
    data.highest2bits = 0b10;

    if (data.all != kExpectedBitFieldResult) {
        result |= kBitFieldError;
    }

#if defined(BYTE_ORDER) && defined(LITTLE_ENDIAN)
    if (BYTE_ORDER != LITTLE_ENDIAN) {
        result |= kEndiannessError;
    }
#endif
#if defined(__IEEE_BIG_ENDIAN) || defined(__IEEE_BYTES_BIG_ENDIAN)
    result |= kEndiannessError;
#endif

    if (*((uint8_t*)(&EndianTest)) != 0x78) {
      result |= kEndiannessError;
    }
    return result;
  }
