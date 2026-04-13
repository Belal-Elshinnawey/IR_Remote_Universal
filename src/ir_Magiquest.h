// Copyright 2017 Jason kendall, David Conran
// Supports:
//   Brand: MagiQuest,  Model: Wand

#ifndef IR_MAGIQUEST_H_
#define IR_MAGIQUEST_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendMagiQuest(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
                   const uint16_t repeat);
uint64_t encodeMagiQuest(const uint32_t wand_id, const uint16_t magnitude);
bool decodeMagiQuest(decode_results *results, uint16_t offset,
                     const uint16_t nbits, const bool strict);

#endif
