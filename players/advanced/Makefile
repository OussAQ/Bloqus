CC=gcc
CFLAGS=-Wall -Wextra -pedantic
CPPFLAGS=-I./$(INC_DIR)
LIB=-lm

SRC_DIR=src
INC_DIR=include

EXEC=main

.PHONY: all clean distclean

all: $(EXEC)

$(EXEC): $(SRC_DIR)/main.o $(SRC_DIR)/board.o $(SRC_DIR)/piece.o
	$(CC) $^ -o $@

$(SRC_DIR)/main.o: $(SRC_DIR)/main.c $(INC_DIR)/board.h $(INC_DIR)/matrix.h $(INC_DIR)/piece.h
$(SRC_DIR)/board.o: $(SRC_DIR)/board.c $(INC_DIR)/matrix.h $(INC_DIR)/board.h
$(SRC_DIR)/piece.o: $(SRC_DIR)/piece.c $(INC_DIR)/piece.h $(INC_DIR)/board.h $(INC_DIR)/matrix.h

$(SRC_DIR)/%.o:
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRC_DIR)/*.o

distclean: clean
	rm -f $(EXEC)