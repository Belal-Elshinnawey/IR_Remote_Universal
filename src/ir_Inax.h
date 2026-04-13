// Copyright 2019 David Conran (crankyoldgit)
// Supports:
//   Brand: Inax,  Model: Satis Robot Toilet

#ifndef IR_INAX_H_
#define IR_INAX_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendInax(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat);
bool decodeInax(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

#endif
