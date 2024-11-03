CC = gcc
CFLAGS = -Wall
OBJDIR = obj
OBJ = $(OBJDIR)/serveur.o $(OBJDIR)/bdd.o
EXEC = bin/serveur bin/afficheJeuServeur bin/ajoutJeuServeur bin/chercheJeuServeur bin/lancerJeuServeur bin/simuleCombatServeur bin/supprimerJeuServeur
.PHONY: all clean

all: $(EXEC)

$(EXEC): $(OBJ)
	mkdir -p bin
	$(CC) $(OBJ) -o $(EXEC)

$(OBJDIR)/serveur.o: serveur.c bdd.h
	mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c serveur.c -o $(OBJDIR)/serveur.o

$(OBJDIR)/bdd.o: bdd.c bdd.h
	mkdir -p $(OBJDIR)
	$(CC) $(CFLAGS) -c bdd.c -o $(OBJDIR)/bdd.o

clean:
	rm -f $(OBJ) $(EXEC)

clean_obj:
	rm -f $(OBJ)
