CC = gcc
CFLAGS = -Wall
OBJ_DIR = obj
BIN_DIR = bin
SRC = $(wildcard *.c)
EXEC = $(patsubst %.c,$(BIN_DIR)/%,$(SRC))

# .PHONY: all clean clean_obj

all: $(EXEC)

$(BIN_DIR)/%: $(OBJ_DIR)/%.o
	mkdir -p $(BIN_DIR)
	mkdir -p files
	$(CC) $< -g -o $@

$(OBJ_DIR)/%.o: %.c bdd.h
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ_DIR)/*.o $(BIN_DIR)/*

clean_obj:
	rm -f $(OBJ_DIR)/*.o
