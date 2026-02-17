CC = gcc
CPPFLAGS =
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla
LDFLAGS =
DBG = gdb

UTILS = utils/m_err.c utils/hmap.c utils/xmalloc.c utils/array.c utils/io_backend.c
SRCS = main.c

OBJS = ${SRCS:.c=.o} ${UTILS:.c=.o}
BIN = cbtc

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) -o $(BIN) $(OBJS) $(LDFLAGS)

$(OBJS): $(SRCS)

dev: CFLAGS += -g
dev: $(BIN)

asan: CFLAGS += -g -fsanitize=address
asan: LDFLAGS += -fsanitize=address
asan: $(BIN)

gdb: dev
	$(DBG) --args $(BIN)

.PHONY: clean all dev dev asan gdb

clean:
	$(RM) $(OBJS)

clean-all: clean
	$(RM) $(BIN)
