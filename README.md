# QwirkleInC

Jeu Qwirkle en langage C réalisé dans le cadre d'un projet avec un groupe de 4 personnes.

Le jeu  Qwirkle se compose de 108 tuiles. Les tuiles peuvent être de plusieurs couleurs et formes différentes.
Les couleurs sont le rouge, l'orange, le jaune, le vert, le bleu et le violet.
et les formes sont le cercle, la croix, le losange, le carré, l'étoile et le trèfle.

Principe du jeu:

Les joueurs commencent le jeu avec six tuiles. Le premier joueur pose des blocs de tuiles d'un seul attribut  (couleur ou forme mais pas les deux) sur le plateau. Par la suite, un joueur ajoute des blocs de tuiles adjacents à au moins un bloc précédemment joué. Les tuiles doivent toutes être jouées sur une même ligne,et correspondre,sans doublons, à la couleur ou à la forme du bloc précédent.

Les joueurs marquent un point pour chaque tuile posée. IL marque également des points pour toutes les tuiles adjacentes. Si un joueur complète une ligne contenant les six formes ou couleurs, six points supplémentaires sont marqués. Le joueur pioche ensuite dans le sac pour avoir 6 tuiles dans sa main.

Le jeu se termine lorsqu'il n'y a plus de tuiles dans le sac et un joueur n'a plus de tuiles dans sa main, le joueur avec le meilleur score gagne la partie.

Les règles du jeu sont disponibles dans QwirkleInC/Règles/Qwirkle_regles_FR_web.pdf.

Pour pouvoir compiler le projet, deux librairies sont nécessaires: la SDL2.0 et la SDL_TTF .
Pour installer le paquet de développement de la SDL2.0 sous linux,il faut écrire la commande suivante dans le terminal: 
	     - apt-get install libsdl2-dev 
et pour avoir la librairie SDL_TTF:
	     - sudo apt-get install libsdl2-ttf-dev

## Compilation et lancement rapide (Linux)

Dans le dossier `Qwirkle`, vous pouvez compiler via CMake :

```
cmake -S . -B build
cmake --build build
```

Puis lancer le jeu :

```
./build/qwirkle
```

### Options utiles

* `--players N` : démarre une partie avec `N` joueurs (de 2 à 4).
* `--tests` : exécute les tests unitaires (si l'exécutable a été compilé avec `ENABLE_TESTS`).

Exemple :

```
./build/qwirkle --players 3
```

## Installation et lancement (Windows)

Deux options simples :

### Option A — MSYS2 (recommandé)

1. Installer MSYS2 : https://www.msys2.org/
2. Ouvrir **MSYS2 MINGW64** puis installer les dépendances :

```
pacman -S --needed mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake \
mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_ttf
```

3. Depuis le dossier `Qwirkle`, compiler :

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

4. Lancer le jeu :

```
./build/qwirkle.exe
```

### Option B — Code::Blocks (projet fourni)

1. Installer Code::Blocks + MinGW.
2. Ouvrir `Qwirkle/Qwirkle.cbp`.
3. Vérifier que `SDL2.dll` et `SDL2_ttf.dll` sont bien dans le même dossier que l'exécutable.
4. Build & Run.
	     
Pour pouvoir compiler le projet avec les tests unitaires, il est nécessaire d'avoir la librairie cmoka
Entrer les commandes suivante dans un dossier que l'on pourra supprimer par la suite :

         - sudo wget https://cmocka.org/files/1.1/cmocka-1.1.1.tar.xz
         - sudo tar xf cmocka-1.1.1.tar.xz
         - sudo cmake cmocka-1.1.1
         - sudo make install
         - sudo ldconfig

Pour compiler l'exécutable avec les tests unitaires :

```
cmake -S . -B build -DENABLE_TESTS=ON
cmake --build build
```

