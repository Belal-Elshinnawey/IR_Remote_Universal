// Copyright 2009 Ken Shirriff
// Copyright 2017-2021 David Conran
#include "ir_Samsung.h"
#include "ir_utils.h"
#include "stdbool.h"
#include "string.h"
#include <stdio.h>
#include "ir_Send.h"
#include "ir_receive.h"
#include "irtext.h"

const uint16_t kSamsungTick = 560;
const uint16_t kSamsungHdrMarkTicks = 8;
const uint16_t kSamsungHdrMark = kSamsungHdrMarkTicks * kSamsungTick;
const uint16_t kSamsungHdrSpaceTicks = 8;
const uint16_t kSamsungHdrSpace = kSamsungHdrSpaceTicks * kSamsungTick;
const uint16_t kSamsungBitMarkTicks = 1;
const uint16_t kSamsungBitMark = kSamsungBitMarkTicks * kSamsungTick;
const uint16_t kSamsungOneSpaceTicks = 3;
const uint16_t kSamsungOneSpace = kSamsungOneSpaceTicks * kSamsungTick;
const uint16_t kSamsungZeroSpaceTicks = 1;
const uint16_t kSamsungZeroSpace = kSamsungZeroSpaceTicks * kSamsungTick;
const uint16_t kSamsungRptSpaceTicks = 4;
const uint16_t kSamsungRptSpace = kSamsungRptSpaceTicks * kSamsungTick;
const uint16_t kSamsungMinMessageLengthTicks = 193;
const uint32_t kSamsungMinMessageLength =
    kSamsungMinMessageLengthTicks * kSamsungTick;
const uint16_t kSamsungMinGapTicks =
    kSamsungMinMessageLengthTicks -
    (kSamsungHdrMarkTicks + kSamsungHdrSpaceTicks +
     kSamsungBits * (kSamsungBitMarkTicks + kSamsungOneSpaceTicks) +
     kSamsungBitMarkTicks);
const uint32_t kSamsungMinGap = kSamsungMinGapTicks * kSamsungTick;

const uint16_t kSamsungAcHdrMark = 690;
const uint16_t kSamsungAcHdrSpace = 17844;
const uint8_t kSamsungAcSections = 2;
const uint16_t kSamsungAcSectionMark = 3086;
const uint16_t kSamsungAcSectionSpace = 8864;
const uint16_t kSamsungAcSectionGap = 2886;
const uint16_t kSamsungAcBitMark = 586;
const uint16_t kSamsungAcOneSpace = 1432;
const uint16_t kSamsungAcZeroSpace = 436;

const uint16_t kSamsung36HdrMark = 4515;
const uint16_t kSamsung36HdrSpace = 4438;
const uint16_t kSamsung36BitMark = 512;
const uint16_t kSamsung36OneSpace = 1468;
const uint16_t kSamsung36ZeroSpace = 490;

const uint8_t kSamsungAcSwingV =        0b010;
const uint8_t kSamsungAcSwingH =        0b011;
const uint8_t kSamsungAcSwingBoth =     0b100;
const uint8_t kSamsungAcSwingOff =      0b111;

const uint8_t kSamsungAcFanSpecialOff = 0b000;
const uint8_t kSamsungAcPowerfulOn =    0b011;
const uint8_t kSamsungAcBreezeOn =      0b101;
const uint8_t kSamsungAcEconoOn =       0b111;

