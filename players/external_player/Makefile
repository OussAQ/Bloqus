CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99
LDFLAGS = -lm

SOURCES = smart_player.c
EXECUTABLE = smart_player

all: $(EXECUTABLE)

$(EXECUTABLE): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(EXECUTABLE) $(LDFLAGS)

clean:
	rm -f $(EXECUTABLE)

.PHONY: all clean 