#include "bdd.h"
#include <signal.h>

volatile sig_atomic_t signalRecu = 0;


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

void handler(int signal)
{
    if(signal == SIGUSR1){
        mkfifo("./files/fifoArgAff", 0666);
        int fdRead = open("./files/fifoArgAff", O_RDONLY);
        char nbJeux[4];
        ssize_t bytesRead = read(fdRead, &nbJeux, 3);
        if (bytesRead == -1) {
            perror("Erreur de lecture");
            exit(EXIT_FAILURE);
        }
        nbJeux[bytesRead] = '\0';
        int nbJeuxInt = atoi(nbJeux);
         char buffer[1024];
    while (read(fdRead, buffer, sizeof(buffer)) > 0) {}
        close(fdRead);
        BaseDeDonnees bdd = {.nbJeux = nbJeuxInt};
        if (bdd.tabJeu == NULL)
    {
        perror("malloc error");
        exit(EXIT_FAILURE);
    }

            readFromServeur(&bdd, "./files/fifoShow");
            afficheNbJeuxTelecharges(&bdd);
    }
}



/**
 * Fonction principale qui affiche les jeux téléchargés
 * Usage : ./afficheJeuServeur nbDeJeux
 */
int main()
{
    // Initialiser le gestionnaire de signal
    struct sigaction sa;
    sa.sa_handler = handler;

    sigaction(SIGUSR1, &sa, NULL);
    while(1){
        pause();
    }
}
