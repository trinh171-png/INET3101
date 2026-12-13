# Compiler and compiler flags
CC = gcc
CFLAGS = -Wall -Wextra

# Build all programs
.PHONY: all clean

all: airline server client

# Local airline reservation system
airline: main.c reservation.c database.c reservation.h database.h
	$(CC) $(CFLAGS) main.c reservation.c database.c -o airline -lgdbm

# Multithreaded TCP server
server: server.c reservation.c database.c hold.c waitlist.c logger.c reservation.h database.h hold.h waitlist.h logger.h
	$(CC) $(CFLAGS) server.c reservation.c database.c hold.c waitlist.c logger.c -o server -lgdbm -pthread

# TCP client
client: client.c
	$(CC) $(CFLAGS) client.c -o client

# Remove compiled files
clean:
	rm -f airline server client *.o