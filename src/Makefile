TARGET = ccc_remastered
OBJS = main.o settings.o exports.o
PRO ?= ../refs/gtpsp/procfw_sdk_prebuilt
INCDIR = $(PRO)/include
LIBDIR = $(PRO)/lib
CFLAGS = -O2 -Os -G0 -Wall -Wextra -fshort-wchar -fno-pic -mno-check-zero-division -fno-builtin
BUILD_PRX = 1
PRX_EXPORTS = exports.exp
USE_KERNEL_LIBS = 1
LIBS = -lpspsystemctrl_kernel
PSP_FW_VERSION = 661
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build_prx.mak
main.o: ../input.h ../sites.inc pressure.h disc.h ppsspp.h ../modern.h ../modern_code.h
settings.o: ../config.c ../input.h
	$(CC) $(CFLAGS) -c $< -o $@
