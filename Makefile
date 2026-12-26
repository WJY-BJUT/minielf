CC       ?= cc
CFLAGS   ?= -std=c11 -O2 -Wall -Wextra -Werror -pedantic
CPPFLAGS += -Isrc

TARGET := minielf
SRCS   := src/main.c src/elf.c
OBJS   := $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

src/%.o: src/%.c src/elf.h
	$(CC) $(CFLAGS) $(CPPFLAGS) -c -o $@ $<

test: $(TARGET)
	sh tests/run_tests.sh

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all test clean
