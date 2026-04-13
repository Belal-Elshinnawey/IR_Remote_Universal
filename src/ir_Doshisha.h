// Copyright 2020 Christian (nikize)
// Supports:
//   Brand: Doshisha,  Model: CZ-S32D LED Light
//   Brand: Doshisha,  Model: RCZ01 remote

#ifndef IR_DOSHISHA_H_
#define IR_DOSHISHA_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendDoshisha(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                  const uint16_t repeat);
uint64_t encodeDoshisha(const uint8_t command, const uint8_t channel);
bool decodeDoshisha(decode_results *results, uint16_t offset,
                    const uint16_t nbits, const bool strict);

#endif
