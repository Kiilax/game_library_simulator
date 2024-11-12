#include "bdd.h"

void callAjoutJeuServeur(BaseDeDonnees *bdd, DemandeOperation ajout)
{
    if (fork() == 0)
    {
        char string[500];
        sprintf(string, "./bin/ajoutJeuServeur %d %s %s", bdd->nbJeux, ajout.nomJeu, ajout.param);
        system(string);
        exit(0);
    }

    char *fifoAddPath = "./files/fifoAdd";
    mkfifo(fifoAddPath, 0666);
    int fdWrite = open(fifoAddPath, O_WRONLY);

    for (int i = 0; i < bdd->nbJeux; i++)
    {
        int size = strlen(bdd->tabJeu[i].code);
        write(fdWrite, bdd->tabJeu[i].nomJeu, 25);
        write(fdWrite, &size, sizeof(int));
        write(fdWrite, bdd->tabJeu[i].code, size);
    }
    close(fdWrite);

    int fdRead = open(fifoAddPath, O_RDONLY);
    size_t size;

    read(fdRead, &bdd->nbJeux, sizeof(int));
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        read(fdRead, bdd->tabJeu[i].nomJeu, 25);
        read(fdRead, &size, sizeof(int));
        bdd->tabJeu[i].code = malloc(size * sizeof(char));
        read(fdRead, bdd->tabJeu[i].code, size);
    }

    close(fdRead);

    wait(NULL);
}

void callAfficheJeuServeur(BaseDeDonnees *bdd)
{
    if (fork() == 0)
    {
        char string[100];
        sprintf(string, "./bin/afficheJeuServeur %d", bdd->nbJeux);
        system(string);
        exit(0);
    }
    char *fifoPath = "./files/fifoShow";
    mkfifo(fifoPath, 0666);
    int fdWrite = open(fifoPath, O_WRONLY);
    for (size_t i = 0; i < bdd->nbJeux; i++)
    {
        int size = strlen(bdd->tabJeu[i].code);
        write(fdWrite, bdd->tabJeu[i].nomJeu, 25);
        write(fdWrite, &size, sizeof(int));
        write(fdWrite, bdd->tabJeu[i].code, size);
    }
    close(fdWrite);
    wait(NULL);
}

int main()
{
    BaseDeDonnees bdd = {NULL, .nbJeux = 0};

    // DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", 1};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", 1};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", 1};
    // DemandeOperation fight = {COMBAT, "Echec", "", 0};
    // DemandeOperation afficheJeu = {NBRE, "Go", "", 1};
    // DemandeOperation lanceJeu = {LANCE, "Othello", "", 0};

    callAjoutJeuServeur(&bdd, ajoutGo);
    callAjoutJeuServeur(&bdd, ajoutOthello);
    callAfficheJeuServeur(&bdd);

    exit(0);
}