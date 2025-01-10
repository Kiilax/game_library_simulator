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
            printf("Jeu %s trouvé\n", nomJeu);
            return 0;
        }
    }
    printf("Jeu non trouvé\n");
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

        bdd->tabJeu[bdd->nbJeux].code = malloc((taille + 1) * sizeof(char));

        for (int i = 0; i < taille; i++)
        {
            bdd->tabJeu[bdd->nbJeux].code[i] = '*'; // Allocation de la mémoire pour le code
        }
        bdd->tabJeu[bdd->nbJeux].code[taille] = '\0';
        if (bdd->tabJeu[bdd->nbJeux].code == NULL)
        {
            printf("Erreur d'allocation de mémoire\n");
            return -1;
        }
        bdd->nbJeux++;

        printf("\033[1;33mTéléchargement du jeu %s en cours...\033[0m\n", nomJeu);
        sleep(1); // Temps de téléchargement
        printf("\033[1;32mTéléchargement de %s terminé\033[0m\n", nomJeu);

        return taille;
    }
    printf("\033[1;31mNombre maximum de jeux atteint\033[0m\n");
    return -1;
}

/**
 * Supprime un jeu de la base de données et retourne la taille du jeu supprimé
 * Retourne -1 si le jeu n'est pas trouvé
 */
size_t supprimerJeu(BaseDeDonnees *bdd, char *nomJeu)
{
    for (int i = 0; i < bdd->nbJeux; i++)
    {
        if (strcmp(nomJeu, bdd->tabJeu[i].nomJeu) == 0)
        {
            size_t taille = strlen(bdd->tabJeu[i].code);
            printf("\033[1;33mSuppression du jeu %s de taille %ld\033[0m\n", nomJeu, taille);
            free(bdd->tabJeu[i].code); // Libération de la mémoire
            for (int j = i; j < bdd->nbJeux - 1; j++)
            {
                bdd->tabJeu[j] = bdd->tabJeu[j + 1]; // Décalage des jeux
            }
            bdd->nbJeux--;
            sleep(2);
            printf("\033[1;32mJeu %s supprimé\033[0m\n", nomJeu);
            return taille;
        }
    }
    printf("\033[1;31mJeu non trouvé\033[0m\n");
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
            printf("\033[1;33mCombat en cours...\033[0m\n");
            sleep(3);
            srand(time(NULL));
            if (rand() % 2 == 0)
            {
                printf("\033[1;32mJoueur 1 a gagné\033[0m\n");
            }
            else
            {
                printf("\033[1;32mJoueur 2 a gagné\033[0m\n");
            }
            return;
        }
    }
    printf("\033[1;31mJeu non trouvé\033[0m\n");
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
            printf("\033[1;33mLancement du jeu %s\033[0m\n", nomJeu);
            scanf("%*c");
            srand(time(NULL));
            if (rand() % 2 == 0)
            {
                printf("\033[1;32mVous avez gagné\033[0m\n");
            }
            else
            {
                printf("\033[1;32mLe serveur a gagné\033[0m\n");
            }
            return;
        }
    }
    printf("\033[1;31mJeu non trouvé\033[0m\n");
}