CC = gcc
CFLAGS = -Wall -g
OBJ_DIR = obj
BIN_DIR = bin

all: $(BIN_DIR)/serveur $(BIN_DIR)/client

$(OBJ_DIR)/serveur.o: serveur.c bdd.h serveur.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c serveur.c -o $@

$(OBJ_DIR)/bdd.o: bdd.c bdd.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c bdd.c -o $@

$(BIN_DIR)/serveur: $(OBJ_DIR)/serveur.o $(OBJ_DIR)/bdd.o
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

$(OBJ_DIR)/client.o: client.c bdd.h client.h
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) -c client.c -o $@

$(BIN_DIR)/client: $(OBJ_DIR)/client.o
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $^ -o $@

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)

clean_obj:
	rm -rf $(OBJ_DIR)
