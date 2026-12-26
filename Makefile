CC=g++
CFLAGS=-Wall -Wextra -std=c++17
SRCS=$(wildcard src/*.cpp) $(wildcard tests/*.cpp)
OBJS=$(SRCS:.cpp=.o)
BIN=bin/zero_copy_userspace_packet_filter_rbfcfw

all: 
	$(CC) $(CFLAGS) -o $(BIN) $(SRCS)
tests: all
	@echo "Running unit and integration tests..."
	make test

test:
	$(MAKE) -C tests
