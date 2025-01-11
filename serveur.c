#include "bdd.h"
#include "serveur.h"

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
void executeDemande(BaseDeDonnees *bdd, DemandeOperation *demandeOp, Threads *threadStruct, int client)
{
    DemandeToThread *demandeForThread = (DemandeToThread *)malloc(sizeof(DemandeToThread));

    demandeForThread->codeOp = demandeOp->codeOp;
    demandeForThread->bdd = bdd;
    demandeForThread->nomJeu = demandeOp->nomJeu;
    demandeForThread->param = demandeOp->param;

    if (demandeOp->flag == BLOC)
    {
        int *returnedValue;
        char buffer[1024];
        pthread_t th = 0;
        pthread_create(&th, NULL, fonctionIntermediaireThread, demandeForThread);
        pthread_join(th, (void **)&returnedValue);

        if (demandeOp->codeOp == EXISTE)
        {
            if (!*returnedValue)
            {
                sprintf(buffer, "Le jeu %s existe", demandeOp->nomJeu);
            }
            else
            {
                sprintf(buffer, "Le jeu %s n'existe pas", demandeOp->nomJeu);
            }
        }
        else if (demandeOp->codeOp == NBRE)
        {
            sprintf(buffer, "Il y a %d jeux téléchargés", *returnedValue);
        }
        else if (demandeOp->codeOp == AJOUT)
        {
            sprintf(buffer, "Le jeu %s a été ajouté", demandeOp->nomJeu);
        }
        else if (demandeOp->codeOp == SUPPR)
        {
            sprintf(buffer, "Le jeu %s a été supprimé", demandeOp->nomJeu);
        }
        send(client, buffer, strlen(buffer), 0);
        free(demandeForThread);
        free(returnedValue);
    }
    else
    {
        pthread_create(&threadStruct->thTab[threadStruct->nbTh], NULL, fonctionIntermediaireThread, demandeForThread);
        threadStruct->nbTh++;
    }
}

int createSocketServer()
{
    int status;
    struct addrinfo addr;
    struct addrinfo *result;

    memset(&addr, 0, sizeof(addr));
    addr.ai_family = AF_INET;
    addr.ai_flags = AI_PASSIVE;
    addr.ai_socktype = SOCK_STREAM;

    printf("\033[1;34mGetting address info\033[0m\n");
    if ((status = getaddrinfo(NULL, PORT, &addr, &result)) != 0)
    {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(status));
        exit(EXIT_FAILURE);
    }

    printf("\033[1;34mCreating socket\033[0m\n");
    int sock = socket(result->ai_family, result->ai_socktype, result->ai_protocol);
    if (sock == -1)
    {
        printf("fuck");
    }

    printf("\033[1;34mBinding to the port %s\033[0m\n", PORT);
    int s = bind(sock, result->ai_addr, result->ai_addrlen);
    if (s == -1)
    {
        perror("[-] Port already used by another service");
        exit(0);
    }
    return sock;
}

int createConnection(int sock)
{
    struct sockaddr_storage client;
    socklen_t addr_size = sizeof(client);

    return accept(sock, (struct sockaddr *)&client, &addr_size);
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

    int sock = createSocketServer();

    printf("\033[1;34mListening\033[0m\n");
    listen(sock, 1);

    int client = createConnection(sock);

    size_t nbDemandes = 0;
    recv(client, &nbDemandes, sizeof(size_t), 0);

    for (int i = 0; i < nbDemandes; i++)
    {
        DemandeOperation demande;
        recv(client, &demande, sizeof(DemandeOperation), 0);
        executeDemande(&bdd, &demande, &threadStruct, client);
    }

    while (threadStruct.nbTh > 0)
    {
        int *returnedValue;
        pthread_join(threadStruct.thTab[--threadStruct.nbTh], (void **)&returnedValue);
        free(returnedValue);
    }

    char *message = "Toutes les demandes ont été traitées";
    send(client, message, strlen(message), 0);

    close(client);
    close(sock);

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    return 0;
}