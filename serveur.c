#include "bdd.h"

void executeDemande(DemandeOperation demande) {
    int status;

    pid_t pid = fork();
    if(pid==0) {
        switch (demande.codeOp)
        {
        case EXISTE: // Test si un jeu est présent
            chercheJeu(demande.nomJeu);
            break;
        case NBRE: // Affiche le nombre de jeux téléchargés
            afficheNbJeuxTelecharges();
            break;
        case AJOUT: // Ajoute un jeu
            ajouterJeu(demande.nomJeu, demande.param);
            break;
        case SUPPR: // Supprime un jeu
            supprimerJeu(demande.nomJeu);
            break;
        case COMBAT: // Simule un combat
            simulerCombat(demande.nomJeu);
            break;
        case LANCE: // Lance un jeu
            lancerJeu(demande.nomJeu);
            break;
        default:
            printf("Code d'opération inconnu\n");
            break;
        }
        _exit(0);
    }
    else if(pid > 0) {
        if(demande.flag == 1) {
            wait(&status);
            if(!WIFEXITED(status)) {
                printf("Erreur lors de l'exécution de la demande\n");
            }
        }
    }
    else {
        printf("Erreur lors de la création du processus fils\n");
    }
}

int main() {
    //DemandeOperation exist = {1, "Echec", "http://echecetmat.com", 1};
    DemandeOperation ajoutGo = {3,"Go","http:goettic.com",1};
    //DemandeOperation ajoutOthello = {3,"Othello", "http:oterleau.com", 1};
    //DemandeOperation fight = {5,"Echec", "", 0};
    DemandeOperation afficheJeu = {2,"Go", "", 0};
    //DemandeOperation lanceJeu = {6,"Othello","", 0};

    //executeDemande(exist);
    executeDemande(ajoutGo);
    //executeDemande(ajoutOthello);
    //executeDemande(fight);
    executeDemande(afficheJeu);
    //executeDemande(lanceJeu);

    for(int i = 0; i < nbJeux; i++) {
        if(tabJeu[i].code != NULL) {
            free(tabJeu[i].code);
        }
    }
    return 0;
}