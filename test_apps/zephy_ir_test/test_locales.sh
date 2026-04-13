#!/bin/bash
# Build the IR test app with every supported locale to verify they all compile.
# Usage: source .venv/bin/activate && bash ir_test/test_locales.sh

set -e

LOCALES=(en-AU en-UK en-US en-IE fr-FR es-ES it-IT pt-BR de-DE de-CH ru-RU sv-SE zh-CN)
BOARD="esp32s3_devkitc/esp32s3/procpu"
PASS=0
FAIL=0
FAILED_LIST=""

cd "$(dirname "$0")"

for loc in "${LOCALES[@]}"; do
    echo "========== Building with locale: $loc =========="
    # Clean and build with locale override
    west build -b "$BOARD" --pristine \
        -- -DIR_LOCALE_OVERRIDE="$loc" \
        > /tmp/ir_build_${loc}.log 2>&1

    if [ $? -eq 0 ]; then
        SIZE=$(grep "irom0_0_seg:" /tmp/ir_build_${loc}.log | awk '{print $2, $3}')
        echo "  PASS  ($SIZE)"
        PASS=$((PASS + 1))
    else
        echo "  FAIL — see /tmp/ir_build_${loc}.log"
        FAIL=$((FAIL + 1))
        FAILED_LIST="$FAILED_LIST $loc"
    fi
done

echo ""
echo "=================================="
echo "Results: $PASS passed, $FAIL failed"
if [ $FAIL -gt 0 ]; then
    echo "Failed locales:$FAILED_LIST"
    exit 1
fi
echo "All locales build successfully."
