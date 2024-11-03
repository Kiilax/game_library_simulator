#include "bdd.h"

// void executeDemande(BaseDeDonnees *bdd, DemandeOperation *demande)
// {
//     switch (demande->codeOp)
//     {
//     case EXISTE: // Test si un jeu est présent
//         chercheJeu(bdd, demande->nomJeu);
//         break;
//     case NBRE: // Affiche le nombre de jeux téléchargés
//         afficheNbJeuxTelecharges(bdd);
//         break;
//     case AJOUT: // Ajoute un jeu
//         ajouterJeu(bdd, demande->nomJeu, demande->param);
//         break;
//     case SUPPR: // Supprime un jeu
//         supprimerJeu(bdd, demande->nomJeu);
//         break;
//     case COMBAT: // Simule un combat
//         simulerCombat(bdd, demande->nomJeu);
//         break;
//     case LANCE: // Lance un jeu
//         lancerJeu(bdd, demande->nomJeu);
//         break;
//     default:
//         printf("Code d'opération inconnu\n");
//         break;
//     }
// }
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
int main()
{
    BaseDeDonnees bdd = {NULL, .nbJeux = 0};

    // DemandeOperation exist = {EXISTE, "Echec", "http://echecetmat.com", 1};
    DemandeOperation ajoutGo = {AJOUT, "Go", "http:goettic.com", 1};
    DemandeOperation ajoutOthello = {AJOUT, "Othello", "http:oterleau.com", 1};

    ajouterJeu(&bdd, ajoutGo.nomJeu, ajoutGo.param);
    ajouterJeu(&bdd, ajoutOthello.nomJeu, ajoutOthello.param);
    // DemandeOperation fight = {COMBAT, "Echec", "", 0};
    // DemandeOperation afficheJeu = {NBRE, "Go", "", 1};
    // DemandeOperation lanceJeu = {LANCE, "Othello", "", 0};
    pid_t pid = fork();
    if (pid == 0)
    {
        char string[100];
        sprintf(string, "./bin/afficheJeuServeur %d", bdd.nbJeux);
        printf("%s \n", string);

        system(string);
        exit(0);
    }
    char *fifoPath = "./files/fifo";
    mkfifo(fifoPath, 0666);
    int fd = open(fifoPath, O_WRONLY);
    for (size_t i = 0; i < bdd.nbJeux; i++)
    {
        int size = strlen(bdd.tabJeu[i].code);
        write(fd, bdd.tabJeu[i].nomJeu, 25);
        write(fd, &size, sizeof(int));
        write(fd, bdd.tabJeu[i].code, size);
    }
    close(fd);
    wait(NULL);

    exit(0);
}