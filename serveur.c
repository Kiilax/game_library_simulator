#include "bdd.h"

void writeToServeur(BaseDeDonnees *bdd, char *fifoPath)
{
    if (mkfifo(fifoPath, 0666) == -1 && errno != EEXIST)
    {
        perror("mkfifo error");
        exit(EXIT_FAILURE);
    }
    int fdWrite = open(fifoPath, O_WRONLY);
    if (fdWrite == -1)
    {
        perror("open error");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (bdd->tabJeu[i].code == NULL)
        {
            fprintf(stderr, "Erreur : le champ code de %s est NULL\n", bdd->tabJeu[i].nomJeu);
            continue; // Ignore ce jeu
        }
        size_t size = strlen(bdd->tabJeu[i].code);
        write(fdWrite, bdd->tabJeu[i].nomJeu, 25);
        write(fdWrite, &size, sizeof(size_t));
        for (int j = 0; j < size; j++)
        {
            write(fdWrite, &bdd->tabJeu[i].code[j], 1);
        }
    }
    close(fdWrite);
}

void readFromServeur(BaseDeDonnees *bdd, char *fifoPath)
{
    if (mkfifo(fifoPath, 0666) == -1 && errno != EEXIST)
    {
        perror("mkfifo error");
        exit(EXIT_FAILURE);
    }
    int fdRead = open(fifoPath, O_RDONLY);

    read(fdRead, &bdd->nbJeux, sizeof(int));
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

void callAjoutJeuServeur(BaseDeDonnees *bdd, DemandeOperation ajout)
{

    if (fork() == 0)
    {
        // Préparer le chemin de l'exécutable
        char *execPath = "./bin/ajoutJeuServeur";

        // Construire les arguments
        char nbJeuxStr[10];
        sprintf(nbJeuxStr, "%d", bdd->nbJeux); // Convertir bdd->nbJeux en chaîne

        char *args[] = {
            execPath,     // Chemin de l'exécutable
            nbJeuxStr,    // Argument 1 : nombre de jeux
            ajout.nomJeu, // Argument 2 : nom du jeu
            ajout.param,  // Argument 3 : paramètre additionnel
            NULL          // Terminaison du tableau d'arguments
        };
        // Exécuter le programme
        if (execv(execPath, args) == -1)
        {
            perror("execv error");
            exit(EXIT_FAILURE);
        }
    }
    char pipe[50];
    sprintf(pipe, "./files/fifoAdd%s", ajout.nomJeu);
    writeToServeur(bdd, pipe);
    readFromServeur(bdd, pipe);
    wait(NULL);
}

void callSupprimerJeuServeur(BaseDeDonnees *bdd, DemandeOperation suppr)
{
    if (fork() == 0)
    {
        // Préparer le chemin de l'exécutable
        char *execPath = "./bin/supprimerJeuServeur";

        // Construire les arguments
        char nbJeuxStr[10];
        sprintf(nbJeuxStr, "%d", bdd->nbJeux); // Convertir bdd->nbJeux en chaîne

        char *args[] = {
            execPath,     // Chemin de l'exécutable
            nbJeuxStr,    // Argument 1 : nombre de jeux
            suppr.nomJeu, // Argument 2 : nom du jeu à supprimer
            NULL          // Terminaison du tableau d'arguments
        };

        // Exécuter le programme
        if (execv(execPath, args) == -1)
        {
            perror("execv error");
            exit(EXIT_FAILURE);
        }
    }

    char pipe[50];
    sprintf(pipe, "./files/fifoDelete%s", suppr.nomJeu);
    writeToServeur(bdd, pipe);
    readFromServeur(bdd, pipe);

    wait(NULL);
}

void callAfficheJeuServeur(BaseDeDonnees *bdd)
{
    if (fork() == 0)
    {
        // Préparer le chemin de l'exécutable
        char *execPath = "./bin/afficheJeuServeur";

        // Construire les arguments
        char nbJeuxStr[10];
        sprintf(nbJeuxStr, "%d", bdd->nbJeux); // Convertir bdd->nbJeux en chaîne

        char *args[] = {
            execPath,  // Chemin de l'exécutable
            nbJeuxStr, // Argument 1 : nombre de jeux
            NULL       // Terminaison du tableau d'arguments
        };
        // Exécuter le programme
        if (execv(execPath, args) == -1)
        {
            perror("execv error");
            exit(EXIT_FAILURE);
        }
    }
    writeToServeur(bdd, "./files/fifoShow");
    wait(NULL);
}

void callChercheJeuServeur(BaseDeDonnees *bdd, DemandeOperation cherche)
{
    if (fork() == 0)
    {
        // Préparer le chemin de l'exécutable
        char *execPath = "./bin/chercheJeuServeur";

        // Construire les arguments
        char nbJeuxStr[10];
        sprintf(nbJeuxStr, "%d", bdd->nbJeux); // Convertir bdd->nbJeux en chaîne

        char *args[] = {
            execPath,       // Chemin de l'exécutable
            nbJeuxStr,      // Argument 1 : nombre de jeux
            cherche.nomJeu, // Argument 2 : nom du jeu à chercher
            NULL            // Terminaison du tableau d'arguments
        };

        // Exécuter le programme
        if (execv(execPath, args) == -1)
        {
            perror("execv error");
            exit(EXIT_FAILURE);
        }
    }
    char pipe[50];
    sprintf(pipe, "./files/fifoSearch%s", cherche.nomJeu);
    writeToServeur(bdd, pipe);
    wait(NULL);
}

void callSimuleCombatServeur(BaseDeDonnees *bdd, DemandeOperation combat)
{
    if (fork() == 0)
    {
        // Préparer le chemin de l'exécutable
        char *execPath = "./bin/simuleCombatServeur";

        // Construire les arguments
        char nbJeuxStr[10];
        sprintf(nbJeuxStr, "%d", bdd->nbJeux); // Convertir bdd->nbJeux en chaîne

        char *args[] = {
            execPath,      // Chemin de l'exécutable
            nbJeuxStr,     // Argument 1 : nombre de jeux
            combat.nomJeu, // Argument 2 : nom du jeu à combattre
            NULL           // Terminaison du tableau d'arguments
        };

        // Exécuter le programme
        if (execv(execPath, args) == -1)
        {
            perror("execv error");
            exit(EXIT_FAILURE);
        }
    }
    char pipe[50];
    sprintf(pipe, "./files/fifoSimule%s", combat.nomJeu);
    writeToServeur(bdd, pipe);
    wait(NULL);
}

void callLanceJeuServeur(BaseDeDonnees *bdd, DemandeOperation lance)
{
    if (fork() == 0)
    {
        // Préparer le chemin de l'exécutable
        char *execPath = "./bin/lancerJeuServeur";

        // Construire les arguments
        char nbJeuxStr[10];
        sprintf(nbJeuxStr, "%d", bdd->nbJeux); // Convertir bdd->nbJeux en chaîne

        char *args[] = {
            execPath,     // Chemin de l'exécutable
            nbJeuxStr,    // Argument 1 : nombre de jeux
            lance.nomJeu, // Argument 2 : nom du jeu à lancer
            NULL          // Terminaison du tableau d'arguments
        };

        // Exécuter le programme
        if (execv(execPath, args) == -1)
        {
            perror("execv error");
            exit(EXIT_FAILURE);
        }
    }
    char pipe[50];
    sprintf(pipe, "./files/fifoLaunch%s", lance.nomJeu);
    writeToServeur(bdd, pipe);
    wait(NULL);
}

int main()
{
    BaseDeDonnees bdd = {NULL, .nbJeux = 0};

    // DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", 1};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", 1};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", 1};
    DemandeOperation supprGo = {SUPPR, "Go", "", 0};
    DemandeOperation fight = {COMBAT, "Othello", "", 0};
    DemandeOperation afficheJeu = {NBRE, "Othello", "", 1};
    DemandeOperation lanceJeu = {LANCE, "Othello", "", 0};

    callAjoutJeuServeur(&bdd, ajoutGo);
    callAjoutJeuServeur(&bdd, ajoutOthello);
    callAfficheJeuServeur(&bdd);
    callSupprimerJeuServeur(&bdd, supprGo);
    callAfficheJeuServeur(&bdd);
    callChercheJeuServeur(&bdd, afficheJeu);
    callSimuleCombatServeur(&bdd, fight);
    callLanceJeuServeur(&bdd, lanceJeu);

    return 0;
}