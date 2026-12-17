# Projet_snake
Projet Snake CPP - Paloma Humbrecht IMAC 2029

### Indications pour exécuter mon programme
Pour utiliser les touches flèches du clavier, mon programme peut être lancé dans une console PowerShell externe.

Sinon, j'ai également crée une configuration VS Code nommée "Snake - Console externe" pour exécuter le programme avec F5.

Sous Windows, depuis le dossier principal :
.\build\snake.exe


## 1. Fonctionnalités du jeu

Ce programme propose les fonctionnalités suivantes :

- Menu de démarrage permettant de sélectionner la taille du plateau et le choix des touches directionnelles
- Déplacement du serpent en temps réel
- Contrôle des déplacements avec le clavier
- Génération aléatoire de nourriture
- Augmentation du score et croissance du serpent
- Détection des collisions avec les murs et le corps
- Affichage du score final une fois la partie terminée


Trois tailles de plateau sont disponibles :

- Petit : 15 x 15
- Moyen : 20 x 20
- Grand : 30 x 20

(Choix à faire en début de partie)


## 2. Organisation du code

J'ai choisi de séparer mon programme en plusieurs fichiers afin de faciliter la compréhension, l'organisation et la modification du code.
Ainsi, j'ai séparé le code concernant le serpent, le plateau, les positions et l'ennemi (amélioration) :

### Position

Les fichiers `position.hpp` et `position.cpp` permettent de représenter les coordonnées d'une case du plateau avec les deux coordonnées : `x` et `y`.

### Plateau

Les fichiers `plateau.hpp` et `plateau.cpp` contiennent les éléments liés au plateau.

Ils permettent notamment de :

- Définir les dimensions du plateau
- Détecter les murs avec `mur()`
- Générer la nourriture à des positions aléatoires avec `spawn_food()`
- Afficher le plateau, le serpent, la nourriture et l'ennemi avec `draw()`

### Snake

Les fichiers `Snake.hpp` et `Snake.cpp` contiennent la
structure du serpent et ses fonctions.

La structure `Snake` possède :

- `body` : un tableau (de type `vector`) contenant les positions de chaque élément du serpent
- `direction` : sa direction actuelle, type `enum` pour renger les 4 directions
- `score` : le score du joueur donc de type `int`

Les fonctions permettent d'initialiser le serpent au début du jeu, de le déplacer, de gérer la nourriture et de détecter les collisions.

### main.cpp

Le fichier `main.cpp` contient la fonction principale du jeu. On y retrouve donc le menu de démarrage, l'initialisation des utilisés, la lecture du clavier et la boucle principale. Il coordonne également les déplacements, les collisions et la fin de la partie.

## 3. Choix d'implémentation

### Représentation du serpent

J'ai utilisé un `std::vector<Position>` pour stocker les
positions des différentes parties du serpent et ainsi pouvoir utiliser sa tête indépendamment du reste de son corps dans certaines fonctions. Celle-ci correspond au premier élément du vecteur (indice 0).

Lors d'un déplacement, une nouvelle tête est ajoutée au début du vecteur avec `insert()` et le dernier élément est supprimé avec `pop_back()`. De cette manière, le serpent conserve sa longueur.

### Déplacements

Les directions sont représentées par une énumération `Direction` contenant donc les valeurs `Up`, `Down`, `Left` et `Right`.

### Nourriture

La fonction `spawn_food()` utilise `std::rand()` pour générer des coordonnées aléatoires.

J'ai modifié légèrement `std::rand() % ()` pour empêcher la nourriture d'apparaître sur un mur (car par défaut le tirage aléatoire commence à 0 donc sur un mur, et il ne faut pas oublier de retirer `2` aux dimensions du plateau pour ne pas tomber sur un mur non plus). Grâce à une condition, j'ai aussi veillé à ce qu'elle n'apparraisse pas sur le serpent.

Lorsque le serpent mange, son score augmente, son corps s'allonge et une nouvelle nourriture est générée à une position aléatoire.

### Collisions

La collision avec les murs est détectée en comparant la position de la tête aux limites du plateau.

Pour la collision avec le corps, je compare la position de la tête aux autres éléments du tableau `body`, sans prendre en compte la tête elle-même.

### Améliorations

J'ai ajouté deux fonctionnalités à mon programme.

La première permet de choisir les touches à utiliser pour diriger le serpent. Le jeu de base utilise les flèches directionnelles. J'ai donc ajouté dans la boucle principale du fichier `main()` la détection des touches QZSD (Q-Droite, D-Gauche, Z-Haut, S-Bas) en laissant le choix au joueur dans le menu de démarrage.

De plus, j'ai ajouté un ennemi dans le jeu, représenté par la lettre Z, dont j'ai ajouté l'affichage dans le fichier `plateau.cpp`. J'ai pour cela crée les fichiers `ennemi.cpp` et `ennemi.hpp` où je crée mon ennemi avec une structure (comme le serpent) contenant seulement sa position et sa direction. 

J'ai également recrée une fonction permettant de le déplacer de manière aléatoire. Pour choisir les directions aléatoirement, j'ai associé chaque direction à un chiffre. Si l'ennemi rencontre un mur, alors il revient à sa position précédente.

J'ai aussi fait en sorte que la partie se termine si l'ennemi touche le serpent en utilisant mes fonctions précédentes qui comparent des positions.

## 4. Difficultés majeures rencontrées et solutions

### Croissance du serpent

Quand la tête du serpent se retrouve sur la même position que la nourriture, il doit la manger et donc grandir. Au début je cherchais donc à ajouter un élément au bout du corps du serpent avant de me rendre compte que c'était plus simple de garder l'élément qui est supprimé s'il n'y a pas de nourriture (déplacementdu serpent) et d'ajouter un élément de corps en avant-dernière position.

### Dépendances entre les fichiers

J'ai rencontré plusieurs erreurs de compilation, notamment lorsque les structures `Snake` et `Plateau` n'étaient pas reconnues dans certains fichiers.

J'ai résolu ces problèmes en corrigeant les inclusions avec lesquelles je m'étais emmêlé les pinceaux.

### Lecture du clavier

Les touches directionnelles n'étaient pas  reconnues lorsque le programme était lancé dans le terminal de VS Code.

Après plusieurs tests, j'ai constaté que la lecture fonctionnait dans une console PowerShell externe.

J'ai donc créé le fichier `launch.json` permettant de lancer le programme dans une console externe avec F5.

### Génération de la nourriture

Au début, la nourriture n'apparaissait pas du tout sur le plateau. L'erreur venait des bornes avec `std::rand() % ()` que j'avais écrit `std::rand() % (plateau.width-1)` au lieu de `1+std::rand() % (plateau.width-2)`.
Ensuite, la première apparaissait donc mais une fois mangée par le serpent il n'y en avait pas d'autres.
Avec un test rapide j'ai constaté que les coordonnées de la nourriture changeaient bien, c'était donc juste un problème d'affichage.

Pour régler cela j'ai modifié les conditions permettant de vérifier que la position de la nourriture est libre et corrigé une légère erreur dans ma fonction qui regarde si une position est un élément du corps du serpent ou non.

### Collision avec le corps

Ma première vérification de collision comparait la tête à l'ensemble du serpent, y compris elle-même ce qui arrêtait la partie immédiatemment.

J'ai résolu ce problème en créant une vérification qui compare la tête uniquement aux autres éléments du corps.

