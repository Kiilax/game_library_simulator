#include "bdd.h"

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

int main()
{
    return 0;
}