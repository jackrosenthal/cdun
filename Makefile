CC     = cc
CFLAGS = -ansi -pedantic -Wall -O2

# cc65 settings (set TARGET to your platform, e.g. c64, apple2, atari, dos)
CC65    = cl65
CC65FLAGS = --standard c89 -O
CC65TARGET = c64

SRCS = main.c \
       dun_str_common.c \
       dun_str_stdlib.c \
       dun_data.c \
       dun_state.c \
       dun_obj.c \
       dun_room.c \
       dun_move.c \
       dun_verbs.c \
       dun_parse.c \
       dun_unix.c \
       dun_dos.c \
       dun_save.c

CC65SRCS = main.c \
       dun_str_common.c \
       dun_str_conio.c \
       dun_data.c \
       dun_state.c \
       dun_obj.c \
       dun_room.c \
       dun_move.c \
       dun_verbs.c \
       dun_parse.c \
       dun_unix.c \
       dun_dos.c

TARGET = dunnet

$(TARGET): $(SRCS) dun_types.h dun_str.h dun_data.h dun_state.h dun_obj.h dun_room.h dun_move.h dun_verbs.h dun_parse.h dun_unix.h dun_dos.h dun_save.h
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

# cc65 cross-compile target (save/restore omitted: no filesystem on most targets)
$(TARGET).cc65: $(CC65SRCS) dun_types.h dun_str.h
	$(CC65) $(CC65FLAGS) -DDUN_NO_SAVE -t $(CC65TARGET) -o $(TARGET).cc65 $(CC65SRCS)

clean:
	rm -f $(TARGET) $(TARGET).cc65 *.o

.PHONY: clean
