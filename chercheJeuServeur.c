#include "bdd.h"

/**
 * Fonction qui lit les données transmises par le serveur à travers un pipe dont le chemin est donné en paramètre et les stocke dans la base de données qui est en paramètre
 */
void readFromServeur(BaseDeDonnees *bdd, char *fifoPath)
{
    mkfifo(fifoPath, 0666);
    int fdRead = open(fifoPath, O_RDONLY);
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        size_t size;
        read(fdRead, bdd->tabJeu[i].nomJeu, 25);
        read(fdRead, &size, sizeof(size_t));
        bdd->tabJeu[i].code = malloc((size) * sizeof(char));
        for (size_t j = 0; j < size; j++)
        {
            read(fdRead, &bdd->tabJeu[i].code[j], 1);
        }
    }
    close(fdRead);
}

/**
 * Fonction qui cherche un jeu dans la base de données
 * Si le jeu est trouvé, affiche un message et retourne 0
 * Sinon, affiche un message d'erreur et retourne -1
 */
int chercheJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            printf("Jeu %s trouvé\n", nomJeu);
            return 0;
        }
    }
    printf("Jeu non trouvé\n");
    return -1;
}


void handler(int signal)
{
    if(signal == SIGUSR1){
        BaseDeDonnees bdd = {.nbJeux = 0};
        if (bdd.tabJeu == NULL)
    {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }

            readFromServeur(&bdd, "./files/fifoShow");
            //chercheJeu(&bdd);
    }
}

/**
 * Fonction principale qui cherche un jeu dans la base de données
 * Usage : ./chercheJeuServeur nbDeJeux nomJeu
 */
int main(int argc, char *argv[])
{
     // Initialiser le gestionnaire de signal
    struct sigaction sa;
    sa.sa_handler = handler;
    sigaction(SIGUSR1, &sa, NULL);

    while(1){
        pause();
    }




    if (argc != 3)
    {
        printf("Usage : %s nbDeJeux nomJeu\n", argv[0]);
        return -1;
    }
    BaseDeDonnees bdd;
    if (bdd.tabJeu == NULL)
    {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }
    bdd.nbJeux = atoi(argv[1]);
    char fifoPath[50];
    sprintf(fifoPath, "./files/fifoSearch%s", argv[2]);

    readFromServeur(&bdd, fifoPath);
    chercheJeu(&bdd, argv[2]);

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    unlink(fifoPath);

    return 0;
}