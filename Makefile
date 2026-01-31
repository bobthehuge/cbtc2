CC = gcc
CPPFLAGS =
CFLAGS = -std=c99 -pedantic -Werror -Wall -Wextra -Wvla
LDFLAGS =
DBG = gdb

SRCS = main.c m_err.c
OBJS = ${SRCS:.c=.o}
BIN = cbtc

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) -o $(BIN) $(SRCS) $(LDFLAGS)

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
