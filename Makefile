CC = gcc

CFLAGS = -Wall -Wextra -g -O0 -Iinclude
LIBS = -lncurses

SRC = src/main.c src/render.c src/input.c src/game.c

snake: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o snake $(LIBS)

run: snake
	./snake

clean:
	rm -f snake