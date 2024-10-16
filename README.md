# SAE S31 *(Simon, Océane, Kilian)*
***Compilation*** : C'est le Makefile qui s'occupe de la compilation. Pour le lancer, il suffit de taper :
```bash
$ make
```
***Exécution*** : Pour lancer le programme, c'est `serveur` qui doit être exécuté :
```bash
$ ./bin/serveur
```
## V0 :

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
    - la fonction `chercheJeu(char* nomJeu)`
    - la fonction `afficheNbJeuxTelecharges()`
    - la fonction `ajouterJeu(char* nomJeu, char* adresse)`
    - la fonction `supprimerJeu(char* nomJeu)`
    - la fonction `simulerCombat(char* nomJeu)`
    - la fonction `lancerJeu(char* nomJeu)`
- `serveur.c` contient :
    - la fonction `executeDemande(DemandeOperation demande)`
    - la fonction `main()`
## V1 :
Simon a créé une branche V1 et est dessus alors on ne touche pas !!!
## V2 :
A faire :
- Créer une branche V2
- Commencer à coder
## V3 :
A faire :
- Créer une branche V3
- Commencer à coder