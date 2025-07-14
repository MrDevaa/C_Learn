CC = gcc
CFLAGS = -Wall

all: nombre_mystere

nombre_mystere: main.o game.o
    $(CC) $(CFLAGS) -o nombre_mystere main.o game.o

main.o: main.c game.h
    $(CC) $(CFLAGS) -c main.c

game.o: game.c game.h
    $(CC) $(CFLAGS) -c game.c

clean:
    rm -f *.o nombre_mystere
