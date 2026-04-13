// Copyright 2019 David Conran
// Supports:
//   Brand: LEGO,  Model: Power Functions

#ifndef IR_LEGO_H_
#define IR_LEGO_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendLegoPf(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                const uint16_t repeat);
bool decodeLegoPf(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);

#endif
