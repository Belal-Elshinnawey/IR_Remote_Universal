cmake_minimum_required(VERSION 3.16)
project(ir_test_linux C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ---------- IR library sources ----------
set(IR_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../src)

file(GLOB IR_SOURCES ${IR_LIB_DIR}/ir_*.c ${IR_LIB_DIR}/irtext.c)

# ---------- test binary ----------
add_executable(ir_test
    src/main.c
    ${IR_SOURCES}
)

target_include_directories(ir_test PRIVATE ${IR_LIB_DIR})

target_compile_definitions(ir_test PRIVATE
    SEND_AC_ALL=true
    DECODE_AC_ALL=true
)

# Locale: override with -DIR_LOCALE_OVERRIDE=xx-XX, default fr-FR
if(NOT IR_LOCALE_OVERRIDE)
    #set(IR_LOCALE_OVERRIDE "fr-FR")
    set(IR_LOCALE_OVERRIDE "en-US")
endif()
target_compile_definitions(ir_test PRIVATE _IR_LOCALE_=${IR_LOCALE_OVERRIDE})

# gc-sections to strip unused protocol code
target_compile_options(ir_test PRIVATE
    -Wall -Wextra -Wno-unused-parameter -Wno-sign-compare
    -ffunction-sections -fdata-sections
)
target_link_options(ir_test PRIVATE -Wl,--gc-sections)
