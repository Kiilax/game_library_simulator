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