// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran
#ifndef IR_WHYNTER_H_
#define IR_WHYNTER_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendWhynter(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat);
bool decodeWhynter(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

#endif
