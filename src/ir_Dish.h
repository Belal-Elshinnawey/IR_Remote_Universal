// Copyright Todd Treece
// Copyright 2017 David Conran
// Supports:
//   Brand: DISH Network

#ifndef IR_DISH_H_
#define IR_DISH_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendDISH(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeDISH(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

#endif
