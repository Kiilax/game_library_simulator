CC = gcc
CFLAGS = -Wall
OBJ = obj/serveur.o obj/bdd.o
EXEC = bin/serveur
.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJ)
	mkdir -p bin
	$(CC) $(OBJ) -o $(EXEC)

obj/serveur.o: serveur.c bdd.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c serveur.c -o obj/serveur.o

obj/bdd.o: bdd.c bdd.h
	mkdir -p obj
	$(CC) $(CFLAGS) -c bdd.c -o obj/bdd.o

clean:
	rm -f $(OBJ) $(EXEC)

clean_obj:
	rm -f $(OBJ)
