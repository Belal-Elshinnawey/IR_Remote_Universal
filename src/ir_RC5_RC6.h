// Copyright 2009 Ken Shirriff
// Copyright 2017 David Conran
#ifndef IR_RC5_RC6_H_
#define IR_RC5_RC6_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendRC5(ir_send_ctx_t *sctx, const uint64_t data, uint16_t nbits, const uint16_t repeat);
uint16_t encodeRC5(const uint8_t address, const uint8_t command,
                   const bool key_released);
uint16_t encodeRC5X(const uint8_t address, const uint8_t command,
                    const bool key_released);
uint64_t encodeRC6(const uint32_t address, const uint8_t command,
                   const uint16_t mode);
void sendRC6(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits, const uint16_t repeat);
bool decodeRC5(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict);
bool decodeRC6(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict);

#endif
