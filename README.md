# 🎮 Games

Quatre jeux que j'ai créés en **C**, qui se jouent dans le terminal.

| Jeu | En bref | Bibliothèques | Lancer |
|---|---|---|---|
| 💣 [**Minesweeper**](minesweeper/) | Le démineur classique, en couleurs, avec des cartes personnalisables de 9×9 à 100×100 | ncurses | `make && ./minesweeper` |
| 🔴🟡 [**Puissance 4**](puissance_4/) | Puissance 4 à deux joueurs, en trois versions qui montrent l'évolution du projet (la v3 a des couleurs et une animation de chute) | bibliothèque standard C | `cc puissance4_v3.c -o p4 && ./p4` |
| 🔺 [**Spike Game**](spike_game/) | Un jeu de plateforme piégé, plein de pics cachés et avec un compteur de morts | ncurses, C23 | `make play` |
| ♟️ [**Chess**](chess/) 🚧 | Un jeu d'échecs avec des pièces dessinées en Unicode et un damier en couleurs. **En construction** : le plateau et le curseur sont prêts, les déplacements et les règles arrivent | ncursesw | `make && ./chess` |

Pour l'installation, les commandes, les règles et le fonctionnement de chaque jeu, va voir le README de son dossier :

- [minesweeper/README.md](minesweeper/README.md)
- [puissance_4/README.md](puissance_4/README.md)
- [spike_game/README.md](spike_game/README.md)
- [chess/README.md](chess/README.md) (en construction)

## Prérequis

- **macOS** : les jeux ont été testés sur Apple Silicon.
- Les **Xcode Command Line Tools**, qui fournissent `cc`, `make` et ncurses. Pour les installer : `xcode-select --install`
- **Exception, Chess** : il est développé sous **Linux** (Ubuntu) et a besoin de **ncursesw** (`sudo apt install libncurses-dev`). Il n'a pas encore été testé sur macOS.

Chaque commande « Lancer » du tableau se tape depuis le dossier du jeu.
