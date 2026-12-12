CC = cc
CFLAGS = -Wall -Wextra
LDLIBS = -lcrypto

all: foominer fooblockcheck

foominer: foominer.o foominerlib.o
	$(CC) $(CFLAGS) foominer.o foominerlib.o -o foominer $(LDLIBS)

fooblockcheck: fooblockcheck.o foominerlib.o
	$(CC) $(CFLAGS) fooblockcheck.o foominerlib.o -o fooblockcheck $(LDLIBS)

foominer.o: foominer.c foominerlib.h
	$(CC) $(CFLAGS) -c foominer.c

fooblockcheck.o: fooblockcheck.c foominerlib.h
	$(CC) $(CFLAGS) -c fooblockcheck.c

foominerlib.o: foominerlib.c foominerlib.h
	$(CC) $(CFLAGS) -c foominerlib.c

.PHONY: all clean

clean:
	rm -f foominer fooblockcheck *.o *.solved
