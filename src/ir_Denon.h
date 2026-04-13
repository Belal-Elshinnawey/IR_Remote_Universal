// Copyright 2016 Massimiliano Pinto
// Copyright 2017 David Conran
// Supports:
//   Brand: Denon

#ifndef IR_DENON_H_
#define IR_DENON_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendDenon(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeDenon(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);

#endif
