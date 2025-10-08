CC = gcc
CFLAGS = -Wall -g
OBJ = environment.o window.o snake.o

all: snake

snake: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) -lncurses

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) snake