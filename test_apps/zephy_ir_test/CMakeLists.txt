cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(ir_test)

target_sources(app PRIVATE src/main.c)

set(IR_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/../../src)

file(GLOB IR_SOURCES ${IR_LIB_DIR}/ir_*.c ${IR_LIB_DIR}/irtext.c)
target_sources(app PRIVATE ${IR_SOURCES})
target_include_directories(app PRIVATE ${IR_LIB_DIR})

target_compile_definitions(app PRIVATE SEND_AC_ALL=true DECODE_AC_ALL=true)

if(NOT IR_LOCALE_OVERRIDE)
  #set(IR_LOCALE_OVERRIDE "fr-FR")
  set(IR_LOCALE_OVERRIDE "en-US")
endif()
target_compile_definitions(app PRIVATE _IR_LOCALE_=${IR_LOCALE_OVERRIDE})
