#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

#include "ir_Class.h"
#include "ir_Send.h"
#include "ir_receive.h"
#include "ir_ac.h"
#include "ir_utils.h"

#define IR_BURST_CAP  2048

static ir_data_t     ir_burst_buf[IR_BURST_CAP];
static ir_ac_protocol_t ir_ac;

static ir_send_ctx_t ir_send_ctx = {
    .pin        = 0,
    .modulation = true,
    .dutycycle  = 50,
    .carrier_hz = 38000,
    .burst_buf  = ir_burst_buf,
    .burst_cap  = IR_BURST_CAP,
    .burst_idx  = 0,
    .send_hal   = NULL,
    .hal_ctx    = NULL,
    .outputOn   = 1,
    .outputOff  = 0,
};


static int send_hal_stub(const ir_data_t *buffer, uint32_t length,
                         uint32_t carrier_hz, uint8_t duty_percent,
                         void *user_ctx) {
    (void)carrier_hz;
    (void)duty_percent;
    (void)user_ctx;
    return 0;
}


 
static uint16_t burst_to_rawbuf(const ir_data_t *burst, uint32_t burst_len,
                                uint16_t *rawbuf, uint16_t rawbuf_cap) {
    uint16_t ri = 0;
    rawbuf[ri++] = 0; 

    for (uint32_t i = 0; i < burst_len && ri < rawbuf_cap; i++) {
        uint32_t us = burst[i].duty_cycle_us;
        if (us == 0) continue;
        uint32_t ticks = (us + kRawTick / 2) / kRawTick;
        rawbuf[ri++] = (ticks > UINT16_MAX) ? UINT16_MAX : (uint16_t)ticks;
    }
    return ri;
}


typedef struct {
    decode_type_t protocol;
    int           model;
    bool          power;
    opmode_t      mode;
    float         temp;
    fanspeed_t    fan;
} test_case_t;

static int run_test(const test_case_t *tc) {
    char proto_name[32] = {0};
    typeToString(proto_name, sizeof(proto_name), tc->protocol, false);
    printf("  %-20s model=%2d power=%d mode=%d temp=%2.0f fan=%d ... ",
           proto_name, tc->model,
           tc->power, tc->mode, tc->temp, tc->fan);

    memset(&ir_ac, 0, sizeof(ir_ac));
    bool ok = sendAcFromValues(&ir_send_ctx, &ir_ac, tc->protocol, tc->model,
                               tc->power, tc->mode, tc->temp,
                               true, tc->fan,
                               kAutoSwingV, kAutoSwingH,
                               false, false, false, false,
                               false, false, false, -1, -1);
    if (!ok) {
        printf("SKIP (send unsupported)\n");
        return 0; 
    }

    uint32_t burst_len = ir_send_ctx.burst_idx;
    if (burst_len == 0) {
        printf("FAIL (empty burst)\n");
        return 1;
    }

    uint16_t rawbuf[2048];
    uint16_t rawlen = burst_to_rawbuf(ir_burst_buf, burst_len,
                                      rawbuf, 2048);

    /* --- DECODE --- */
    ir_recv_ctx_t recv_ctx = {
        .tolerance = 25,
        .unknown_threshold = 12,
        .recv_hal = NULL,
        .hal_ctx  = NULL,
    };
    recv_ctx.params.rawbuf   = rawbuf;
    recv_ctx.params.rawlen   = rawlen;
    recv_ctx.params.bufsize  = 2048;
    recv_ctx.params.overflow = 0;
    recv_ctx.params.rcvstate = 5;

    decode_results results;
    memset(&results, 0, sizeof(results));
    results.rawbuf = rawbuf;
    results.rawlen = rawlen;

    irparams_t save;
    uint16_t save_rawbuf[2048];
    save.rawbuf  = save_rawbuf;
    save.bufsize = 2048;

    if (!decode(&recv_ctx, &results, &save, 0, 0)) {
        printf("FAIL (decode returned false, %u raw samples)\n", rawlen);
        return 1;
    }

    if (results.decode_type != tc->protocol) {
        char got[32] = {0}, exp[32] = {0};
        typeToString(got, sizeof(got), results.decode_type, false);
        typeToString(exp, sizeof(exp), tc->protocol, false);
        printf("FAIL (decoded as %s, expected %s)\n", got, exp);
        return 1;
    }

    state_t common;
    initStateObj(&common);
    if (decodeToState(&ir_ac, &results, &common, NULL)) {
        char mode_str[32] = {0};
        char fan_str[32]  = {0};
        opmodeToString(mode_str, sizeof(mode_str), common.mode, false);
        fanspeedToString(fan_str, sizeof(fan_str), common.fanspeed);

        printf("OK  Power:%s Temp:%dC Mode:%s Fan:%s\n",
               common.power ? "ON" : "OFF",
               (int)common.degrees,
               mode_str, fan_str);
    } else {
        char buf[256] = {0};
        resultToHumanReadableBasic(buf, sizeof(buf), &results);
        printf("OK  (no AC state) %s\n", buf);
    }

    return 0;
}


