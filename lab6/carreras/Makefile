CC = gcc
CFLAGS = -Wall -Wextra

all: race

race: race.o player.o
	$(CC) $(CFLAGS) race.o player.o -o race

race.o: race.c player.h
	$(CC) $(CFLAGS) -c race.c

player.o: player.c player.h
	$(CC) $(CFLAGS) -c player.c

clean:
	rm -f *.o race
