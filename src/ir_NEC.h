// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran
// Supports:
//   Brand: Yamaha,  Model: RAV561 remote
//   Brand: Yamaha,  Model: HTR-5740 A/V Receiver
//   Brand: Aloka,  Model: SleepyLights LED Lamp
//   Brand: Toshiba

#ifndef IR_NEC_H_
#define IR_NEC_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendNEC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
uint32_t encodeNEC(uint16_t address, uint16_t command);
bool decodeNEC(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict);

#endif
