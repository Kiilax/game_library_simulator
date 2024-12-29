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
 * Fonction qui affiche chaque jeu téléchargé et sa taille
 * Si aucun jeu n'est téléchargé, affiche "Aucun jeu disponible"
 */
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

/**
 * Fonction principale qui affiche les jeux téléchargés
 * Usage : ./afficheJeuServeur nbDeJeux
 */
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