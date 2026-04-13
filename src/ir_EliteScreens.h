// Copyright 2020 David Conran
// Supports:
//   Brand: Elite Screens,  Model: Spectrum series

#ifndef IR_ELITESCREENS_H_
#define IR_ELITESCREENS_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendElitescreens(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
bool decodeElitescreens(decode_results *results, uint16_t offset,
                        const uint16_t nbits, const bool strict);

#endif
