// Copyright 2021 David Conran (crankyoldgit)
#ifndef IR_TEKNOPOINT_H_
#define IR_TEKNOPOINT_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendTeknopoint(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
                    const uint16_t repeat);
bool decodeTeknopoint(decode_results *results, uint16_t offset,
                      const uint16_t nbits, const bool strict);

#endif
