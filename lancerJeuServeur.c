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
        for (int j = 0; j < size; j++)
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
            printf("Lancement du jeu %s\n", nomJeu);
            scanf("%*c");
            srand(time(NULL));
            if (rand() % 2 == 0)
            {
                printf("Vous avez gagné\n");
            }
            else
            {
                printf("Le serveur a gagné\n");
            }
            return;
        }
    }
    printf("Jeu non trouvé\n");
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage : %s nbDeJeux nomJeu\n", argv[0]);
        return -1;
    }
    BaseDeDonnees bdd = {NULL, 0};
    bdd.nbJeux = atoi(argv[1]);
    char fifoPath[50];
    sprintf(fifoPath, "./files/fifoLaunch%s", argv[2]);

    readFromServeur(&bdd, fifoPath);
    lancerJeu(&bdd, argv[2]);

    return 0;
}