## 1 Présentation
Un client désire que nous créions et lancions un serveur qui gère un base de données contenant des jeux (échecs, go, bataille navale, ...). Le but du SAé n’est pas de définir de façon optimale cette base mais juste de s’en servir. On va donc simplement utiliser un tableau de jeux où un jeu est défini par
```c
typedef struct {
    char nomJeu[25];
    char* code; //NULL si le jeu n’a pas encore été téléchargé
} jeu;
```
Un utilisateur peut demander au serveur un certain nombre d’opérations sur les jeux stockés dans la base de données. Chacune de ces opérations à un code (codeOP) et prend un certain temps (que pour simplifier nous considérons comme constant pour chaque opération).
1. Tester si un jeu dont le nom est donné en paramètre est présent dans la base de données. Elle retournera -1 sur un échec, 0 en cas de succès. (Durée : instantané)
2. Affiche la liste des jeux disponibles et téléchargés. Elle retournera -1 sur un échec, le nombre de jeux en cas de succès. (Durée : 1 seconde)
3. Ajouter un jeu dans la base de données : le serveur va télécharger le jeu depuis l’adresse fournie directement. Il retournera retournera -1 sur un échec, sinon la taille en Mio du jeu téléchargé. (Durée : 10 secondes )
4. Supprimer un jeu de la la base de données donné par son nom. Elle effacera le jeu et retournera -1 sur un échec, la taille du jeu en cas de succès. (Durée : 2 secondes )
5. Simuler un combat : le serveur jouera contre lui-même le jeu dont le nom est donné en paramètre. Affichage du gagnant. Pas de retour (Durée : 20 secondes )
6. Lancer un jeu : le serveur charge le jeu en mémoire et le lance en interaction avec un joueur. Affichage du gagnant. Pas de retour (Durée maximale : indéfinie )
### 1.1 Définition d'une demande
Pour simplifier, on s’inspire du format RISC qui impose que les opérations soient toutes de taille fixe et de même structure. On définit donc une demande d’opération sur un jeu par une structure
```c
typedef struct {
    int codeOp; //Code de l’opération// 1 : test, 2 : ajout ...
    char nomJeu[25];
    char param[200]; // Adresse de téléchargement
    int flag; // 0 par défaut : contiendra des informations sur la demande elle-même (vu plus tard)
} demandeOperation;
```
### 1.2 Exécution d'une demande
Une fonction devra être définie et permettra de réaliser une demande passée en paramètre :
```c
int execute_demande(demandeOperation OP) {
    switch(OP.codeOp) {
        case 1: ...; // retour -1 sur un échec, 0 en cas de succès
        case 2: ...; // retour -1 sur un échec, sinon le nombre de jeux téléchargés
        case 3: ...; // retour -1 sur un échec, sinon la taille en kio du jeu téléchargé
        case 4: ...
        ...
    }
}
```
De façon évidente, on ne réalisera pas concrètement toutes les opérations :
- Pour l’opération Ajouter :
  - L’entrée dans la table est créée avec le nom du jeu
  - On ne chargera pas le code réellement. On allouera simplement un nombre aléatoire (compris entre 1 et 1000) de caractères ’*’.
  - Puis on simulera le temps de téléchargement en bloquant le serveur pendant la durée de l’opération (10 secondes).
- Pour l’opération Simuler :
  - On ne lancera pas réellement le code. On simulera simplement le chargement en copiant ce "code" dans un autre tableau "représentant" la mémoire
  - Puis on simulera le temps de combat en bloquant le serveur 20 secondes. Il affichera alors soit "gJ1 ou J2 (au hasard).
- Pour l’opération Lancer :
  - On ne lancera pas réellement le code. On simulera simplement le chargement en copiant ce "code" dans un autre tableau "représentant" la mémoire de jeu.
  - On simulera le temps de jeu en bloquant le serveur jusqu’à ce que l’utilisateur entre un caractère au clavier. Il affichera alors soit Serveur ou Joueur (au hasard).
