#ifndef BDD_H
#define BDD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>

#define EXISTE 1
#define NBRE 2
#define AJOUT 3
#define SUPPR 4
#define COMBAT 5
#define LANCE 6

typedef struct {
    char nomJeu[25];
    char* code; //NULL si le jeu n’a pas encore été téléchargé
} Jeu;

extern Jeu tabJeu[100];
extern int nbJeux;

typedef struct {
    int codeOp; //Code de l’opération// 1 : test, 2 : ajout ...
    char nomJeu[25];
    char param[200]; // Adresse de téléchargement
    int flag; // 0 par défaut : contiendra des informations sur la demande elle-même (vu plus tard)
} DemandeOperation;

int chercheJeu(char* nomJeu);
int afficheNbJeuxTelecharges();
int ajouterJeu(char* nomJeu, char* adresse);
int supprimerJeu(char* nomJeu);

void simulerCombat(char* nomJeu);
void lancerJeu(char* nomJeu);

#endif