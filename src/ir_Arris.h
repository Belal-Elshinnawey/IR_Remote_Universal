// Copyright 2021 David Conran
#ifndef IR_ARRIS_H_
#define IR_ARRIS_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendArris(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
               const uint16_t repeat);
uint32_t toggleArrisRelease(const uint32_t data);
uint32_t encodeArris(const uint32_t command, const bool release);

bool decodeArris(decode_results *results, uint16_t offset,
                 const uint16_t nbits, const bool strict);

#endif
