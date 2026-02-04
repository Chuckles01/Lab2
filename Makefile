CC=gcc
CFLAGS=-Wall -Wextra -std=c11

all: process_sim

process_sim: process_sim.c
	$(CC) $(CFLAGS) process_sim.c -o process_sim

clean:
	rm -f process_sim
