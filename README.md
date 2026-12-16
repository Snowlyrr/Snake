# Snake

Jeu du Snake dans le terminal, en C++, avec la librairie `terminal_ctrl`.

## Lancer le jeu

Il faut CMake et un compilateur C++20.

```bash
cmake -S . -B build
cmake --build build
./build/snake
```

Touches : flèches ou ZQSD pour bouger, P pour la pause, Echap pour quitter.

## Organisation du code

- `main.cpp` : lance le menu, la partie et l'ecran de fin
- `position.hpp` : les positions
- `board.hpp` / `board.cpp` : le plateau et les murs
- `Snake.hpp` / `Snake.cpp` : le serpent (deplacement, direction, collision avec lui-meme)
- `game.hpp` / `game.cpp` : la boucle de jeu, l'affichage et la nourriture
- `menu.hpp` / `menu.cpp` : le menu de demarrage et l'ecran de fin
- `levels.hpp` / `levels.cpp` : les niveaux avec des murs internes

## Améliorations

- J'ai ajoute des couleurs au jeu pour donner plus de vie et le rendre plus sympa a jouer meme sans interface graphique

- Mais j'ai aussi ajouter des niveaux pour rendre plus complexe le jeu et que les personnes de tous niveaux puissent jouer comme ils le souhaitent

- Pour finir j'ai ajouter la mise en pause du jeu au cas ou les parents/copines ... nous appellent pour aller manger, comme ca on ne perd pas la progression

## Bilan, problèmes rencontrés et solutions trouvées

J'avais oublie le `clear_screen` au debut... donc l'ecran clignottait, mais je me suis rendu compte assez vite de cet oubli 

Le fait de devoir ajoute la tete et enlever la queue n'a pas ete intuitif des le debut, donc j'ai un peu reflechi a cela et une fois trouver tout a derouler 

J'avais oublie d'enlever le fait que l'on ne peux pas mettre les fruits sur les murs ou sur le serpent... Par la suite j'ai regler ca avec la liste `libre`

Et puis c'est deja pas mal apres je ne crois pas que j'ai beaucoup bute sur un autre probleme, juste peut etre le fait d'un bug lors d'un demi tour rapide ou j'ai interdit d'aller a l'oppose mais cela posais soucis quand on appuyait sur les touches rapidement et donc le serpent mourrait seul.


## Planning

| Date | Durée | Travail | Bilan |
|---|---|---|---|
| Mer 26 nov | 2h | CMake, Position, Board avec les murs, Snake | |
| Jeu 27 nov | 2-3h | draw, boucle de jeu, clavier | serpent bouge |
| Dim 30 nov | 3h | Nourriture, score, collision | le jeu de base fonctionne |
| Ven 12 déc | 2h | Menu de démarrage, écran de fin, correction du demi-tour | |
| Sam 13 déc | 2h | Amélioration niveaux avec murs internes | |
| Mar 16 déc | 2h30 | Pause, couleurs | Le jeu est beau et jouable donc parfait| |


