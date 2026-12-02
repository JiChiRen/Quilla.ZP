# Copyright (c) 2026, JiChiRen Info. Tech.
# All rights reserved.
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the conditions of the BSD-3
# license referenced in the project LICENSE file are met.

cmake_minimum_required(VERSION 3.20.0)

find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(quilla_zp LANGUAGES C)

# System clock: the vendor SystemInit() (called from soc_early_init_hook)
# selects its PLL scenario through __SYSTEM_CLOCK_* macros. The fork's stock
# gd32f50x file ships the 200 MHz HXTAL scenario (the highest within the
# GD32F502VE 200 MHz grade); the macro is injected here as a compile
# definition instead of editing the vendor source, the same mechanism
# upstream applies for GD32F405/407. The value matters: the SystemCoreClock
# initializer expands from this macro.
zephyr_compile_definitions(__SYSTEM_CLOCK_200M_PLL_HXTAL=200000000)

# Each Quilla-side capability is a separate translation unit registered
# through Zephyr's own mechanisms (SHELL_CMD_REGISTER, SYS_INIT, Kconfig,
# devicetree). Nothing is added to the upstream Zephyr tree.
target_sources(app PRIVATE
  src/main.c
  src/quilla_shell.c
  src/quilla_meta.c
  src/quilla_secver.c
  src/uart_tick.c
)

# quilla-version.h is the single source for the signed security version
# (QUILLA_APP_SECURITY_VERSION) and the QAV1 magic; it lives in the Quilla
# subtree shipped alongside this appliance. No Zephyr Kconfig knob for the
# version: override it per build with -DQUILLA_APP_SECURITY_VERSION=<n>.
target_include_directories(app PRIVATE
  src
  ${CMAKE_CURRENT_SOURCE_DIR}/../quilla/os/sys
)

# The QAV1 security-version record must sit at a fixed flash address because
# QBOOT reads it without a symbol table. A ROM_START linker snippet is the
# standard Zephyr way to reserve that slot; see app/linker/quilla-secver.ld.
# SORT_KEY places it after Zephyr's own vector-table snippets.
zephyr_linker_sources(ROM_START SORT_KEY 0x3secver linker/quilla-secver.ld)
