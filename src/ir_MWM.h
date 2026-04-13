// Copyright 2018 Brett T. Warden
// Supports:
//   Brand: Disney,  Model: Made With Magic

#ifndef IR_MWM_H_
#define IR_MWM_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendMWM(ir_send_ctx_t *sctx, const unsigned char data[], const uint16_t nbytes,
             const uint16_t repeat);
bool decodeMWM(decode_results *results, uint16_t offset,
               const uint16_t nbits, const bool strict);

#endif
