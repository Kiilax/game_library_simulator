#ifndef BDD_H
#define BDD_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define EXISTE 1
#define NBRE 2
#define AJOUT 3
#define SUPPR 4
#define COMBAT 5
#define LANCE 6

#define BLOC 1
#define NON_BLOC 0

// Structure de données d'un jeu avec son nom et son code
typedef struct Jeu
{
    char nomJeu[25];
    char *code; // NULL si le jeu n’a pas encore été téléchargé
} Jeu;

// Structure de données de la base de données avec un tableau de jeux et le nombre de jeux
typedef struct BaseDeDonnees
{
    Jeu tabJeu[100];
    int nbJeux;
} BaseDeDonnees;

// Structure de données d'une demande d'opération avec le code de l'opération, le nom du jeu, le paramètre et le flag
typedef struct DemandeOperation
{
    int codeOp; // Code de l’opération// 1 : test, 2 : ajout ...
    char nomJeu[25];
    char param[200]; // Adresse de téléchargement
    int flag;        // 0 par défaut : contiendra des informations sur la demande elle-même (vu plus tard)
} DemandeOperation;

#endif