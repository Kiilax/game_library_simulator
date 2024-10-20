#ifndef BDD_H
#define BDD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>

#define EXISTE 1
#define NBRE 2
#define AJOUT 3
#define SUPPR 4
#define COMBAT 5
#define LANCE 6

#define NOBLOC 0
#define BLOC 1

typedef struct
{
    char nomJeu[25];
    char *code; // NULL si le jeu n’a pas encore été téléchargé
} Jeu;

typedef struct
{
    Jeu tabJeu[100];
    int nbJeux;
} BaseDeDonnees;

typedef struct
{
    int codeOp;
    BaseDeDonnees *bdd;
    char *nomJeu;
    char *param;
} Thready;

typedef struct
{
    pthread_t thTab[10];
    int nbTh;
} Threads;

typedef struct
{
    int codeOp; // Code de l’opération// 1 : test, 2 : ajout ...
    char nomJeu[25];
    char param[200]; // Adresse de téléchargement
    int flag;        // 0 par défaut : contiendra des informations sur la demande elle-même (vu plus tard)
} DemandeOperation;

int chercheJeu(BaseDeDonnees *bdd, char *nomJeu);
int afficheNbJeuxTelecharges(BaseDeDonnees *bdd);
int ajouterJeu(BaseDeDonnees *bdd, char *nomJeu, char *adresse);
int supprimerJeu(BaseDeDonnees *bdd, char *nomJeu);

void simulerCombat(BaseDeDonnees *bdd, char *nomJeu);
void lancerJeu(BaseDeDonnees *bdd, char *nomJeu);

#endif