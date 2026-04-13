// Copyright 2021 parsnip42
// Copyright 2021 David Conran
// Supports:
//   Brand: Bose,  Model: Bose TV Speaker

#ifndef IR_BOSE_H_
#define IR_BOSE_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendBose(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat);

bool decodeBose(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

#endif
