#include "bdd.h"

void *thready(void *arg)
{
    DemandeToThread *th = (DemandeToThread *)arg;
    int code = th->codeOp;

    switch (code)
    {
    case EXISTE:
        chercheJeu(th->bdd, th->nomJeu);
        break;
    case NBRE:
        afficheNbJeuxTelecharges(th->bdd);
        break;
    case AJOUT:
        ajouterJeu(th->bdd, th->nomJeu, th->param);
        break;
    case SUPPR:
        supprimerJeu(th->bdd, th->nomJeu);
        break;
    case COMBAT:
        simulerCombat(th->bdd, th->nomJeu);
        break;
    case LANCE:
        lancerJeu(th->bdd, th->nomJeu);
        break;
    default:
        printf("Code d'opération inconnu\n");
        break;
    }
    free(th);
    pthread_exit(NULL);
}

void executeDemande(BaseDeDonnees *bdd, DemandeOperation *demande, Threads *ths)
{
    DemandeToThread *thy = (DemandeToThread *)malloc(sizeof(DemandeToThread));

    thy->codeOp = demande->codeOp;
    thy->bdd = bdd;
    thy->nomJeu = demande->nomJeu;
    thy->param = demande->param;

    if (demande->flag == BLOC)
    {
        pthread_t th = 0;
        pthread_create(&th, NULL, thready, thy);
        pthread_join(th, NULL);
    }
    else
    {
        pthread_create(&ths->thTab[ths->nbTh], NULL, thready, thy);
        ths->nbTh++;
    }
}

int main()
{
    BaseDeDonnees bdd = {0};
    Threads ths = {0};

    DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", BLOC};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", BLOC};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", BLOC};
    DemandeOperation fight = {COMBAT, "Go", "", NOBLOC};
    DemandeOperation afficheJeu = {NBRE, "Go", "", BLOC};
    DemandeOperation lanceJeu = {LANCE, "Othello", "", NOBLOC};

    executeDemande(&bdd, &exist, &ths);
    executeDemande(&bdd, &ajoutGo, &ths);
    executeDemande(&bdd, &ajoutOthello, &ths);
    executeDemande(&bdd, &afficheJeu, &ths);
    executeDemande(&bdd, &fight, &ths);
    executeDemande(&bdd, &lanceJeu, &ths);

    while (ths.nbTh > 0)
    {
        pthread_join(ths.thTab[--ths.nbTh], NULL);
    }
    return 0;
}