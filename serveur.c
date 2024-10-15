#include "bdd.h"

int executeDemande(DemandeOperation demande) {
    switch (demande.codeOp)
    {
    case EXISTE: // Test si un jeu est présent
        return chercheJeu(demande.nomJeu);
    case NBRE: // Affiche le nombre de jeux téléchargés
        return afficheNbJeuxTelecharges();
    case AJOUT: // Ajoute un jeu
        return ajouterJeu(demande.nomJeu, demande.param);
    case SUPPR: // Supprime un jeu
        return supprimerJeu(demande.nomJeu);
    case COMBAT: // Simule un combat
        simulerCombat(demande.nomJeu);
        return 0;
    case LANCE: // Lance un jeu
        lancerJeu(demande.nomJeu);
        return 0;
    default:
        return -1;
    }
}

int main() {
    DemandeOperation ajout = {3, "Echec", "http://echecetmat.com", 0};
    DemandeOperation affiche = {2, "", "", 0};
    DemandeOperation test = {1, "Echec", "http://echecetmat.com", 0};
    DemandeOperation combat = {5, "Echec", "http://echecetmat.com", 0};
    DemandeOperation lance = {6, "Echec", "http://echecetmat.com", 0};

    printf("Taille : %d Mio\n", executeDemande(ajout));
    executeDemande(affiche);
    printf("Résultat du test : %d\n", executeDemande(test));
    executeDemande(combat);
    executeDemande(lance);
    return 0;
}