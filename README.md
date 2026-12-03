# Game of Life — C++ / SFML

Projet du bloc Programmation Orientée Objet — CESI Lille (A2 CPI).
Implémentation orientée objet du jeu de la vie de Conway, en mode console et en mode graphique (SFML).

Binôme : Nassima Mokhtari, Flavio Zanetti

## Règles

- Une cellule morte qui a exactement 3 voisines vivantes devient vivante.
- Une cellule vivante qui a 2 ou 3 voisines vivantes reste vivante, sinon elle meurt.
- Le voisinage est formé des 8 cellules adjacentes. Les bords ne se rejoignent pas.

## Installation (Ubuntu / WSL)

```bash
sudo apt install g++ make libsfml-dev
```

Le projet utilise SFML 3 (version fournie par Ubuntu 26.04).

## Compilation

```bash
make          # compile le programme gameoflife
make test     # compile puis lance les tests unitaires
make clean    # supprime les fichiers compilés
```

## Utilisation

```bash
./gameoflife <fichier> console <n>       # calcule n itérations
./gameoflife <fichier> gui [delai_ms]    # affichage graphique (délai par défaut : 100 ms)
./gameoflife --test                      # lance les tests unitaires
```

Exemples :

```bash
./gameoflife data/glider.txt console 10
./gameoflife data/gosper_gun.txt gui 50
```

- **Mode console** : chaque itération est écrite dans `<nom_du_fichier>_out/iteration_<i>.txt`, au même format que le fichier d'entrée. Le programme s'arrête plus tôt si la grille n'évolue plus.
- **Mode graphique** : la simulation démarre au lancement. Flèche Haut = plus rapide, flèche Bas = plus lent, Espace = pause, Échap = quitter.

## Format du fichier d'entrée

La première ligne donne le nombre de lignes et de colonnes, puis la matrice de 0 (morte) et 1 (vivante) :

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Un fichier mal formé (valeur autre que 0 ou 1, valeurs manquantes ou en trop, taille invalide) est refusé avec un message d'erreur.

## Architecture

| Dossier | Classes | Rôle |
|---|---|---|
| `src/core` | `CellState`, `AliveState`, `DeadState`, `Cell`, `Rule`, `ConwayRule`, `Grid`, `Game` | Logique métier, sans aucune dépendance à SFML |
| `src/io` | `GridReader`, `GridWriter` | Lecture et écriture des fichiers |
| `src/modes` | `Mode`, `ConsoleMode`, `GraphicMode` | Façons de faire tourner le jeu (seul `GraphicMode` utilise SFML) |
| `src/app` | `Application` | Lit les arguments, crée le jeu et choisit le mode |
| `tests` | `GameTester` | Tests unitaires |

Choix principaux :

- **États des cellules** : hiérarchie `CellState` ← `AliveState` / `DeadState` (polymorphisme). Une seule instance de chaque état est partagée par toutes les cellules.
- **Règles** : hiérarchie `Rule` ← `ConwayRule`. Une nouvelle règle = une nouvelle classe, sans modifier le reste.
- **Mise à jour simultanée** : en deux phases (`prepareNext()` puis `commit()`), pour que toutes les cellules changent en même temps.
- **Découplage** : le même objet `Game` est utilisé par le mode console et par le mode graphique.

Les diagrammes UML (classes, séquence, activité) sont dans `docs/uml/conception/`.

## Tests

`./gameoflife --test` vérifie notamment : le clignotant, le bloc stable, le déplacement du planeur, la mort d'une cellule isolée, le comportement aux bords, la détection de stabilité, et la lecture / écriture des fichiers (y compris les fichiers invalides).

La fonction `GameTester::checkAfter(initiale, attendue, n)` vérifie la grille obtenue après `n` itérations.
