// Copyright 2018 David Conran
// Supports:
//   Brand: Lutron,  Model: MIR-ITFS remote

#ifndef IR_LUTRON_H_
#define IR_LUTRON_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendLutron(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeLutron(decode_results *results, uint16_t offset,
                  const uint16_t nbits, const bool strict);

#endif