### 1.3 Exemple d'un programme principal
Une première version (V0) de ce serveur va permettre d’initialiser et tester le service
```c
int main() { // Exemple avec une seule demande d'ajout
    // Déclaration d'une demande :
    demandeOperation DeO = {1, "Echec", "http:echecetmat.com", O};
    // Exécution de l'opération :
    int res = execute_demande(DeO);
    // Affichage du résultat :
    printf("Résultat : %d \n", res);
}
```
Compléter ce programme pour qu’il réalise ces 6 opérations en séquentiel (i.e. l’une après l’autre).
## 2 Un serveur "parallèle"
Le client (acheteur de ce service) à une exigence assez forte → Le serveur doit pouvoir exécuter des
opérations en parallèle tout en limitant la consommation de mémoire et en réduisant au maximum les
temps d’exécution. Le client accepte de faire un développement incrémental et propose donc de tester
3 versions différentes : monolithique, multi-serveur et distante.
#### V1 : Version monolithique (le serveur contient le code de toutes les operation via la fonction void execute_demande(opération OP).
- `V1.a` : Le serveur doit pouvoir lancer des opérations non bloquantes (flag == 0) en parallèle mais aussi être capable d’attendre la fin d’une opération bloquante (flag == 1). Par exemple, il pourrait lancer les 3 premières opérations en parallèle (mode non bloquante), puis lancer la 4ème en mode bloquante (attendre que le jeu soit chargé) et enfin lancer le combat ou le jeu en mode non bloquante :
```c
{1,"Echec","http:echecetmat.com",1},
{3,"Go","http:goettic.com",1},
{3,"Othello", "http:oterleau.com", 1},
{5,"Echec", NULL, 0},
{2,"Go",NULL, 0},
{6,"Othello",NULL, 0}
...
```
- `V1.b` : Le serveur est toujours issu d’un seul code mais intègre le partage de mémoire tout en maintenant la possibilité de parallélisation des exécutions.
#### V2 : Version basée sur un ensemble de serveurs
- `V2.a` : Chaque serveur est spécialisé dans une opération (un serveur CombatServ, un serveur Jeu-Serv...) avec des codes différents du coup : le serveur principal, qui ne contient plus le code correspondant aux opérations, devra lancer le serveur dédié à chaque exécution d’une pération en lui transférant les arguments de celle-ci dont le code du jeu si nécessaire
- `V2.b` : Les serveurs dédiés sont toujours actifs : le serveur principal va juste leur transférer les arguments des opérations à exécuter.
#### V3 : Version dans laquelle les exécutions des opérations se feront sur une ou plusieurs machines distantes
Chacune de ces versions amène un certain nombre de questions auxquelles il va falloir répondre. À titre d’exemple et de manière non exhaustive :
- `V1` : Comment faire pour que des demandes puisse s’exécuter en même temps ? Dans l’un des cas quelles sont les opérations que le serveur doit faire en mode bloquant et pourquoi ? Comment mettre en attente le serveur sur des opérations bloquantes ? Comment faire pour pouvoir exécuter toutes les opérations en parallèle en mode bloquant ou non bloquant ? ...
- `V2` : Comment lancer les serveurs dédiés à la demande ? Comme leur transférer les arguments des opérations à exécuter ? ...
- `V1 et V2` : Comment le serveur peut-il savoir quand un calcul non bloquant a pris fin ? Comment peut-il être sûr qu’il n’en reste plus en cours d’exécution à la fin ? ...
- `V1 et V2` : Quelle est la meilleure version d’après vous ? ...
- `V3` : Comment implanter le code distant ? Comme demander l’exécution distante ? Comment transférer les paramètres et le résultat ?

Dernière contrainte imposée par le client : l’application doit pouvoir être compilée en une seule commande et en plus, uniquement les fichiers mis à jour et ceux dépendant de ceux-ci doivent être compilés.