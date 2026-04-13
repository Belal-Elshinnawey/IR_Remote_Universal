// Copyright 2015 Kristian Lauszus
// Copyright 2017 David Conran
#ifndef IR_JVC_H_
#define IR_JVC_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendJVC(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat);
uint16_t encodeJVC(uint8_t address, uint8_t command);
bool decodeJVC(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict);

#endif
