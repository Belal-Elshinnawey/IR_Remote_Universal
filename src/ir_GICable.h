// Copyright 2018 David Conran
// Supports:
//   Brand: G.I. Cable,  Model: XRC-200 remote

#ifndef IR_GICABLE_H_
#define IR_GICABLE_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendGICable(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeGICable(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

#endif
