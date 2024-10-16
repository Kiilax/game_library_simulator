#include "bdd.h"

//Déclaration des variables globales
Jeu tabJeu[100];
int nbJeux = 2;

int chercheJeu(char* nomJeu) {
    for(int i = 0; i < nbJeux; i++) {
        if(strcmp(nomJeu, tabJeu[i].nomJeu) == 0) {
            printf("Jeu %s trouvé\n", nomJeu);
            return 0;
        }
    }
    printf("Jeu non trouvé\n");
    return -1;
}

int afficheNbJeuxTelecharges() {
    int nbJeuxTelecharges = 0;
    sleep(1);
    for(int i = 0; i < nbJeux; i++) {
        printf("Jeu n°%d : %s\n", i, tabJeu[i].nomJeu);
        if(tabJeu[i].code != NULL) {
            nbJeuxTelecharges++;
        }
    }
    if(nbJeuxTelecharges == 0) {
        printf("Aucun jeu disponible\n");
        return -1;
    }
    return nbJeuxTelecharges;
}

int ajouterJeu(char* nomJeu, char* adresse) {
    if(nbJeux < 100) {
        srand(time(NULL));
        int taille = rand() % 1001;

        strcpy(tabJeu[nbJeux].nomJeu, nomJeu); //Copie du nom du jeu

        tabJeu[nbJeux].code = malloc(taille * sizeof(char));
        for(int i = 0; i< taille;i++) tabJeu[nbJeux].code[i] = 's'; //Allocation de la mémoire pour le code
        if(tabJeu[nbJeux].code == NULL) {
            printf("Erreur d'allocation de mémoire\n");
            return -1;
        }
        nbJeux++;

        printf("Téléchargement du jeu %s en cours...\n", nomJeu);
        sleep(1); //Temps de téléchargement
        printf("Téléchargement de %s terminé\n", nomJeu);

        return taille;
    }
    printf("Nombre maximum de jeux atteint\n");
    return -1;
}

int supprimerJeu(char* nomJeu) {
    for(int i = 0; i < nbJeux; i++) {
        if(strcmp(nomJeu, tabJeu[i].nomJeu) == 0) {
            sleep(2);
            int taille = strlen(tabJeu[i].code);
            free(tabJeu[i].code); //Libération de la mémoire
            for(int j = i; j < nbJeux - 1; j++) {
                tabJeu[j] = tabJeu[j + 1]; //Décalage des jeux
            }
            nbJeux--;
            printf("Jeu %s supprimé\n", nomJeu);
            return taille;
        }
    }
    printf("Jeu non trouvé\n");
    return -1;
}

void simulerCombat(char* nomJeu) {
    for(int i = 0; i < nbJeux; i++) {
        if(strcmp(nomJeu, tabJeu[i].nomJeu) == 0) {
            printf("Combat en cours...\n");
            sleep(20);
            srand(time(NULL));
            if(rand() % 2 == 0) {
                printf("Joueur 1 a gagné\n");
            } else {
                printf("Joueur 2 a gagné\n");
            }
            return;
        }
    }
    printf("Jeu non trouvé\n");
}

void lancerJeu(char* nomJeu) {
    for(int i = 0; i < nbJeux; i++) {
        if(strcmp(nomJeu, tabJeu[i].nomJeu) == 0) {
            printf("Lancement du jeu %s\n", nomJeu);
            scanf("%*c");
            srand(time(NULL));
            if(rand() % 2 == 0) {
                printf("Vous avez gagné\n");
            } else {
                printf("Le serveur a gagné\n");
            }
            return;
        }
    }
    printf("Jeu non trouvé\n");
}