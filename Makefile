CC = gcc
CFLAGS = -Wall -Wextra -pthread -std=c99
TARGET = santa_claus_simulation

all: $(TARGET)

$(TARGET): code.c
	$(CC) $(CFLAGS) code.c -o $(TARGET)

clean:
	rm -f $(TARGET)
