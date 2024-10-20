#include "bdd.h"

int chercheJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            printf("Jeu %s trouvé\n", nomJeu);
            return 0;
        }
    }
    printf("Jeu non trouvé\n");
    return -1;
}

int afficheNbJeuxTelecharges(BaseDeDonnees *bdd)
{
    int nbJeuxTelecharges = 0;
    sleep(1);
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        printf("Jeu n°%d : %s\n", i, bdd->tabJeu[i].nomJeu);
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
    return nbJeuxTelecharges;
}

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

int supprimerJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            sleep(2);
            int taille = strlen(bdd->tabJeu[i].code);
            free(bdd->tabJeu[i].code); // Libération de la mémoire
            for (int j = i; j < bdd->nbJeux - 1; j++)
            {
                bdd->tabJeu[j] = bdd->tabJeu[j + 1]; // Décalage des jeux
            }
            bdd->nbJeux--;
            printf("Jeu %s supprimé\n", nomJeu);
            return taille;
        }
    }
    printf("Jeu non trouvé\n");
    return -1;
}

void simulerCombat(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            printf("Combat en cours...\n");
            sleep(20);
            srand(time(NULL));
            if (rand() % 2 == 0)
            {
                printf("Joueur 1 a gagné\n");
            }
            else
            {
                printf("Joueur 2 a gagné\n");
            }
            return;
        }
    }
    printf("Jeu non trouvé\n");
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