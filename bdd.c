#include "bdd.h"

int chercheJeu(char* nomJeu) {
    for(int i = 0; i < nbJeux; i++) {
        if(nomJeu==tabJeu[i].nomJeu) {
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
