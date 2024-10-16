#include "bdd.h"

int executeDemande(BaseDeDonnees *bdd,DemandeOperation demande) {
    switch (demande.codeOp)
    {
    case EXISTE: // Test si un jeu est présent
        return chercheJeu(bdd,demande.nomJeu);
    case NBRE: // Affiche le nombre de jeux téléchargés
        return afficheNbJeuxTelecharges(bdd);
    case AJOUT: // Ajoute un jeu
        return ajouterJeu(bdd,demande.nomJeu, demande.param);
    case SUPPR: // Supprime un jeu
        return supprimerJeu(bdd,demande.nomJeu);
    case COMBAT: // Simule un combat
        simulerCombat(bdd,demande.nomJeu);
        return 0;
    case LANCE: // Lance un jeu
        lancerJeu(bdd,demande.nomJeu);
        return 0;
    default:
        return -1;
    }
}

int main() {

    BaseDeDonnees bdd = {.nbJeux = 0,.tabJeu = NULL};

    DemandeOperation ajout = {3, "Echec", "http://echecetmat.com", 0};
    DemandeOperation affiche = {2, "", "", 0};
    DemandeOperation test = {1, "Echec", "http://echecetmat.com", 0};
    DemandeOperation combat = {5, "Echec", "http://echecetmat.com", 0};
    DemandeOperation lance = {6, "Echec", "http://echecetmat.com", 0};

    printf("Taille : %d Mio\n", executeDemande(&bdd, ajout));
    executeDemande(&bdd, affiche);
    printf("Résultat du test : %d\n", executeDemande(&bdd,test));
    executeDemande(&bdd, combat);
    executeDemande(&bdd, lance);
    return 0;
}