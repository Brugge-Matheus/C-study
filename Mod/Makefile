CC=gcc
LIB_PATH=include
CFLAGS=-std=c23 -Wall -I$(LIB_PATH)
# CFLAGS=-std=c23 -Wall -Wextra -I$(LIB_PATH)

SRC=$(wildcard src/*.c)
OBJ=$(SRC:src/%.c=build/%.o)
DEP=$(OBJ:.o=.d)
BIN=bin/main

.PHONY: all run clean

all: $(BIN)

$(BIN): $(OBJ) | bin
	$(CC) $^ -o $@

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -MMD -MP -c $< -o $@

build bin:
	mkdir -p $@

run: $(BIN)
	./$(BIN)

clean:
	rm -rf build bin

-include $(DEP)

# Usages
# $ make          # compila (cria build/ e bin/ sozinho)
# $ make run      # executa: 2 + 3 = 5 / 4 * 5 = 20
# $ make          # nada mudou → "Nothing to be done for 'all'."
# $ make clean    # apaga build/ e bin/
