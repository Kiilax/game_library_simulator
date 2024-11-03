#include "bdd.h"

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

int main()
{
    return 0;
}