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

## V1 _(presque fini, il faudrait coder les forks pour V1.a)_

**V1.a :** Si on se sert de fork pour exécuter les tâches en parallèles on se retouve avec un problème majeur. Le fils est incapable de modifier la base de données car il va en faire une copie conforme puis exécuter la requête dedans ce qui fait qu'à la fin du programme, quand celui-ci meurt, la base de données d'origine n'aura jamais été modifiée.

**V1.b :** La solution est donc de se servir de threads pour exécuter chaque requête. Notre serveur est capable de lancer des opérations bloquantes ou non grâce à la création de threads dans `serveur.c`.

- **Si les opérations sont bloquantes :** la fonction `executeDemande`qui s'occupe de créer les threads attendra qu'ils aient fini avant de continuer.
- **Si elles sont non-bloquantes :** une fois le thread créé, la fonction `executeDemande`ne l'attend pas et va stocker le thread dans une structure de threads et c'est à la fin du programme qu'une boucle va lire la structure et s'occuper de tous les attendre avant de s'arrêter.

## V2 _(V2.a fini)_

**V2.a :** FINI

- plusieurs classes ont été créées : `ajoutJeuServeur.c`, `afficheJeuServeur.c`, `lanceJeuServeur.c`, `supprimeJeuServeur.c`, `simuleJeuServeur.c`, `chercheJeuServeur.c`
- `bdd.c` a été supprimée
- On se sert de `fork()` pour appeler les autres serveurs avec la commande `system()`
- On transmet les informations nécessaires à chaque serveur via des pipes (en général la base de données)

**V2.b :** A FAIRE

## V3 _(il faudra attendre S32 pour les sockets)_

A faire :

- Créer une branche V3
- Commencer à coder
