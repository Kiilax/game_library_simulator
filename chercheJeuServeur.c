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

int main()
{
    return 0;
}