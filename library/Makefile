CC=gcc
CFLAGS=-std=c2x -Iincludes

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

run: $(BIN)
	$(BIN)

build bin:
	mkdir -p $@

clean:
	rm -rf build bin

-include $(DEP)

# Usages
# $ make          # compila (cria build/ e bin/ sozinho)
# $ make run      # executa: 2 + 3 = 5 / 4 * 5 = 20
# $ make          # nada mudou → "Nothing to be done for 'all'."
# $ make clean    # apaga build/ e bin/
