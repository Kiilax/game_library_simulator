#include "bdd.h"

/**
 * Fonction qui exécute une demande en fonction de son code d'opération
 */
void executeDemande(BaseDeDonnees *bdd, DemandeOperation *demande)
{
    switch (demande->codeOp)
    {
    case EXISTE: // Test si un jeu est présent
        chercheJeu(bdd, demande->nomJeu);
        break;
    case NBRE: // Affiche le nombre de jeux téléchargés
        afficheNbJeuxTelecharges(bdd);
        break;
    case AJOUT: // Ajoute un jeu
        ajouterJeu(bdd, demande->nomJeu, demande->param);
        break;
    case SUPPR: // Supprime un jeu
        supprimerJeu(bdd, demande->nomJeu);
        break;
    case COMBAT: // Simule un combat
        simulerCombat(bdd, demande->nomJeu);
        break;
    case LANCE: // Lance un jeu
        lancerJeu(bdd, demande->nomJeu);
        break;
    default:
        printf("Code d'opération inconnu\n");
        break;
    }
}

/**
 * Fonction principale qui teste les différentes opérations
 */
int main()
{
    BaseDeDonnees bdd = {0};

    DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", BLOC};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", BLOC};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", BLOC};
    DemandeOperation supprGo = {SUPPR, "Go", "", BLOC};
    DemandeOperation fight = {COMBAT, "Othello", "", NON_BLOC};
    DemandeOperation afficheJeu = {NBRE, "", "", BLOC};
    DemandeOperation lanceJeu = {LANCE, "Othello", "", NON_BLOC};

    executeDemande(&bdd, &exist);
    executeDemande(&bdd, &ajoutGo);
    executeDemande(&bdd, &ajoutOthello);
    executeDemande(&bdd, &supprGo);
    executeDemande(&bdd, &fight);
    executeDemande(&bdd, &afficheJeu);
    executeDemande(&bdd, &lanceJeu);
    return 0;
}