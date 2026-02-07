# MT25010
# Makefile for PA02
# MT25010
# AI Usage Declaration (as per PA02 guidelines):
#
# AI Tool Used:
# ChatGPT
#
# Purpose of AI usage:
# AI was used to generate a basic Makefile template
# for compiling C source files.
#
# Example prompt used:
# - "Write a simple Makefile to compile multiple C files using gcc."
#
# Author’s contribution:
# The Makefile was modified and tested by the author
# to correctly compile all components of the assignment.


CC = gcc
CFLAGS = -Wall -O2 -pthread
TARGETS = server_A1 client_A1 server_A2 client_A2 server_A3 client_A3

.PHONY: all clean run test

all: $(TARGETS)

server_A1: MT25010_PartA1_Server.c
	$(CC) $(CFLAGS) -o $@ $<

client_A1: MT25010_PartA1_Client.c
	$(CC) $(CFLAGS) -o $@ $<

server_A2: MT25010_PartA2_Server.c
	$(CC) $(CFLAGS) -o $@ $<

client_A2: MT25010_PartA2_Client.c
	$(CC) $(CFLAGS) -o $@ $<

server_A3: MT25010_PartA3_Server.c
	$(CC) $(CFLAGS) -o $@ $<

client_A3: MT25010_PartA3_Client.c
	$(CC) $(CFLAGS) -o $@ $<

run: all
	./MT25010_PartC_ExperimentScript.sh

test: all
	@echo "Quick test (5s, 2 threads, 1024 bytes)..."
	@./server_A1 8080 1024 &
	@sleep 2
	@./client_A1 127.0.0.1 8080 1024 2 5
	@killall server_A1 2>/dev/null || true

clean:
	rm -f $(TARGETS) *.o
	

distclean: clean
	rm -f *.csv *.txt *.log