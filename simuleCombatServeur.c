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
 * Fonction qui simule un combat entre deux joueurs
 * Si le jeu n'est pas trouvé, affiche un message d'erreur
 */
void simulerCombat(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            printf("\033[1;33mCombat en cours...\033[0m\n");
            sleep(3);
            srand(time(NULL));
            if (rand() % 2 == 0)
            {
                printf("\033[1;32mJoueur 1 a gagné\033[0m\n");
            }
            else
            {
                printf("\033[1;32mJoueur 2 a gagné\033[0m\n");
            }
            return;
        }
    }
    printf("\033[1;31mJeu non trouvé\033[0m\n");
}

void handler(int signal){
    
}

/**
 * Fonction principale qui simule un combat
 * Usage : ./simuleCombatServeur nbDeJeux nomJeu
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
    sprintf(fifoPath, "./files/fifoSimule%s", argv[2]);

    readFromServeur(&bdd, fifoPath);
    simulerCombat(&bdd, argv[2]);

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    unlink(fifoPath);

    return 0;
}