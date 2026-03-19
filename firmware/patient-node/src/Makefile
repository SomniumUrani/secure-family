PROJECT = awesomesauce
BUILD_DIR = bin

# SHARED_DIR = ../shared
CFILES = main.c
CFILES += utils.c system.c data.c


DEVICE=stm32f411CEU6
OOCD_FILE = board/stm32f4discovery.cfg

VPATH += $(SHARED_DIR)
INCLUDES += $(patsubst %,-I%, . $(SHARED_DIR))
OPENCM3_DIR=../libopencm3

include $(OPENCM3_DIR)/mk/genlink-config.mk
include ../rules.mk
include $(OPENCM3_DIR)/mk/genlink-rules.mk
