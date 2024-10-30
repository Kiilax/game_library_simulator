# SAE S31 _(Simon, Océane, Kilian)_

**_Compilation_** :

```bash
make
```

**_Exécution_** :

```bash
./bin/serveur
```

## V0 _(fini)_

Projet de base entièrement fonctionnel. Le `main()` se trouve dans serveur.c et il test toutes les fonctions de `bdd.c`.
Voilà le plan du projet actuellement :

- `bdd.h` contient :
  - les includes nécessaires
  - la struct Jeu
  - la struct DemandeOperation
  - le tableau de tous les jeux
  - les prototypes des fonctions
- `bdd.c` contient :
  - les variables globales (tableau de jeux, taille du tableau)
  - la fonction `chercheJeu(BaseDeDonnees* bdd, char* nomJeu)`
  - la fonction `afficheNbJeuxTelecharges(BaseDeDonnees* bdd)`
  - la fonction `ajouterJeu(BaseDeDonnees* bdd, char* nomJeu, char* adresse)`
  - la fonction `supprimerJeu(BaseDeDonnees* bdd, char* nomJeu)`
  - la fonction `simulerCombat(BaseDeDonnees* bdd, char* nomJeu)`
  - la fonction `lancerJeu(BaseDeDonnees* bdd, char* nomJeu)`
- `serveur.c` contient :
  - la fonction `executeDemande(DemandeOperation demande)`
  - la fonction `main()`

## V1 _(fini)_

**V1.A :** Notre serveur est capable de lancer des opérations bloquantes ou non grâce à la création de threads dans `serveur.c`.

- **Si les opérations sont bloquantes :** la fonction qui s'occupe de créer les threads attendra qu'ils aient fini avant de continuer.
- **Si elles sont non-bloquantes :** une fois le thread créé, la fonction ne l'attend pas et va stocker le thread dans une structure de threads et c'est à la fin du programme qu'une boucle va s'occuper de tous les attendre avant de finir.

## V2 _(en cours)_

- Simon est dessus, plusieurs classes ont été créées : `combatServeur.c`, etc...
- `bdd.c` a été supprimée
- Il faudra se servir de `fork()`, `execv()` et des `pipes` pour communiquer entre les serveurs
- Il faudra également mettre le `MakeFile` à jour.

## V3 _(il faudra attendre S32 pour les sockets)_

A faire :

- Créer une branche V3
- Commencer à coder
