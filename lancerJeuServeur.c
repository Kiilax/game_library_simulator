#include "bdd.h"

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

int main()
{
    return 0;
}