#include "bdd.h"

/**
 * Fonction qui ouvre un pipe dont le chemin est donné en paramètre et transmet les données de la base de données qui est en paramètre
 */
void writeToServeur(BaseDeDonnees *bdd, char *fifoPath)
{
    int fdWrite = open(fifoPath, O_WRONLY);
    write(fdWrite, &bdd->nbJeux, sizeof(int));
    for (int i = 0; i < bdd->nbJeux; i++)
    {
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
 * Fonction qui ajoute un jeu à la base de données
 * Retourne la taille du code du jeu ajouté
 */
int ajouterJeu(char *nomJeu, char *adresse, int nbJeux)
{

    BaseDeDonnees bdd ={.nbJeux = nbJeux};
    char fifoPath[50];
    sprintf(fifoPath, "./files/fifoAdd%s", nomJeu);
    readFromServeur(&bdd, fifoPath);
    if (bdd.nbJeux < 100)
    {
        srand(time(NULL));
        int taille = rand() % 1001;

        strcpy(bdd.tabJeu[bdd.nbJeux].nomJeu, nomJeu); // Copie du nom du jeu

        bdd.tabJeu[bdd.nbJeux].code = malloc((taille + 1) * sizeof(char));

        for (int i = 0; i < taille; i++)
        {
            bdd.tabJeu[bdd.nbJeux].code[i] = '*'; // Allocation de la mémoire pour le code
        }
        bdd.tabJeu[bdd.nbJeux].code[taille] = '\0';
        if (bdd.tabJeu[bdd.nbJeux].code == NULL)
        {
            printf("Erreur d'allocation de mémoire\n");
            return -1;
        }
        bdd.nbJeux++;

        printf("\033[1;33mTéléchargement du jeu %s en cours...\033[0m\n", nomJeu);
        sleep(1); // Temps de téléchargement
        printf("\033[1;32mTéléchargement de %s terminé\033[0m\n", nomJeu);
        writeToServeur(&bdd, fifoPath);
        return taille;
    }
    printf("\033[1;31mNombre maximum de jeux atteint\033[0m\n");
    return -1;
}

void handler(int signal) {
    if (signal == SIGUSR1) {
        mkfifo("./files/fifoArgAjo", 0666);
        int fdRead = open("./files/fifoArgAjo", O_RDONLY);
        if (fdRead == -1) {
            perror("Erreur d'ouverture de la FIFO");
            exit(EXIT_FAILURE);
        }

        char nom[26];
        char param[201];
        char nbJeux[4];
        

        ssize_t bytesRead = read(fdRead, &nom, 25);
        if (bytesRead == -1) {
            perror("Erreur de lecture");
            exit(EXIT_FAILURE);
        }
        nom[bytesRead] = '\0';  // Assurez-vous que la chaîne est bien terminée
        
        bytesRead = read(fdRead, &param, 25);
        if (bytesRead == -1) {
            perror("Erreur de lecture");
            exit(EXIT_FAILURE);
        }
        param[bytesRead] = '\0'; 
        bytesRead = read(fdRead, &nbJeux, 3);
        if (bytesRead == -1) {
            perror("Erreur de lecture");
            exit(EXIT_FAILURE);
        }
        nbJeux[bytesRead] = '\0';
        int nbJeuxInt = atoi(nbJeux);
        printf("Taille du jeu : %d\n", ajouterJeu(nom, param,nbJeuxInt));
        close(fdRead);
    }
}
/**
 * Fonction principale qui ajoute un jeu à la base de données
 * Usage : ./ajoutJeuServeur nbDeJeux nomNouveauJeu codeNouveauJeu
 */
int main(int argc, char *argv[])
{
     // Initialiser le gestionnaire de signal
    struct sigaction sa;
    sa.sa_handler = handler;
    sigaction(SIGUSR1, &sa, NULL);

    pause();

    return 0;

    // if (argc != 4)
    // {
    //     printf("Usage : %s nbDeJeux nomNouveauJeu codeNouveauJeu\n", argv[0]);
    //     return -1;
    // }


    // bdd.nbJeux = atoi(argv[1]);
    // char *nomNouvJeu = argv[2];
    // char *codeNouvJeu = argv[3];

    // readFromServeur(&bdd, fifoPath);
    // printf("Taille du jeu : %d\n", ajouterJeu(&bdd, nomNouvJeu, codeNouvJeu));
    // writeToServeur(&bdd, fifoPath);

    // for (int i = 0; i < bdd.nbJeux; i++)
    // {
    //     free(bdd.tabJeu[i].code);
    // }
    // unlink(fifoPath);

    // return 0;
}