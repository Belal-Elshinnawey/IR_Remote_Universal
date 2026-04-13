// Copyright 2020 David Conran
// Supports:
//   Brand: Epson,  Model: EPSON projector

#ifndef IR_EPSON_H_
#define IR_EPSON_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendEpson(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeEpson(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);

#endif
