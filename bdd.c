#include "bdd.h"

/**
 * Cherche un jeu dans la base de données
 * Retourne 0 si le jeu est trouvé, -1 sinon
 */
int chercheJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            return 0;
        }
    }
    return -1;
}

/**
 * Affiche chaque jeu de la base de données et retourne le nombre de jeux téléchargés
 * Retourne -1 si aucun jeu n'a été téléchargé
 */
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
        return -1;
    }
    return nbJeuxTelecharges;
}

/**
 * Ajoute un jeu à la base de données et retourne la taille du jeu ajouté
 * Retourne -1 si la base de données est pleine
 */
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
        bdd->nbJeux++;

        printf("Téléchargement du jeu %s en cours...\n", nomJeu);
        sleep(1); // Temps de téléchargement
        printf("Téléchargement de %s terminé\n", nomJeu);

        return taille;
    }
    return -1;
}

/**
 * Supprime un jeu de la base de données et retourne la taille du jeu supprimé
 * Retourne -1 si le jeu n'est pas trouvé
 */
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
            return taille;
        }
    }
    return -1;
}

/**
 * Simule un combat entre deux joueurs sur un jeu
 */
void simulerCombat(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            printf("Combat en cours...\n");
            sleep(3);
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

/**
 * Lance un jeu et affiche le résultat
 */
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