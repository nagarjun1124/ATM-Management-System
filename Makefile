CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = atm
SOURCES = main.c atm.c

all: $(TARGET)

$(TARGET): $(SOURCES) atm.h
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
