// Copyright 2016 Hisham Khalifa
// Copyright 2017 David Conran
#ifndef IR_GLOBALCACHE_H_
#define IR_GLOBALCACHE_H_

#include "ir_Class.h"
#include "ir_Send.h"
#include "stdint.h"
#include "stdbool.h"

void sendGC(ir_send_ctx_t *sctx, uint16_t buf[], uint16_t len);

#endif
