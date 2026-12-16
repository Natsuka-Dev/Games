# 🔴🟡 Puissance 4

Un **Puissance 4 pour deux joueurs** sur le même ordinateur, qui se joue dans le terminal et qui est écrit en **C**.

Ce dossier contient **trois versions** du jeu, qui montrent comment le projet a évolué : d'un tableau à une dimension écrit entièrement à la main, jusqu'à une version en couleurs avec une animation de chute des jetons et la ligne gagnante en surbrillance.

```
 _|1|2|3|4|5|6|7|
|1|_|_|_|_|_|_|_|
|2|_|_|_|_|_|_|_|
|3|_|_|_|_|_|_|_|
|4|_|_|_|O|_|_|_|
|5|_|_|X|O|_|_|_|
|6|_|X|X|O|X|_|_|
```

*(affichage des versions v2 et v3)*

---

## Sommaire

- [Les trois versions](#les-trois-versions)
- [Dépendances](#dépendances)
- [Compilation](#compilation)
- [Lancer une partie](#lancer-une-partie)
- [Règles](#règles)
- [Fonctionnement du code](#fonctionnement-du-code)
- [Limites connues](#limites-connues)

---

## Les trois versions

| Fichier | Plateau | Nouveautés |
|---|---|---|
| `puissance4_v1.c` | Tableau `char tab[42]` (6 × 7 = 42, comme l'École 42 😉), rangé colonne par colonne | Première version : chaque colonne a son propre compteur de hauteur, victoire verticale, horizontale et diagonale |
| `puissance4_v2.c` | Tableau 2D `char tab[7][8]` initialisé avec `memset` | **Animation** du jeton qui tombe (`nanosleep`, 150 ms par case), et le message de victoire précise *comment* on a gagné (verticalement, horizontalement ou en diagonale) |
| `puissance4_v3.c` | Tableau 2D de chaînes `char* tab[6][7]` | **Couleurs ANSI** (`X` en rouge, `O` en jaune), **les jetons gagnants passent en vert**, animation plus rapide (100 ms), refus des saisies qui ne sont pas des nombres |

👉 **La version recommandée est la v3**, c'est la plus complète.

---

## Dépendances

Aucune bibliothèque externe : uniquement la bibliothèque standard C et POSIX.

| Dépendance | Versions | Rôle |
|---|---|---|
| **Compilateur C** (`cc` / `clang` / `gcc`) | toutes | Compiler le programme. Sur macOS : `xcode-select --install` |
| `<stdio.h>` (`printf`, `scanf`, `getchar`) | v1, v2, v3 | Affichage du plateau et saisie des joueurs |
| `<string.h>` (`memset`, `strcmp`) | v2, v3 | Remplir le plateau (v2) et comparer les cases (v3) |
| `<time.h>` (`nanosleep`, **POSIX**) | v2, v3 | Animation de la chute des jetons |
| **Terminal compatible ANSI** | v3 | Afficher les couleurs (`\033[1;31m`, etc.) |
| **Terminal en UTF-8** | v1, v2, v3 | Afficher les accents et l'emoji 🏆 |
| **Compilateur acceptant les identifiants UTF-8** | v1 | La v1 utilise la variable `case_jouée` (accent). Clang et GCC ≥ 10 l'acceptent |

> `nanosleep` fait partie de POSIX : les versions v2 et v3 fonctionnent sous **macOS**, **Linux** et **WSL**, mais pas avec un compilateur Windows natif (MSVC). La v1 n'utilise que `<stdio.h>`.

Les trois versions ont été testées et compilent sans erreur avec **Apple clang 21** sur **macOS (Apple Silicon)**.

---

## Compilation

Il n'y a pas de `Makefile` : chaque version se compile en une seule commande, depuis le dossier `puissance_4/`.

```bash
cc puissance4_v1.c -o puissance4_v1
cc puissance4_v2.c -o puissance4_v2
cc puissance4_v3.c -o puissance4_v3
```

---

## Lancer une partie

```bash
./puissance4_v3
```

1. Chaque joueur entre son **nom**. Ce doit être **un seul mot**, car `scanf("%s")` s'arrête au premier espace, et il ne doit pas dépasser 49 caractères, car le tampon fait 50 octets.
2. Le **joueur 1** joue les `X`, le **joueur 2** joue les `O`, et ils jouent à tour de rôle.
3. À chaque tour, tape le **numéro de colonne** (`1` à `7`), puis appuie sur `Entrée`.
4. Pour quitter avant la fin : `Ctrl + C`.

---

## Règles

- Le jeton tombe dans la **case libre la plus basse** de la colonne choisie.
- Le premier joueur qui aligne **4 jetons**, que ce soit **verticalement**, **horizontalement** ou **en diagonale**, gagne : `Félicitations <nom>! Tu as gagné 🏆`.
- Si les **42 cases** sont remplies sans alignement, la partie se termine sur une **égalité**.
- Si la colonne n'existe pas ou si elle est pleine, le jeu affiche un message et le même joueur rejoue.

---

## Fonctionnement du code

### v1 : tableau à une dimension

- Les 42 cases sont rangées **colonne par colonne** : la colonne 1 correspond aux indices `0–5`, la colonne 2 aux indices `6–11`, etc. Une variable par colonne (`un`, `deux`, …, `sept`) garde l'indice de la dernière case remplie.
- Pour tester une victoire, le programme se déplace dans le tableau avec des écarts fixes : `-1` (vertical, vers le bas uniquement), `±6` (horizontal), `±7` et `±5` (diagonales). Des listes d'indices « bords » l'empêchent de passer d'un côté du plateau à l'autre.

### v2 : tableau 2D et animation

- Le plateau `tab[7][8]` utilise les indices `1–6` pour les lignes et `1–7` pour les colonnes. La macro `WHO` place un `X` ou un `O` selon le joueur.
- Le jeton « tombe » : il est posé, le programme attend 150 ms, le plateau est affiché, puis le jeton est effacé et descend d'une case, jusqu'à toucher un obstacle.
- Le type de victoire est retenu (`42` vertical, `43` horizontal, `44` diagonal) pour afficher le bon message.

### v3 : couleurs et ligne gagnante

- Chaque case contient une **chaîne** (`"_"` ou une séquence ANSI comme `"\033[1;31mX\033[0m"`), et l'affichage se fait avec `%s`.
- La victoire se vérifie en comptant les jetons identiques (`strcmp`) : vers le bas pour la verticale, et dans les deux sens pour l'horizontale et les diagonales, en restant dans les limites `0–5` × `0–6`.
- Quand 4 jetons sont alignés, les jetons de cette ligne sont remplacés par leur version **verte** et le plateau final est affiché.

---

## Limites connues

- Les noms des joueurs ne peuvent pas contenir d'espace. Dans la v1 et la v2, si le joueur 1 tape deux mots, le second devient le nom du joueur 2. La limite de 49 caractères n'est pas vérifiée : un nom plus long déborde du tampon.
- La v1 et la v2 sont gardées pour montrer l'évolution du projet. Leur détection des victoires n'est pas fiable :
  - **v1** : de fausses victoires verticales et diagonales sont possibles, car le plateau « déborde » d'une colonne à l'autre ;
  - **v2** : la vérification des diagonales lit en dehors du plateau.
- Dans la v1 et la v2, une saisie qui n'est pas un nombre rejoue la colonne précédente.
- **v3** : la mise en vert colore tous les jetons de même couleur sur la ligne gagnante, même ceux qui ne touchent pas l'alignement. Sur la diagonale montante, un jeton gagnant en colonne 7 reste non coloré.
- `Ctrl + D` (fin de saisie) fait tourner le programme en boucle infinie. Utilise `Ctrl + C` pour quitter.
- Il n'y a ni mode contre l'ordinateur ni option pour rejouer une partie : relance le programme pour une nouvelle partie.
