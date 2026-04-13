// Copyright 2009 Ken Shirriff
// Copyright 2016 marcosamarinho
// Copyright 2017,2020 David Conran
// Supports:
//   Brand: Sony,  Model: HT-CT380 Soundbar (SONY 38-bit)
//   Brand: Sony,  Model: HCD-HDX589W Receiver
//   Brand: Sony,  Model: TV remote
//   Brand: Sony,  Model: VCR remote

#ifndef IR_SONY_H_
#define IR_SONY_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendSony(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat);
void sendSony38(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat);
uint32_t encodeSony(const uint16_t nbits, const uint16_t command,
                    const uint16_t address, const uint16_t extended);
bool decodeSony(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

#endif
