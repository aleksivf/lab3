CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Iinc
SRC = src/building.c src/deque.c src/sort.c src/generator.c src/io.c src/cli.c src/main.c
OBJ = $(SRC:src/%.c=build/%.o)
TARGET = bin/lab3

all: layout $(TARGET)

layout:
	@mkdir -p inc src build bin
	@for f in building deque sort generator io cli; do \
		[ -f $$f.h ] && mv -f $$f.h inc/ || true; \
		[ -f $$f.c ] && mv -f $$f.c src/ || true; \
	done
	@[ -f main.c ] && mv -f main.c src/ || true

$(TARGET): $(OBJ)
	@mkdir -p bin
	$(CC) $(CFLAGS) $^ -o $@

build/%.o: src/%.c
	@mkdir -p build
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build bin

.PHONY: all layout clean