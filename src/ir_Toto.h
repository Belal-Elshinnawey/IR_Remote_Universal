// Copyright 2022 David Conran (crankyoldgit)
#ifndef IR_TOTO_H_
#define IR_TOTO_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendToto(ir_send_ctx_t *sctx, const uint64_t data, const uint16_t nbits,
              const uint16_t repeat);
bool decodeToto(decode_results *results, uint16_t offset,
                const uint16_t nbits, const bool strict);

#endif
