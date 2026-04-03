PORT ?= unix
include ports/$(PORT)/port.mk

COMMON_SRCS = main.c \
              dun_str_common.c \
              dun_pack_dict.c \
              dun_data.c \
              dun_rng.c \
              dun_state.c \
              dun_obj.c \
              dun_room.c \
              dun_move.c \
              dun_verbs.c \
              dun_parse.c \
              dun_unix.c \
              dun_dos.c

SRCS = $(COMMON_SRCS) $(PORT_SRCS)

COMMON_HDRS = dun_types.h dun_str.h dun_pack.h dun_port.h dun_data.h dun_rng.h \
              dun_state.h dun_obj.h dun_room.h dun_move.h dun_verbs.h \
              dun_parse.h dun_unix.h dun_dos.h dun_wizard.h

HDRS = $(COMMON_HDRS) $(PORT_HDRS)

TARGET = dunnet$(TARGET_EXT)

$(TARGET): $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f dunnet$(TARGET_EXT) *.o

.PHONY: clean
