CC = gcc
CFLAGS = -Wall
OBJ_DIR = obj
BIN_DIR = bin
SRC = serveur.c bdd.c
OBJ = $(OBJ_DIR)/serveur.o $(OBJ_DIR)/bdd.o
EXEC = $(BIN_DIR)/serveur

.PHONY: all clean clean_obj

all: $(EXEC)

$(EXEC): $(OBJ)
	mkdir -p $(BIN_DIR)
	$(CC) $(OBJ) -o $(EXEC)

$(OBJ_DIR)/%.o: %.c
	mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXEC)

clean_obj:
	rm -f $(OBJ)
