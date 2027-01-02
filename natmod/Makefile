# Build ttfio as a native .mpy: make MPY_DIR=<micropython checkout> ARCH=x64
# SPDX-License-Identifier: MIT

# `make clean` needs MPY_DIR too: the build rules come from MicroPython.
ifeq ($(strip $(MPY_DIR)),)
$(error Set MPY_DIR to a MicroPython v1.29.0 checkout: make MPY_DIR=/path/to/micropython ARCH=x64)
endif

ARCH ?= x64
MOD = ttfio
SRC = ttfio_natmod.c ttfio_core.c
vpath ttfio_core.c ../src

# The shared build kit, cloned here at the pinned tag on the first build.
# Set NATMOD_DIR to use a checkout of your own.
NATMOD_KIT_REF ?= v0.2.2
NATMOD_DIR ?= $(CURDIR)/.natmod-$(NATMOD_KIT_REF)/natmod
NATMOD_BINDINGS = ../src/mod_ttfio.c
NATMOD_BINDING_OBJ = ttfio_natmod.o
NATMOD_LIBM = 1
ifeq ($(ARCH),rv32imc)
MICROPY_FLOAT_IMPL = float
endif

TTFIO_REVISION := $(shell git -C .. describe --always --dirty --abbrev=7 2>/dev/null || echo unknown)
CFLAGS += -I../src -I../third_party/stb_truetype -DTTFIO_REVISION='"$(TTFIO_REVISION)"'
CFLAGS += -Wno-unused-function -Wno-sign-compare

# The clone rule below must not become the default goal.
.DEFAULT_GOAL := all

$(NATMOD_DIR)/natmod.mk:
	git clone --quiet --depth 1 --branch $(NATMOD_KIT_REF) https://github.com/PyDevices/micropython-natmod $(dir $(NATMOD_DIR))
include $(NATMOD_DIR)/natmod.mk
