# SPDX-License-Identifier: GPL-2.0
# Copyright (c) 2015-2019 TrustKernel Incorporated

obj-y += tkcore_drv.o

TKCORE_DIR := $(srctree)/drivers/tee/tkcore

ccflags-y += -I$(TKCORE_DIR)/include/arm_common
ccflags-y += -I$(TKCORE_DIR)/include/linux
ccflags-y += -I$(TKCORE_DIR)/include
ccflags-y += -I$(TKCORE_DIR)/core

tkcore_drv-objs:= \
		tee_tz_drv.o \
		tee_smc_xfer.o \
		tee_mem.o \
		handle.o
