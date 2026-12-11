# ============================================================
# Sistema de Videolocadora - Makefile
# ============================================================
CC      := gcc
CFLAGS  ?= -std=c11 -Wall -Wextra -Werror -O2
TARGET  := bin/program
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:.c=.o)
HEADERS := $(wildcard src/*.h)

.PHONY: all run clean reset help

all: $(TARGET)

$(TARGET): $(OBJ) | bin
	$(CC) $(CFLAGS) -o $@ $(OBJ)

bin:
	mkdir -p bin

src/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	@./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)

reset: clean
	rm -rf data

help:
	@echo "make        - compila o sistema em bin/program"
	@echo "make run    - compila e executa"
	@echo "make clean  - remove objetos e binario"
	@echo "make reset  - remove objetos, binario e dados gerados"
