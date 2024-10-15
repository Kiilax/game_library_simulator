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
    default:
        return -1;
    }
}

int main() {
    DemandeOperation demande = {3, "Echec", "http://echecetmat.com", 0};  // Ajouter un jeu
    int res = executeDemande(demande);  // Pas besoin de passer la base de données
    printf("Résultat : %d\n", res);  // Afficher le résultat
    return 0;
}