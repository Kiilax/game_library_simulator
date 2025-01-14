#include "bdd.h"

/**
 * Fonction qui lit les données transmises par le serveur à travers un pipe dont le chemin est donné en paramètre et les stocke dans la base de données qui est en paramètre
 */
void writeToServeur(BaseDeDonnees *bdd, char *fifoPath)
{
    int fdWrite = open(fifoPath, O_WRONLY);
    write(fdWrite, &bdd->nbJeux, sizeof(int));
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        size_t size = strlen(bdd->tabJeu[i].code);
        write(fdWrite, bdd->tabJeu[i].nomJeu, 25);
        write(fdWrite, &size, sizeof(size_t));
        for (size_t j = 0; j < size; j++)
        {
            write(fdWrite, &bdd->tabJeu[i].code[j], 1);
        }
    }
    close(fdWrite);
}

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
 * Fonction qui supprime un jeu de la base de données
 * Retourne la taille du code du jeu supprimé
 */
size_t supprimerJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            size_t taille = strlen(bdd->tabJeu[i].code);
            printf("\033[1;33mSuppression du jeu %s de taille %ld\033[0m\n", nomJeu, taille);
            free(bdd->tabJeu[i].code); // Libération de la mémoire
            for (int j = i; j < bdd->nbJeux - 1; j++)
            {
                bdd->tabJeu[j] = bdd->tabJeu[j + 1]; // Décalage des jeux
            }
            bdd->nbJeux--;
            sleep(2);
            printf("\033[1;32mJeu %s supprimé\033[0m\n", nomJeu);
            return taille;
        }
    }
    printf("\033[1;31mJeu non trouvé\033[0m\n");
    return -1;
}

void handler(int signal){
    
}

/**
 * Fonction principale qui supprime un jeu de la base de données
 * Usage : ./supprimerJeuServeur nbJeux nomJeuSuppr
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
        printf("Usage : %s nbJeux nomJeuSuppr\n", argv[0]);
        return -1;
    }

    BaseDeDonnees bdd;
    if (bdd.tabJeu == NULL)
    {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }
    bdd.nbJeux = atoi(argv[1]);
    char *nomNouvJeu = argv[2];
    char fifoPath[50];
    sprintf(fifoPath, "./files/fifoDelete%s", nomNouvJeu);

    readFromServeur(&bdd, fifoPath);
    supprimerJeu(&bdd, argv[2]);
    writeToServeur(&bdd, fifoPath);

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    unlink(fifoPath);

    return 0;
}