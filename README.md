# Jeu de la vie en C++ avec SFML

Projet de programmation orientée objet : le jeu de la vie de John Conway, en C++, avec un mode console et un mode graphique (SFML 3).

Nassima Mokhtari et Flavio Zanetti

## Le principe

La grille est remplie de cellules vivantes ou mortes. À chaque itération, toutes les cellules changent en même temps en suivant deux règles :

- une cellule morte avec exactement 3 voisines vivantes devient vivante ;
- une cellule vivante avec 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.

Chaque cellule a 8 voisines. Les bords de la grille ne se rejoignent pas : une case en dehors de la grille compte comme morte.

## Compiler

Sous Ubuntu ou WSL :

```bash
sudo apt install g++ make libsfml-dev
make
```

`make test` compile puis lance les tests, `make clean` supprime le programme compilé.

Sous Windows, on peut aussi compiler avec Visual Studio grâce au fichier `CMakeLists.txt`.

## Lancer le programme

```bash
./gameoflife <fichier> console <n>
./gameoflife <fichier> gui [delai_ms]
./gameoflife --test
```

Exemples :

```bash
./gameoflife data/glider.txt console 10
./gameoflife data/gosper_gun.txt gui 50
```

En mode console, le programme calcule `n` itérations et écrit chacune dans `<nom_du_fichier>_out/iteration_<i>.txt`. Il s'arrête avant la fin si la grille ne bouge plus.

En mode graphique, la simulation démarre tout de suite. Les flèches Haut et Bas changent la vitesse. Le délai entre deux itérations est de 100 ms si on ne le précise pas.

## Format du fichier de départ

La première ligne donne le nombre de lignes et de colonnes, ensuite on écrit la grille avec des 1 (vivante) et des 0 (morte). C'est l'exemple de l'énoncé :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Le dossier `data` contient quelques grilles d'exemple : le planeur de l'énoncé, un clignotant, un canon à planeurs, et un fichier volontairement faux (`invalide.txt`) pour voir le message d'erreur.

## Organisation du code

Tout le code est dans `src` :

| Classes | Rôle |
|---|---|
| `CellState`, `AliveState`, `DeadState` | État d'une cellule (vivante ou morte) |
| `Cell`, `Grid` | Les cellules et la grille |
| `Rule`, `ConwayRule` | Les règles d'évolution |
| `Simulation` | Le calcul des itérations |
| `GridFile`, `TextGridFile` | La lecture et l'écriture des fichiers |
| `Mode`, `ConsoleMode`, `GraphicMode` | Le mode console et le mode graphique |
| `UnitTests` | Les tests unitaires |

`GraphicMode` est la seule classe qui utilise SFML. La même `Simulation` sert pour les deux modes.

## Diagrammes

- `docs/uml/conception` : diagrammes de classes, de séquence et d'activité du programme ;
- `docs/uml/prototype_initial` : diagrammes de notre premier prototype (avec raylib), à partir duquel nous avons construit le projet.

Les fichiers `.puml` peuvent être ouverts avec l'extension PlantUML de VS Code.

## Tests

`./gameoflife --test` lance 13 tests : le clignotant, le bloc, le planeur, une cellule seule, les bords, la détection d'une grille stable, la lecture de fichiers corrects et incorrects, et l'écriture puis la relecture d'une grille.

La fonction `UnitTests::CheckAfter(initiale, attendue, n)` vérifie la grille obtenue après `n` itérations.
