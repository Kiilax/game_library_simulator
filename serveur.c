#include "bdd.h"

/**
 * Fonction exécutée par les threads
 * Elle exécute la demande correspondante
 */
void *fonctionIntermediaireThread(void *arg)
{
    DemandeToThread *request = (DemandeToThread *)arg;
    int code = request->codeOp;
    int *returnValue = malloc(sizeof(int));
    switch (code)
    {
    case EXISTE:
        *returnValue = chercheJeu(request->bdd, request->nomJeu);
        break;
    case NBRE:
        *returnValue = afficheNbJeuxTelecharges(request->bdd);
        break;
    case AJOUT:
        *returnValue = ajouterJeu(request->bdd, request->nomJeu, request->param);
        break;
    case SUPPR:
        *returnValue = supprimerJeu(request->bdd, request->nomJeu);
        break;
    case COMBAT:
        simulerCombat(request->bdd, request->nomJeu);
        free(request);
        *returnValue = 0;
        break;
    case LANCE:
        lancerJeu(request->bdd, request->nomJeu);
        free(request);
        *returnValue = 0;
        break;
    default:
        printf("Code d'opération inconnu\n");
        break;
    }
    pthread_exit(returnValue);
}

/**
 * Exécute une demande
 * Si la demande est bloquante, la fonction attend avec pthread_join puis affiche le résultat
 * Sinon, elle augmente le nombre de threads en cours d'exécution qui ne sont pas bloquants
 */
void executeDemande(BaseDeDonnees *bdd, DemandeOperation *demandeOp, Threads *threadStruct)
{
    DemandeToThread *demandeForThread = (DemandeToThread *)malloc(sizeof(DemandeToThread));

    demandeForThread->codeOp = demandeOp->codeOp;
    demandeForThread->bdd = bdd;
    demandeForThread->nomJeu = demandeOp->nomJeu;
    demandeForThread->param = demandeOp->param;

    if (demandeOp->flag == BLOC)
    {
        int *returnedValue;
        pthread_t th = 0;
        pthread_create(&th, NULL, fonctionIntermediaireThread, demandeForThread);
        pthread_join(th, (void **)&returnedValue);

        if (demandeOp->codeOp == EXISTE)
        {
            if (!*returnedValue)
            {
                printf("Jeu trouvé\n");
            }
            else
            {
                printf("Jeu non trouvé\n");
            }
        }
        else if (demandeOp->codeOp == NBRE)
        {
            if (*returnedValue == -1)
            {
                printf("Aucun jeu disponible\n");
            }
            printf("Nombre de jeux : %d\n", *returnedValue);
        }
        else if (demandeOp->codeOp == AJOUT)
        {
            if (*returnedValue == -1)
            {
                printf("Base de données pleine\n");
            }
            else
            {
                printf("Taille du jeu ajouté : %d Mio\n", *returnedValue);
            }
        }
        else if (demandeOp->codeOp == SUPPR)
        {
            if (*returnedValue == -1)
            {
                printf("Jeu non trouvé\n");
            }
            else
            {
                printf("Jeu supprimé, sa taille était de : %d Mio\n", *returnedValue);
            }
        }
        free(demandeForThread);
        free(returnedValue);
    }
    else
    {
        pthread_create(&threadStruct->thTab[threadStruct->nbTh], NULL, fonctionIntermediaireThread, demandeForThread);
        threadStruct->nbTh++;
    }
}

/**
 * Fonction main
 * Elle crée des demandes et les exécute
 * Elle attend ensuite la fin des threads non bloquants
 */
int main()
{
    BaseDeDonnees bdd = {0};
    Threads threadStruct = {0};

    DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", BLOC};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", BLOC};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", BLOC};
    DemandeOperation fight = {COMBAT, "Go", "", NOBLOC};
    DemandeOperation afficheJeu = {NBRE, "Go", "", BLOC};
    DemandeOperation lanceJeu = {LANCE, "Othello", "", NOBLOC};

    executeDemande(&bdd, &exist, &threadStruct);
    executeDemande(&bdd, &ajoutGo, &threadStruct);
    executeDemande(&bdd, &ajoutOthello, &threadStruct);
    executeDemande(&bdd, &afficheJeu, &threadStruct);
    executeDemande(&bdd, &fight, &threadStruct);
    executeDemande(&bdd, &lanceJeu, &threadStruct);

    while (threadStruct.nbTh > 0)
    {
        int *returnedValue;
        pthread_join(threadStruct.thTab[--threadStruct.nbTh], (void **)&returnedValue);
        free(returnedValue);
    }
    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    return 0;
}