// Copyright 2022 benjy3gg
// Copyright 2022 David Conran (crankyoldgit)
// Supports:
//   Brand: Clima-Butler,  Model: AR-715 remote
//   Brand: Clima-Butler,  Model: RCS-SD43UWI A/C

#ifndef IR_CLIMABUTLER_H_
#define IR_CLIMABUTLER_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendClimaButler(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                     const uint16_t repeat);

bool decodeClimaButler(decode_results *results, uint16_t offset,
                       const uint16_t nbits, const bool strict);

#endif
