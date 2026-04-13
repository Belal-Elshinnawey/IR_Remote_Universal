// Copyright 2017 David Conran

#include <stdint.h>
#include "ir_Send.h"
#include "ir_Class.h"
#include "ir_Sherwood.h"

void sendSherwood(ir_send_ctx_t *sctx, uint64_t data, uint16_t nbits, uint16_t repeat) {
  if (repeat < kSherwoodMinRepeat) {
      repeat = kSherwoodMinRepeat;
  }
  sendNEC(sctx, data, nbits, repeat);
}
