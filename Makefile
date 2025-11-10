 # Minimal Makefile for lab5

CC := g++
CFLAGS := -std=c++11 -Wall -Wextra -O2
LDFLAGS :=

TARGET := smm
SRC := smm.cpp

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
