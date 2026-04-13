// Copyright 2017 David Conran
#ifndef IR_PRONTO_H_
#define IR_PRONTO_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendPronto(ir_send_ctx_t *sctx, uint16_t data[], uint16_t len, uint16_t repeat);

#endif
