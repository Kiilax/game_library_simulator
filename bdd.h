#ifndef BDD_H
#define BDD_H

// INCLUDES :
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <pthread.h>

// CONSTANTES :
#define EXISTE 1
#define NBRE 2
#define AJOUT 3
#define SUPPR 4
#define COMBAT 5
#define LANCE 6

#define NOBLOC 0
#define BLOC 1

// STRUCTURES :
typedef struct // Structure d'un jeu
{
    char nomJeu[25];
    char *code; // NULL si le jeu n’a pas encore été téléchargé
} Jeu;

typedef struct // Structure qui stocke les jeux
{
    Jeu tabJeu[100];
    int nbJeux;
} BaseDeDonnees;

typedef struct // Structure de la demande à envoyer au thread
{
    int codeOp;
    BaseDeDonnees *bdd;
    char *nomJeu;
    char *param;
} DemandeToThread;

typedef struct // Structure qui stocke les threads non bloquants
{
    pthread_t thTab[10];
    int nbTh;
} Threads;

typedef struct // Structure pour les demandes d'opération
{
    int codeOp;
    char nomJeu[25];
    char param[200];
    int flag;
} DemandeOperation;

// FONCTIONS :
int chercheJeu(BaseDeDonnees *bdd, char *nomJeu);
int afficheNbJeuxTelecharges(BaseDeDonnees *bdd);
int ajouterJeu(BaseDeDonnees *bdd, char *nomJeu, char *adresse);
size_t supprimerJeu(BaseDeDonnees *bdd, char *nomJeu);

void simulerCombat(BaseDeDonnees *bdd, char *nomJeu);
void lancerJeu(BaseDeDonnees *bdd, char *nomJeu);

#endif