void sendSAMSUNG(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                         const uint16_t repeat) {
  sendGenericMT(sctx, kSamsungHdrMark, kSamsungHdrSpace, kSamsungBitMark,
              kSamsungOneSpace, kSamsungBitMark, kSamsungZeroSpace,
              kSamsungBitMark, kSamsungMinGap, kSamsungMinMessageLength, data,
              nbits, 38, true, repeat, 33);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void samsungBegin(){
  return;
}

uint32_t encodeSAMSUNG(const uint8_t customer, const uint8_t command) {
  uint8_t revcustomer = reverseBits(customer, sizeof(customer) * 8);
  uint8_t revcommand = reverseBits(command, sizeof(command) * 8);
  return ((revcommand ^ 0xFF) | (revcommand << 8) | (revcustomer << 16) |
          (revcustomer << 24));
}

bool decodeSAMSUNG(decode_results *results, uint16_t offset,
                           const uint16_t nbits, const bool strict) {
  if (strict && nbits != kSamsungBits) {
    return false;
  }

  uint64_t data = 0;

  if (!matchGeneric64(results->rawbuf + offset, &data,
                    results->rawlen - offset, nbits,
                    kSamsungHdrMark, kSamsungHdrSpace,
                    kSamsungBitMark, kSamsungOneSpace,
                    kSamsungBitMark, kSamsungZeroSpace,
                    kSamsungBitMark, kSamsungMinGap, true,kUseDefTol,kMarkExcess,true)) {
      return false;
  }

  uint8_t address = data >> 24;
  if (strict && address != ((data >> 16) & 0xFF)) {
      return false;
  }

  uint8_t command = (data & 0xFF00) >> 8;
  if (strict && command != ((data & 0xFF) ^ 0xFF)) {
      return false;
  }

  results->bits = nbits;
  results->value = data;
  results->decode_type = SAMSUNG;

  results->command = reverseBits(command, sizeof(command) * 8);
  results->address = reverseBits(address, sizeof(address) * 8);
  return true;
}

void sendSamsung36(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                           const uint16_t repeat) {
  if (nbits < 16) {
      return;
  }

    sendGeneric64(sctx, kSamsung36HdrMark, kSamsung36HdrSpace,
                kSamsung36BitMark, kSamsung36OneSpace,
                kSamsung36BitMark, kSamsung36ZeroSpace,
                kSamsung36BitMark, kSamsung36HdrSpace,
                data >> (nbits - 16), 16, 38, true, 0, kDutyDefault);

    sendGeneric64(sctx, 0, 0,
                kSamsung36BitMark, kSamsung36OneSpace,
                kSamsung36BitMark, kSamsung36ZeroSpace,
                kSamsung36BitMark, kSamsungMinGap,

                data & ((1ULL << (nbits - 16)) - 1),
                nbits - 16, 38, true, 0, kDutyDefault);
  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

bool decodeSamsung36(decode_results *results, uint16_t offset,
                             const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader + kFooter * 2 - 1 + offset) {
    return false;
  }

  if (nbits <= 16) {
      return false;
  }
  if (strict && nbits != kSamsung36Bits) {
    return false;
  }

  uint64_t data = 0;

  uint16_t used;
  used = matchGeneric64(results->rawbuf + offset, &data,
                      results->rawlen - offset, 16,
                      kSamsung36HdrMark, kSamsung36HdrSpace,
                      kSamsung36BitMark, kSamsung36OneSpace,
                      kSamsung36BitMark, kSamsung36ZeroSpace,
                      kSamsung36BitMark, kSamsung36HdrSpace, false,kUseDefTol,kMarkExcess,true);
  if (!used) {
      return false;
  }
  offset += used;

  uint64_t data2 = 0;
  if (!matchGeneric64(results->rawbuf + offset, &data2,
                    results->rawlen - offset, nbits - 16,
                    0, 0,
                    kSamsung36BitMark, kSamsung36OneSpace,
                    kSamsung36BitMark, kSamsung36ZeroSpace,
                    kSamsung36BitMark, kSamsungMinGap, true,kUseDefTol,kMarkExcess,true)) {
      return false;
  }
  data <<= (nbits - 16);
  data += data2;

  results->bits = nbits;
  results->value = data;
  results->decode_type = SAMSUNG36;
  results->command = data & ((1ULL << (nbits - 16)) - 1);
  results->address = data >> (nbits - 16);
  return true;
}

void sendSamsungAC(ir_send_ctx_t *sctx, const uint8_t* data, const uint16_t nbytes,
                           const uint16_t repeat) {
  if (nbytes < kSamsungAcStateLength && nbytes % kSamsungAcSectionLength) {
    return;
  }

  enableIROut(sctx, 38,kDutyDefault);
  int buff_sendsize = 0;
  if(kSamsungAcHdrMark>0 && kSamsungAcHdrSpace > 0){
    buff_sendsize += 2;
  }
  else {
    buff_sendsize += 1;
  }
  buff_sendsize += ((2*nbytes*8));
  buff_sendsize += (4*(nbytes/kSamsungAcSectionLength));
  buff_sendsize += 1;
  reset_ir_data_burst(sctx);

  add_ir_single_mark(sctx, kSamsungAcHdrMark,kSamsungAcHdrSpace);

  for (uint16_t offset = 0; offset < nbytes;
        offset += kSamsungAcSectionLength) {
    sendGeneric8(sctx, kSamsungAcSectionMark, kSamsungAcSectionSpace,
                kSamsungAcBitMark, kSamsungAcOneSpace, kSamsungAcBitMark,
                kSamsungAcZeroSpace, kSamsungAcBitMark, kSamsungAcSectionGap,
                data + offset, kSamsungAcSectionLength,
                38000, false, 0, 50);
  }

  add_ir_single_mark(sctx, 0, kDefaultMessageGap - kSamsungAcSectionGap);

  for (uint16_t r = 0; r <= repeat; r++) {
    send_ir_burst(sctx);
  }
}

void IRSamsungAc(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t pin, const bool inverted,
                         const bool use_modulation){
  IRsend(sctx, pin, inverted, use_modulation);
  samsungStateReset(ac, true, true);
}

void samsungStateReset(SamsungProtocol *ac, const bool extended, const bool initialPower) {
    const uint8_t kReset[kSamsungAcExtendedStateLength] = {
      0x02, 0x92, 0x0F, 0x00, 0x00, 0x00, 0xF0,
      0x01, 0x02, 0xAE, 0x71, 0x00, 0x15, 0xF0};
   memcpy(ac->raw, kReset, kSamsungAcExtendedStateLength);
  ac->forceextended = extended;
  ac->lastsentpowerstate = initialPower;
  samsungSetPower(ac, initialPower);
  ac->userOnTimerEnable = false;
  ac->userOffTimerEnable = false;
  ac->Sleep = false;
  ac->lastSleep = false;
  ac->OnTimer = 0;
  ac->OffTimer = 0;
  ac->lastOnTimer = 0;
  ac->lastOffTimer = 0;
}

uint8_t samsungGetSectionChecksum(const uint8_t *section) {
  return ((GETBITS8(*(section + 2), (uint8_t)kLowNibble,(uint8_t)kNibbleSize) << (uint8_t)kNibbleSize) +
          GETBITS8(*(section + 1), (uint8_t)kHighNibble, (uint8_t)kNibbleSize));
}

uint8_t samsungCalcSectionChecksum(const uint8_t *section) {
  uint8_t sum = 0;
  uint8_t value1 = *section;
  sum += countBits64(value1, 8,true,0);

  uint8_t value2_lower = GETBITS8(*(section + 1), (uint8_t)kLowNibble, (uint8_t)kNibbleSize);
  uint8_t value2_upper = GETBITS8(*(section + 2), (uint8_t)kHighNibble, (uint8_t)kNibbleSize);
  sum += countBits64(value2_lower, 8,true,0);

  sum += countBits64(value2_upper, 8,true,0);

  sum += countBits8(section + 3, 4,true,0);

  return sum ^ UINT8_MAX;
}

bool samsungValidChecksum(const uint8_t state[], const uint16_t length) {
  bool result = true;
  const uint16_t maxlength =
      (length > kSamsungAcExtendedStateLength) ? kSamsungAcExtendedStateLength
                                               : length;
  for (uint16_t offset = 0;
       offset + kSamsungAcSectionLength <= maxlength;
       offset += kSamsungAcSectionLength) {
    result &= (samsungGetSectionChecksum(state + offset) ==
               samsungCalcSectionChecksum(state + offset));
  }
  return result;
}

void samsungChecksum(SamsungProtocol *ac) {
  uint8_t sectionsum = samsungCalcSectionChecksum(ac->raw);
  ac->Sum1Upper = GETBITS8(sectionsum, (uint8_t)kHighNibble, (uint8_t)kNibbleSize);
  ac->Sum1Lower = GETBITS8(sectionsum, (uint8_t)kLowNibble, (uint8_t)kNibbleSize);
  sectionsum = samsungCalcSectionChecksum(ac->raw + kSamsungAcSectionLength);
  ac->Sum2Upper = GETBITS8(sectionsum, (uint8_t)kHighNibble, (uint8_t)kNibbleSize);
  ac->Sum2Lower = GETBITS8(sectionsum, (uint8_t)kLowNibble, (uint8_t)kNibbleSize);
  sectionsum = samsungCalcSectionChecksum(ac->raw + kSamsungAcSectionLength * 2);
  ac->Sum3Upper = GETBITS8(sectionsum, (uint8_t)kHighNibble, (uint8_t)kNibbleSize);
  ac->Sum3Lower = GETBITS8(sectionsum, (uint8_t)kLowNibble, (uint8_t)kNibbleSize);
}

void samsungSendExtended(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat);

void samsungSend(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat) {

  if (samsungGetPower(ac) != ac->lastsentpowerstate || ac->forceextended ||
      (ac->lastOnTimer != ac->OnTimer) || (ac->lastOffTimer != ac->OffTimer) ||
      (ac->Sleep != ac->lastSleep)) {
    samsungSendExtended(ac, sctx, repeat);
  }
  else
  {
    uint8_t temp_buff[sizeof(ac->raw)];
    samsungGetRaw(ac, temp_buff);
    sendSamsungAC(sctx, temp_buff, kSamsungAcStateLength, repeat);
  }

}

void samsungSendExtended(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat) {
  ac->lastsentpowerstate = samsungGetPower(ac);
  ac->lastOnTimer = ac->OnTimer;
  ac->lastOffTimer = ac->OffTimer;
    const uint8_t extended_middle_section[kSamsungAcSectionLength] = {
      0x01, 0xD2, 0x0F, 0x00, 0x00, 0x00, 0x00};

   memcpy(ac->raw + 2 * kSamsungAcSectionLength, ac->raw + kSamsungAcSectionLength, kSamsungAcSectionLength);
   memcpy(ac->raw + kSamsungAcSectionLength, extended_middle_section, kSamsungAcSectionLength);
  _samsungSetOnTimer(ac);
  _samsungSetSleepTimer(ac);

  uint8_t temp_buff[sizeof(ac->raw)];
  samsungGetRaw(ac, temp_buff);
  sendSamsungAC(sctx, temp_buff, kSamsungAcExtendedStateLength, repeat);

   memcpy(ac->raw + kSamsungAcSectionLength,
              ac->raw + 2 * kSamsungAcSectionLength,
              kSamsungAcSectionLength);

  ac->forceextended = false;
}

void samsungSendOn(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat) {
  const uint8_t extended_state[kSamsungAcExtendedStateLength] = {
      0x02, 0x92, 0x0F, 0x00, 0x00, 0x00, 0xF0,
      0x01, 0xD2, 0x0F, 0x00, 0x00, 0x00, 0x00,
      0x01, 0xE2, 0xFE, 0x71, 0x80, 0x11, 0xF0};
  sendSamsungAC(sctx, extended_state, kSamsungAcExtendedStateLength, repeat);
  ac->lastsentpowerstate = true;
}

void samsungSendOff(SamsungProtocol *ac, ir_send_ctx_t *sctx, const uint16_t repeat) {
  const uint8_t extended_state[kSamsungAcExtendedStateLength] = {
      0x02, 0xB2, 0x0F, 0x00, 0x00, 0x00, 0xC0,
      0x01, 0xD2, 0x0F, 0x00, 0x00, 0x00, 0x00,
      0x01, 0x02, 0xFF, 0x71, 0x80, 0x11, 0xC0};
  sendSamsungAC(sctx, extended_state, kSamsungAcExtendedStateLength, repeat);
  ac->lastsentpowerstate = false;
}

void samsungGetRaw(SamsungProtocol *ac, uint8_t *output) {
  samsungChecksum(ac);
  for (size_t i = 0; i < sizeof(ac->raw); i++)
  {
    (output)[i] = ac->raw[i];
  }
}

void samsungSetRaw(SamsungProtocol *ac, const uint8_t new_code[], const uint16_t length) {
   memcpy(ac->raw, new_code, MIN(length,
                                          kSamsungAcExtendedStateLength));

  if (length > kSamsungAcStateLength) {
    ac->userOnTimerEnable = ac->OnTimerEnable;
    ac->userOffTimerEnable = ac->OffTimerEnable;
    ac->Sleep = ac->Sleep5 && ac->Sleep12;
    ac->OnTimer = _samsungGetOnTimer(ac);
    ac->OffTimer = _samsungGetOffTimer(ac);
    for (uint8_t i = kSamsungAcStateLength; i < length; i++) {
      ac->raw[i - kSamsungAcSectionLength] = ac->raw[i];
    }
  }
}

void samsungOn(SamsungProtocol *ac) { samsungSetPower(ac, true); }

void samsungOff(SamsungProtocol *ac) { samsungSetPower(ac, false); }

void samsungSetPower(SamsungProtocol *ac, const bool on) {
  ac->Power1 = (on ? 0b11 : 0b00);
  ac->Power2 = (on ? 0b11 : 0b00);
}

bool samsungGetPower(SamsungProtocol *ac) {
  return ac->Power1 == 0b11 && ac->Power2 == 0b11;
}

void samsungSetTemp(SamsungProtocol *ac, const uint8_t temp) {
  uint8_t newtemp = MAX(kSamsungAcMinTemp, temp);
  newtemp = MIN(kSamsungAcMaxTemp, newtemp);
  ac->Temp = newtemp - kSamsungAcMinTemp;
}

uint8_t samsungGetTemp(SamsungProtocol *ac) {
  return ac->Temp + kSamsungAcMinTemp;
}

void samsungSetMode(SamsungProtocol *ac, const uint8_t mode) {

  uint8_t newmode = mode;
  if (newmode > kSamsungAcHeat) {
      newmode = kSamsungAcAuto;
  }
  ac->Mode = newmode;

  if (newmode == kSamsungAcAuto) {
    ac->Fan = kSamsungAcFanAuto2;
  } else {

    if (ac->Fan == kSamsungAcFanAuto2) {
      ac->Fan = kSamsungAcFanAuto;
    }
  }
}

uint8_t samsungGetMode(SamsungProtocol *ac){
  return ac->Mode;
}

void samsungSetFan(SamsungProtocol *ac, const uint8_t speed) {
  switch (speed) {
    case kSamsungAcFanAuto:
    case kSamsungAcFanLow:
    case kSamsungAcFanMed:
    case kSamsungAcFanHigh:
    case kSamsungAcFanTurbo:
      if (ac->Mode == kSamsungAcAuto) {
          return;
      }
      break;
    case kSamsungAcFanAuto2:
      if (ac->Mode != kSamsungAcAuto) {
          return;
      }
      break;
    default:
      return;
  }
  ac->Fan = speed;
}

uint8_t samsungGetFan(SamsungProtocol *ac) {
  return ac->Fan;
}

bool samsungGetSwing(SamsungProtocol *ac) {
  switch (ac->Swing) {
    case kSamsungAcSwingV:
    case kSamsungAcSwingBoth: return true;
    default:                  return false;
  }
}

void samsungSetSwing(SamsungProtocol *ac, const bool on) {
  switch (ac->Swing) {
    case kSamsungAcSwingBoth:
    case kSamsungAcSwingH:
      ac->Swing = on ? kSamsungAcSwingBoth : kSamsungAcSwingH;
      break;
    default:
      ac->Swing = on ? kSamsungAcSwingV : kSamsungAcSwingOff;
  }
}

bool samsungGetSwingH(SamsungProtocol *ac) {
  switch (ac->Swing) {
    case kSamsungAcSwingH:
    case kSamsungAcSwingBoth: return true;
    default:                  return false;
  }
}

void samsungSetSwingH(SamsungProtocol *ac, const bool on) {
  switch (ac->Swing) {
    case kSamsungAcSwingV:
    case kSamsungAcSwingBoth:
      ac->Swing = on ? kSamsungAcSwingBoth : kSamsungAcSwingV;
      break;
    default:
      ac->Swing = on ? kSamsungAcSwingH : kSamsungAcSwingOff;
  }
}

bool samsungGetBeep(SamsungProtocol *ac) { return ac->BeepToggle; }

void samsungSetBeep(SamsungProtocol *ac, const bool on) { ac->BeepToggle = on; }

bool samsungGetClean(SamsungProtocol *ac) {
  return ac->CleanToggle10 && ac->CleanToggle11;
}

void samsungSetClean(SamsungProtocol *ac, const bool on) {
  ac->CleanToggle10 = on;
  ac->CleanToggle11 = on;
}

bool samsungGetQuiet(SamsungProtocol *ac) { return ac->Quiet; }

void samsungSetQuiet(SamsungProtocol *ac, const bool on) {
  ac->Quiet = on;
  if (on) {

    samsungSetFan(ac, kSamsungAcFanAuto);
    samsungSetPowerful(ac, false);
  }
}

bool samsungGetPowerful(SamsungProtocol *ac) {
  return (ac->FanSpecial == kSamsungAcPowerfulOn) &&
         (ac->Fan == kSamsungAcFanTurbo);
}

void samsungSetPowerful(SamsungProtocol *ac, const bool on) {
  uint8_t off_value = (samsungGetBreeze(ac) || samsungGetEcono(ac)) ? ac->FanSpecial
                                                  : kSamsungAcFanSpecialOff;
  ac->FanSpecial = (on ? kSamsungAcPowerfulOn : off_value);
  if (on) {

    samsungSetFan(ac, kSamsungAcFanTurbo);
    samsungSetQuiet(ac, false);
  }
}

bool samsungGetBreeze(SamsungProtocol *ac)  {
  return (ac->FanSpecial == kSamsungAcBreezeOn) &&
         (ac->Fan == kSamsungAcFanAuto && !samsungGetSwing(ac));
}

void samsungSetBreeze(SamsungProtocol *ac, const bool on) {
  const uint8_t off_value = (samsungGetPowerful(ac) ||
                             samsungGetEcono(ac)) ? ac->FanSpecial
                                         : kSamsungAcFanSpecialOff;
  ac->FanSpecial = (on ? kSamsungAcBreezeOn : off_value);
  if (on) {
    samsungSetFan(ac, kSamsungAcFanAuto);
    samsungSetSwing(ac, false);
  }
}

bool samsungGetEcono(SamsungProtocol *ac) {
  return (ac->FanSpecial == kSamsungAcEconoOn) &&
         (ac->Fan == kSamsungAcFanAuto && samsungGetSwing(ac));
}

void samsungSetEcono(SamsungProtocol *ac, const bool on) {
  const uint8_t off_value = (samsungGetBreeze(ac) ||
                             samsungGetPowerful(ac)) ? ac->FanSpecial
                                            : kSamsungAcFanSpecialOff;
  ac->FanSpecial = (on ? kSamsungAcEconoOn : off_value);
  if (on) {
    samsungSetFan(ac, kSamsungAcFanAuto);
    samsungSetSwing(ac, true);
  }
}

bool samsungGetDisplay(SamsungProtocol *ac) { return ac->Display; }

void samsungSetDisplay(SamsungProtocol *ac, const bool on) { ac->Display = on; }

bool samsungGetIon(SamsungProtocol *ac) { return ac->Ion; }

void samsungSetIon(SamsungProtocol *ac, const bool on) { ac->Ion = on; }

uint16_t _samsungGetOnTimer(SamsungProtocol *ac)  {
  if (ac->OnTimeDay) {
      return 24 * 60;
  }
  return (ac->OnTimeHrs2 * 2 + ac->OnTimeHrs1) * 60 + ac->OnTimeMins * 10;
}

void _samsungSetOnTimer(SamsungProtocol *ac) {
  ac->OnTimerEnable = ac->userOnTimerEnable = (ac->OnTimer > 0);
  ac->OnTimeDay = (ac->OnTimer >= 24 * 60);
  if (ac->OnTimeDay) {
    ac->OnTimeHrs2 = ac->OnTimeHrs1 = ac->OnTimeMins = 0;
    return;
  }
  ac->OnTimeMins = (ac->OnTimer % 60) / 10;
  const uint8_t hours = ac->OnTimer / 60;
  ac->OnTimeHrs1 = hours & 0b1;
  ac->OnTimeHrs2 = hours >> 1;
}

uint16_t _samsungGetOffTimer(SamsungProtocol *ac)  {
  if (ac->OffTimeDay) {
      return 24 * 60;
  }
  return (ac->OffTimeHrs2 * 2 + ac->OffTimeHrs1) * 60 + ac->OffTimeMins * 10;
}

void _samsungSetOffTimer(SamsungProtocol *ac) {
  ac->OffTimerEnable = ac->userOffTimerEnable = (ac->OffTimer > 0);
  ac->OffTimeDay = (ac->OffTimer >= 24 * 60);
  if (ac->OffTimeDay) {
    ac->OffTimeHrs2 = ac->OffTimeHrs1 = ac->OffTimeMins = 0;
    return;
  }
  ac->OffTimeMins = (ac->OffTimer % 60) / 10;
  const uint8_t hours = ac->OffTimer / 60;
  ac->OffTimeHrs1 = hours & 0b1;
  ac->OffTimeHrs2 = hours >> 1;
}

void _samsungSetSleepTimer(SamsungProtocol *ac) {
  _samsungSetOffTimer(ac);

  ac->Sleep5 = ac->Sleep && ac->userOffTimerEnable;
  ac->Sleep12 = ac->Sleep5;
}

void _setSleepTimer(SamsungProtocol *ac) {
  _samsungSetOffTimer(ac);

  ac->Sleep5 = ac->Sleep && ac->userOffTimerEnable;
  ac->Sleep12 = ac->Sleep5;
}

uint16_t samsungGetOnTimer(SamsungProtocol *ac) { return ac->OnTimer; }

uint16_t samsungGetOffTimer(SamsungProtocol *ac)  {
  return ac->Sleep ? 0 : ac->OffTimer;
}

uint16_t samsungGetSleepTimer(SamsungProtocol *ac)  {
  return ac->Sleep ? ac->OffTimer : 0;
}

#define TIMER_RESOLUTION(mins) \
    (((MIN((mins), (uint16_t)(24 * 60))) / 10) * 10)

void samsungSetOnTimer(SamsungProtocol *ac, const uint16_t nr_of_mins) {

  ac->OnTimer = TIMER_RESOLUTION(nr_of_mins);
  ac->userOnTimerEnable = ac->OnTimer > 0;
  if (ac->OnTimer) {
      ac->Sleep = false;
  }
}

void samsungSetOffTimer(SamsungProtocol *ac, const uint16_t nr_of_mins) {

  ac->OffTimer = TIMER_RESOLUTION(nr_of_mins);
  ac->userOffTimerEnable = ac->OffTimer > 0;
  if (ac->OffTimer) {
      ac->Sleep = false;
  }
}

void samsungSetSleepTimer(SamsungProtocol *ac, const uint16_t nr_of_mins) {

  ac->OffTimer = TIMER_RESOLUTION(nr_of_mins);
  if (ac->OffTimer) {
      samsungSetOnTimer(ac, 0);
  }
  ac->Sleep = ac->OffTimer > 0;
  ac->userOffTimerEnable = ac->Sleep;
}

uint8_t samsungConvertMode(const opmode_t mode) {
  switch (mode) {
    case kCoolOpMode: return kSamsungAcCool;
    case kHeatOpMode: return kSamsungAcHeat;
    case kDryOpMode:  return kSamsungAcDry;
    case kFanOpMode:  return kSamsungAcFan;
    default:                     return kSamsungAcAuto;
  }
}

uint8_t samsungConvertFan(const fanspeed_t speed) {
  switch (speed) {
    case kMinFanSpeed:
    case kLowFanSpeed:    return kSamsungAcFanLow;
    case kMediumFanSpeed: return kSamsungAcFanMed;
    case kHighFanSpeed:   return kSamsungAcFanHigh;
    case kMaxFanSpeed:    return kSamsungAcFanTurbo;
    default:                         return kSamsungAcFanAuto;
  }
}

opmode_t samsungToCommonMode(const uint8_t mode) {
  switch (mode) {
    case kSamsungAcCool: return  kCoolOpMode;
    case kSamsungAcHeat: return  kHeatOpMode;
    case kSamsungAcDry:  return  kDryOpMode;
    case kSamsungAcFan:  return  kFanOpMode;
    default:             return  kAutoOpMode;
  }
}

fanspeed_t samsungToCommonFanSpeed(const uint8_t spd) {
  switch (spd) {
    case kSamsungAcFanTurbo: return  kMaxFanSpeed;
    case kSamsungAcFanHigh:  return  kHighFanSpeed;
    case kSamsungAcFanMed:   return  kMediumFanSpeed;
    case kSamsungAcFanLow:   return  kMinFanSpeed;
    default:                 return  kAutoFanSpeed;
  }
}

state_t samsungToCommon(SamsungProtocol *ac)  {
  state_t result = {};
  result.protocol = SAMSUNG_AC;
  result.model = -1;
  result.power = samsungGetPower(ac);
  result.mode = samsungToCommonMode(ac->Mode);
  result.celsius = true;
  result.degrees = samsungGetTemp(ac);
  result.fanspeed = samsungToCommonFanSpeed(ac->Fan);
  result.swingv = samsungGetSwing(ac) ?  kAutoSwingV :  kOffSwingV;
  result.swingh = samsungGetSwingH(ac) ?  kAutoSwingH :  kOffSwingH;
  result.quiet = samsungGetQuiet(ac);
  result.turbo = samsungGetPowerful(ac);
  result.econo = samsungGetEcono(ac);
  result.clean = samsungGetClean(ac);
  result.beep = ac->BeepToggle;
  result.light = ac->Display;
  result.filter = ac->Ion;
  result.sleep = ac->Sleep ? samsungGetSleepTimer(ac) : -1;

  result.clock = -1;
  return result;
}

void samsungToString(SamsungProtocol *ac, char *buf, size_t cap){
  addBoolToString(buf, cap, samsungGetPower(ac), kPowerStr, false);
  addModeToString(buf, cap, ac->Mode, kSamsungAcAuto, kSamsungAcCool,
                            kSamsungAcHeat, kSamsungAcDry,
                            kSamsungAcFan);
  addTempToString(buf, cap, samsungGetTemp(ac),true,true);
  addIntToString(buf, cap, ac->Fan, kFanStr,true);
  strncat(buf, kSpaceLBraceStr, cap - strlen(buf) - 1);
  switch (ac->Fan) {
    case kSamsungAcFanAuto:
    case kSamsungAcFanAuto2:
      strncat(buf, kAutoStr, cap - strlen(buf) - 1);
      break;
    case kSamsungAcFanLow:
      strncat(buf, kLowStr, cap - strlen(buf) - 1);
      break;
    case kSamsungAcFanMed:
      strncat(buf, kMedStr, cap - strlen(buf) - 1);
      break;
    case kSamsungAcFanHigh:
      strncat(buf, kHighStr, cap - strlen(buf) - 1);
      break;
    case kSamsungAcFanTurbo:
      strncat(buf, kTurboStr, cap - strlen(buf) - 1);
      break;
    default:
      strncat(buf, kUnknownStr, cap - strlen(buf) - 1);
      break;
  }
  strncat(buf, ")", cap - strlen(buf) - 1);
  addBoolToString(buf, cap, samsungGetSwing(ac), kSwingVStr,true);
  addBoolToString(buf, cap, samsungGetSwingH(ac), kSwingHStr,true);
  addToggleToString(buf, cap, ac->BeepToggle, kBeepStr,true);
  addToggleToString(buf, cap, samsungGetClean(ac), kCleanStr,true);
  addBoolToString(buf, cap, samsungGetQuiet(ac), kQuietStr,true);
  addBoolToString(buf, cap, samsungGetPowerful(ac), kPowerfulStr,true);
  addBoolToString(buf, cap, samsungGetEcono(ac), kEconoStr,true);
  addBoolToString(buf, cap, samsungGetBreeze(ac), kBreezeStr,true);
  addBoolToString(buf, cap, ac->Display, kLightStr,true);
  addBoolToString(buf, cap, ac->Ion, kIonStr,true);
  if (ac->userOnTimerEnable) {
    char val[64];
    val[0] = '\0';
    minsToString(val, sizeof(val), ac->OnTimer);
    addLabeledString(buf, cap, val, kOnTimerStr,true);
  }

  if (ac->userOffTimerEnable){
    char val[64];
    val[0] = '\0';
    minsToString(val, sizeof(val), ac->OffTimer);
    addLabeledString(buf, cap, val, ac->Sleep ? kSleepTimerStr : kOffTimerStr,true);
  }

}

bool decodeSamsungAC(decode_results *results, uint16_t offset,
                             const uint16_t nbits, const bool strict) {
  if (results->rawlen < 2 * nbits + kHeader * 3 + kFooter * 2 - 1 + offset) {
    return false;
  }
  if (nbits != kSamsungAcBits && nbits != kSamsungAcExtendedBits) {
      return false;
  }

  if (!matchMark(results->rawbuf[offset++], kSamsungAcBitMark,kUseDefTol,kMarkExcess)) {
      return false;
  }
  if (!matchSpace(results->rawbuf[offset++], kSamsungAcHdrSpace,kUseDefTol,kMarkExcess)) {
      return false;
  }

  for (uint16_t pos = 0; pos <= (nbits / 8) - kSamsungAcSectionLength;
       pos += kSamsungAcSectionLength) {
    uint16_t used;

    used = matchGeneric8(results->rawbuf + offset, results->state + pos,
                        results->rawlen - offset, kSamsungAcSectionLength * 8,
                        kSamsungAcSectionMark, kSamsungAcSectionSpace,
                        kSamsungAcBitMark, kSamsungAcOneSpace,
                        kSamsungAcBitMark, kSamsungAcZeroSpace,
                        kSamsungAcBitMark, kSamsungAcSectionGap,
                        pos + kSamsungAcSectionLength >= nbits / 8,
                        kTolerance, 0, false);
    if (used == 0) {
        return false;
    }
    offset += used;
  }

  if (strict) {

    if (!samsungValidChecksum(results->state, nbits / 8)) {
      printf("DEBUG: Checksum failed!\n");
      return false;
    }
  }

  results->decode_type = SAMSUNG_AC;

  results->bits = nbits;

  return true;
}
