#!/bin/bash
# Build + run the Linux test with every supported locale.
# Usage: bash test_locales.sh

set -e
cd "$(dirname "$0")"

LOCALES=(en-AU en-UK en-US en-IE fr-FR es-ES it-IT pt-BR de-DE de-CH ru-RU sv-SE zh-CN)
PASS=0
FAIL=0
FAILED_LIST=""

for loc in "${LOCALES[@]}"; do
    echo "========== $loc =========="
    rm -rf build
    cmake -B build -DCMAKE_BUILD_TYPE=Release -DIR_LOCALE_OVERRIDE="$loc" > /dev/null 2>&1
    cmake --build build -j$(nproc) > /tmp/ir_linux_build_${loc}.log 2>&1

    if [ $? -ne 0 ]; then
        echo "  BUILD FAIL — see /tmp/ir_linux_build_${loc}.log"
        FAIL=$((FAIL + 1))
        FAILED_LIST="$FAILED_LIST $loc(build)"
        continue
    fi

    if ./build/ir_test > /tmp/ir_linux_run_${loc}.log 2>&1; then
        RESULTS=$(tail -1 /tmp/ir_linux_run_${loc}.log)
        echo "  PASS  $RESULTS"
        PASS=$((PASS + 1))
    else
        RESULTS=$(tail -1 /tmp/ir_linux_run_${loc}.log)
        echo "  FAIL  $RESULTS — see /tmp/ir_linux_run_${loc}.log"
        FAIL=$((FAIL + 1))
        FAILED_LIST="$FAILED_LIST $loc(run)"
    fi
done

echo ""
echo "=================================="
echo "Results: $PASS passed, $FAIL failed"
if [ $FAIL -gt 0 ]; then
    echo "Failed:$FAILED_LIST"
    exit 1
fi
echo "All locales pass."
