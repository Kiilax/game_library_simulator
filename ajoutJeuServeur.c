#include "bdd.h"

int ajouterJeu(BaseDeDonnees *bdd, char *nomJeu, char *adresse)
{
    if (bdd->nbJeux < 100)
    {
        srand(time(NULL));
        int taille = rand() % 1001;

        strcpy(bdd->tabJeu[bdd->nbJeux].nomJeu, nomJeu); // Copie du nom du jeu

        bdd->tabJeu[bdd->nbJeux].code = malloc(taille * sizeof(char));

        for (int i = 0; i < taille; i++)
        {
            bdd->tabJeu[bdd->nbJeux].code[i] = 's'; // Allocation de la mémoire pour le code
        }
        if (bdd->tabJeu[bdd->nbJeux].code == NULL)
        {
            printf("Erreur d'allocation de mémoire\n");
            return -1;
        }
        bdd->nbJeux++;

        printf("Téléchargement du jeu %s en cours...\n", nomJeu);
        sleep(1); // Temps de téléchargement
        printf("Téléchargement de %s terminé\n", nomJeu);

        return taille;
    }
    printf("Nombre maximum de jeux atteint\n");
    return -1;
}

int main(int argc, char *argv[])
{
    if (argc != 4)
    {
        printf("Usage : %s nbDeJeux nomNouveauJeu codeNouveauJeu\n", argv[0]);
        return -1;
    }

    BaseDeDonnees bdd = {NULL, 0};
    bdd.nbJeux = atoi(argv[1]);
    char *nomNouvJeu = argv[2];
    char *codeNouvJeu = argv[3];

    char *fifoPath = "./files/fifoAdd";
    mkfifo(fifoPath, 0666);
    int fdLecture = open(fifoPath, O_RDONLY);
    for (size_t i = 0; i < bdd.nbJeux; i++)
    {
        size_t size;
        read(fdLecture, bdd.tabJeu[i].nomJeu, 25);
        read(fdLecture, &size, sizeof(int));
        bdd.tabJeu[i].code = malloc(size * sizeof(char));
        read(fdLecture, bdd.tabJeu[i].code, size);
    }
    close(fdLecture);

    printf("Taille du jeu : %d\n", ajouterJeu(&bdd, nomNouvJeu, codeNouvJeu));

    int fdEcriture = open(fifoPath, O_WRONLY);
    write(fdEcriture, &bdd.nbJeux, sizeof(int));
    for (size_t i = 0; i < bdd.nbJeux; i++)
    {
        int size = strlen(bdd.tabJeu[i].code);
        write(fdEcriture, bdd.tabJeu[i].nomJeu, 25);
        write(fdEcriture, &size, sizeof(int));
        write(fdEcriture, bdd.tabJeu[i].code, size);
    }
    close(fdEcriture);

    return 0;
}