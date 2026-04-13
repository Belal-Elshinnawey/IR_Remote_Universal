// Copyright 2017 David Conran
// Supports:
//   Brand: Sherwood,  Model: RC-138 remote
//   Brand: Sherwood,  Model: RD6505(B) Receiver

#ifndef IR_SHERWOOD_H_
#define IR_SHERWOOD_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendSherwood(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);

#endif
