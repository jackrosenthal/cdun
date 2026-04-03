WATCOM      ?= /opt/watcom
export WATCOM
export EDPATH = $(WATCOM)/eddat
export INCLUDE = $(WATCOM)/lh
PATH := $(WATCOM)/binl64:$(WATCOM)/binl:$(PATH)
export PATH
CC          = owcc
CFLAGS      = -b com -march=i86 -mcmodel=t -std=c89 -I. -I$(WATCOM)/h -Wall -O2 -DDUN_NO_WIZARD
PORT_SRCS   = ports/dos/console.c ports/dos/init.c dun_save.c
PORT_HDRS   = dun_save.h
TARGET_EXT  = .com