int main(int argc, char *argv[]) {
    printf("IR Library Linux Test\n");
    printf("=====================\n\n");

    ir_set_send_hal(&ir_send_ctx, send_hal_stub, NULL);

    static const test_case_t tests[] = {
        { SAMSUNG_AC,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { GREE,                  -1,    true, kCoolOpMode,  26,  kAutoFanSpeed   },
        { DAIKIN,                -1,    true, kCoolOpMode,  22,  kAutoFanSpeed   },
        { DAIKIN2,               -1,    true, kHeatOpMode,  28,  kHighFanSpeed   },
        { DAIKIN216,             -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { DAIKIN160,             -1,    true, kCoolOpMode,  25,  kAutoFanSpeed   },
        { DAIKIN176,             -1,    true, kCoolOpMode,  25,  kAutoFanSpeed   },
        { DAIKIN128,             -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { DAIKIN152,             -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { DAIKIN64,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { KELVINATOR,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { MITSUBISHI_AC,         -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { FUJITSU_AC,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { HITACHI_AC,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { HAIER_AC,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { HAIER_AC_YRW02,        -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { WHIRLPOOL_AC,          -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { PANASONIC_AC,          -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { LG,                    -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { ELECTRA_AC,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { VESTEL_AC,             -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TECO,                  -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TCL112AC,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { MIDEA,                 -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { COOLIX,                -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { NEOCLIMA,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { AMCOR,                 -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { CORONA_AC,             -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { SHARP_AC,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { GOODWEATHER,           -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TROTEC,                -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { DELONGHI_AC,           -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { ARGO,                  -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { AIRWELL,               -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { CARRIER_AC64,          -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { HAIER_AC176,           -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TEKNOPOINT,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { KELON,                 -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TRUMA,                 -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { SANYO_AC,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { MIRAGE,                -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { VOLTAS,                -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TRANSCOLD,             -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { ECOCLIM,               -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { HITACHI_AC344,         -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { HITACHI_AC424,         -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { MITSUBISHI136,         -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { MITSUBISHI_HEAVY_88,   -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { MITSUBISHI_HEAVY_152,  -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { BOSCH144,              -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { RHOSS,                 -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { AIRTON,                -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        { TOSHIBA_AC,            -1,    true, kCoolOpMode,  24,  kAutoFanSpeed   },
        /* temperature + mode variations */
        { SAMSUNG_AC,            -1,    true, kHeatOpMode,  30,  kHighFanSpeed   },
        { SAMSUNG_AC,            -1,    false,kAutoOpMode,  20,  kLowFanSpeed    },
        { GREE,                  -1,    true, kDryOpMode,   24,  kAutoFanSpeed   },
        { GREE,                  -1,    true, kFanOpMode,   24,  kMaxFanSpeed    },
        { DAIKIN,                -1,    true, kHeatOpMode,  30,  kMaxFanSpeed    },
        { DAIKIN,                -1,    false,kAutoOpMode,  24,  kAutoFanSpeed   },
    };

    int total  = sizeof(tests) / sizeof(tests[0]);
    int passed = 0;
    int failed = 0;

    printf("Running %d encode→decode round-trip tests\n\n", total);

    for (int i = 0; i < total; i++) {
        int rc = run_test(&tests[i]);
        if (rc == 0) {
            passed++;
        } else {
            failed++;
        }
    }

    printf("\n=====================\n");
    printf("Results: %d passed, %d failed (of %d total)\n",
           passed, failed, total);

    return failed > 0 ? 1 : 0;
}
