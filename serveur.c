#include "bdd.h"

/**
 * Fonction qui ouvre un pipe dont le chemin est donné en paramètre et transmet les données de la base de données qui est en paramètre
 */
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
        for (size_t j = 0; j < size; j++)
        {
            read(fdRead, &bdd->tabJeu[i].code[j], 1);
        }
    }

    close(fdRead);
}

/**
 * Fonction qui exécute le programme ajoutJeuServeur en passant les arguments nécessaires à travers des pipes
 * Opération bloquante
 */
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

    unlink(pipe);
}

/**
 * Fonction qui exécute le programme supprimerJeuServeur en passant les arguments nécessaires à travers des pipes
 * Opération bloquante
 */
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

    unlink(pipe);
}

/**
 * Fonction qui exécute le programme afficheJeuServeur en passant les arguments nécessaires à travers des pipes
 * Opération bloquante si le flag est BLOC sinon non bloquante
 */
void callAfficheJeuServeur(BaseDeDonnees *bdd, DemandeOperation affiche)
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

    if (affiche.flag == BLOC)
    {
        wait(NULL);
    }

    unlink("./files/fifoShow");
}

/**
 * Fonction qui exécute le programme chercheJeuServeur en passant les arguments nécessaires à travers des pipes
 * Opération bloquante si le flag est BLOC sinon non bloquante
 */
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

    if (cherche.flag == BLOC)
    {
        wait(NULL);
    }

    unlink(pipe);
}

/**
 * Fonction qui exécute le programme simuleCombatServeur en passant les arguments nécessaires à travers des pipes
 * Opération bloquante si le flag est BLOC sinon non bloquante
 */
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

    if (combat.flag == BLOC)
    {
        wait(NULL);
    }

    unlink(pipe);
}

/**
 * Fonction qui exécute le programme lanceJeuServeur en passant les arguments nécessaires à travers des pipes
 * Opération bloquante si le flag est BLOC sinon non bloquante
 */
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

    if (lance.flag == BLOC)
    {
        wait(NULL);
    }

    unlink(pipe);
}

/**
 * Fonction principale qui teste les différentes opérations
 * et attend la fin de leur exécution
 */
int main()
{
    system("clear");
    BaseDeDonnees bdd;
    if (bdd.tabJeu == NULL)
    {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }
    bdd.nbJeux = 0;

    DemandeOperation exist = {EXISTE, "Othello", "http://echecetmat.com", BLOC};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", BLOC};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", BLOC};
    DemandeOperation supprGo = {SUPPR, "Go", "", BLOC};
    DemandeOperation fight = {COMBAT, "Othello", "", NON_BLOC};
    DemandeOperation afficheJeu = {NBRE, "", "", NON_BLOC};
    DemandeOperation lanceJeu = {LANCE, "Othello", "", NON_BLOC};

    callAjoutJeuServeur(&bdd, ajoutGo);
    callAjoutJeuServeur(&bdd, ajoutOthello);
    callAfficheJeuServeur(&bdd, afficheJeu);
    callSupprimerJeuServeur(&bdd, supprGo);
    callAfficheJeuServeur(&bdd, afficheJeu);
    callChercheJeuServeur(&bdd, exist);
    callSimuleCombatServeur(&bdd, fight);
    callLanceJeuServeur(&bdd, lanceJeu);

    int status;
    while (wait(&status) > 0)
        printf("\033[1;35mOpération terminé\033[0m\n");

    for (int i = 0; i < bdd.nbJeux; i++)
    {
        free(bdd.tabJeu[i].code);
    }

    return 0;
}