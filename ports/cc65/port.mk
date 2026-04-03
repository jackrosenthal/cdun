BOARD       ?= c64
CC          = cl65
CFLAGS      = --standard c89 -O -I. -DDUN_NO_SAVE -DDUN_NO_WIZARD -t $(BOARD)
PORT_SRCS   = ports/cc65/console.c ports/cc65/init.c
PORT_HDRS   =
TARGET_EXT  = .$(BOARD)
