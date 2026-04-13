// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran
// Supports:
//   Brand: Nikai,  Model: Unknown LCD TV

#ifndef IR_NIKAI_H_
#define IR_NIKAI_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendNikai(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeNikai(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);

#endif
