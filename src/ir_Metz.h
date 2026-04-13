// Copyright 2020 David Conran (crankyoldgit)
// Supports:
//   Brand: Metz

#ifndef IR_METZ_H_
#define IR_METZ_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendMetz(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat);
uint32_t encodeMetz(const uint8_t address, const uint8_t command,
                    const bool toggle);
bool decodeMetz(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

#endif
