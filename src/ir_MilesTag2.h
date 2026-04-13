// Copyright 2021 Victor Mukayev (vitos1k)
// Copyright 2021 David Conran (crankyoldgit)
// Supports:
//   Brand: MilesTag2

#ifndef IR_MILESTAG2_H_
#define IR_MILESTAG2_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendMilestag2(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                   const uint16_t repeat);
bool decodeMilestag2(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);

#endif
