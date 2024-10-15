#include "bdd.h"

//Déclaration des variables globales
Jeu tabJeu[100];
int nbJeux = 0;

int chercheJeu(char* nomJeu) {
    for(int i = 0; i < nbJeux; i++) {
        if(strcmp(nomJeu, tabJeu[i].nomJeu) == 0) {
            return 0;
        }
    }
    return -1;
}

int afficheNbJeuxTelecharges() {
    int nbJeuxTelecharges = 0;
    for(int i = 0; i < nbJeux; i++) {
        if(tabJeu[i].code != NULL) {
            nbJeuxTelecharges++;
        }
    }
    if(nbJeuxTelecharges == 0) return -1;
    return nbJeuxTelecharges;
}

int ajouterJeu(char* nomJeu, char* adresse) {
    return -1;
}

int supprimerJeu(char* nomJeu) {
    return -1;
}
