// Copyright 2017, 2018 David Conran
// Supports:
//   Brand: Pioneer

#ifndef IR_PIONEER_H_
#define IR_PIONEER_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendPioneer(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                 const uint16_t repeat);
uint64_t encodePioneer(const uint16_t address, const uint16_t command);
bool decodePioneer(decode_results *results, uint16_t offset,
                   const uint16_t nbits, const bool strict);

#endif
