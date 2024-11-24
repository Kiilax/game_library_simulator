#include "bdd.h"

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

void lancerJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            printf("\033[1;33mLancement du jeu %s\033[0m\n", nomJeu);
            scanf("%*c");
            srand(time(NULL));
            if (rand() % 2 == 0)
            {
                printf("\033[1;32mVous avez gagné\033[0m\n");
            }
            else
            {
                printf("\033[1;32mLe serveur a gagné\033[0m\n");
            }
            return;
        }
    }
    printf("\033[1;31mJeu non trouvé\033[0m\n");
}

int main(int argc, char *argv[])
{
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
    sprintf(fifoPath, "./files/fifoLaunch%s", argv[2]);

    readFromServeur(&bdd, fifoPath);
    lancerJeu(&bdd, argv[2]);

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    unlink(fifoPath);

    return 0;
}