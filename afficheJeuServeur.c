#include "bdd.h"

int afficheNbJeuxTelecharges(BaseDeDonnees *bdd)
{
    int nbJeuxTelecharges = 0;
    sleep(1);
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        printf("Jeu n°%d : %s | %5dMio <- TAILLE \n", i, bdd->tabJeu[i].nomJeu, strlen(bdd->tabJeu[i].code));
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
        printf("Usage : %s numDeJeux\n", argv[0]);
        return -1;
    }

    // ce programme doit recevoir la BaseDeDonnees du serveur grâce à un pipe
    BaseDeDonnees bdd = {NULL, 0};
    bdd.nbJeux = atoi(argv[1]);

    char *fifoPath = "./files/fifo";
    mkfifo(fifoPath, 0666);
    int fd = open(fifoPath, O_RDONLY);
    for (size_t i = 0; i < bdd.nbJeux; i++)
    {
        size_t size;
        read(fd, bdd.tabJeu[i].nomJeu, 25);
        read(fd, &size, sizeof(int));
        bdd.tabJeu[i].code = malloc(size * sizeof(char));
        read(fd, bdd.tabJeu[i].code, size);
    }
    close(fd);

    afficheNbJeuxTelecharges(&bdd);
    return 0;
}