#include "bdd.h"

void *thready(void *arg)
{
    DemandeToThread *th = (DemandeToThread *)arg;
    int code = th->codeOp;
    int *res = malloc(sizeof(int));
    switch (code)
    {
    case EXISTE:
        *res = chercheJeu(th->bdd, th->nomJeu);

        break;
    case NBRE:
        *res = afficheNbJeuxTelecharges(th->bdd);
        break;
    case AJOUT:
        *res = ajouterJeu(th->bdd, th->nomJeu, th->param);
        break;
    case SUPPR:
        *res = supprimerJeu(th->bdd, th->nomJeu);
        break;
    case COMBAT:
        simulerCombat(th->bdd, th->nomJeu);
        free(th);
        *res = 0;
        break;
    case LANCE:
        lancerJeu(th->bdd, th->nomJeu);
        free(th);
        *res = 0;
        break;
    default:
        printf("Code d'opération inconnu\n");
        break;
    }
    pthread_exit(res);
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
        int *res;
        pthread_t th = 0;
        pthread_create(&th, NULL, thready, thy);
        pthread_join(th, (void **)&res);

        if (demande->codeOp == EXISTE)
        {
            if (!*res)
            {
                printf("Jeu trouvé\n");
            }
            else
            {
                printf("Jeu non trouvé\n");
            }
        }
        else if (demande->codeOp == NBRE)
        {
            if (*res == -1)
            {
                printf("Aucun jeu disponible\n");
            }
            printf("Nombre de jeux : %d\n", *res);
        }
        else if (demande->codeOp == AJOUT)
        {
            if (*res == -1)
            {
                printf("Base de données pleine\n");
            }
            else
            {
                printf("Taille du jeu ajouté : %d Mio\n", *res);
            }
        }
        else if (demande->codeOp == SUPPR)
        {
            if (*res == -1)
            {
                printf("Jeu non trouvé\n");
            }
            else
            {
                printf("Jeu supprimé, sa taille était de : %d Mio\n", *res);
            }
        }
        free(thy);
        free(res);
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
        int *res;
        pthread_join(ths.thTab[--ths.nbTh], (void **)&res);
        free(res);
    }
    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    return 0;
}