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

int afficheNbJeuxTelecharges(BaseDeDonnees *bdd)
{
    int nbJeuxTelecharges = 0;
    sleep(1);
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        printf("Jeu n°%d : %10s | %5ld Mio <- TAILLE \n", i, bdd->tabJeu[i].nomJeu, strlen(bdd->tabJeu[i].code));
        if (bdd->tabJeu[i].code != NULL)
        {
            nbJeuxTelecharges++;
        }
    }
    if (nbJeuxTelecharges == 0)
    {
        printf("Aucun jeu disponible\n");
        return -1;
    }
    return bdd->nbJeux;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage : %s nbDeJeux\n", argv[0]);
        return -1;
    }
    BaseDeDonnees bdd;
    if (bdd.tabJeu == NULL)
    {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }
    bdd.nbJeux = atoi(argv[1]);

    readFromServeur(&bdd, "./files/fifoShow");
    afficheNbJeuxTelecharges(&bdd);

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    unlink("./files/fifoShow");

    return 0;
}