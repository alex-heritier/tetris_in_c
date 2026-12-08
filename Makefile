SRC := $(wildcard *.c)
OBJ := $(SRC:.c=.o)

CFLAGS = -Wall -fsanitize=address,undefined
RAYLIB := $(shell pkg-config --libs --cflags raylib) 

.PHONY: run

run:
	cc ${CFLAGS} ${SRC} ${RAYLIB} -o tetris && ./tetris

%.o: %.c
	cc $(CFLAGS) -c $< -o $@
