# ♟️ Chess

My own **chess** game, played in the terminal. It is written in **C** with **ncursesw** for display and keyboard input.

Every piece is a hand-drawn piece of Unicode art, 13 characters wide and 5 lines tall. The board is a green and beige checkerboard, the ranks and files are written in big box-drawing digits and letters, a cursor moves from square to square with the arrow keys, and the space bar selects a piece. An info panel on the right shows the `EPICHESS` title and the state of the game.

```
         =_=_=_=_=      _──╱╲_         ╭╮            ●         __╬__          ╭╮         _──╱╲_     =_=_=_=_=
  ╭─╮    []_$_$_$]    ╱╱$###$.╲       ╱$╱╲      ●_╱╱$$╲_●      ╲~~~╱         ╱$╱╲      ╱╱$###$.╲    []_$_$_$]
  ├─┤     │$###$│     ╲╲####╱╲╱       ╲$$╱       ╲╲$✦✦$╱       ││$$│         ╲$$╱      ╲╲####╱╲╱     │$###$│
  ╰─╯    ╭├#####│╮    ╱╱$##$‾╲      ╱╱$##$╲      ╱╱####╲      ╱╱####╲      ╱╱$##$╲     ╱╱$##$‾╲     ╭├#####│╮
        []$######$]  []$#####$]    {}$####$}    ()$####$)    {}$####$}    {}$####$}   []$#####$]   []$######$]
            ╭─╮     ┏    ╭─╮    ┓     ╭─╮          ╭─╮          ╭─╮          ╭─╮          ╭─╮          ╭─╮
  ╶─╮      ╭┼$┴╮        ╭┼$┴╮        ╭┼$┴╮        ╭┼$┴╮        ╭┼$┴╮        ╭┼$┴╮        ╭┼$┴╮        ╭┼$┴╮
    │      ││##│        ││##│        ││##│        ││##│        ││##│        ││##│        ││##│        ││##│
    ╵     ╱╱####╲      ╱╱####╲      ╱╱####╲      ╱╱####╲      ╱╱####╲      ╱╱####╲      ╱╱####╲      ╱╱####╲
         []$####$]  ┗ []$####$] ┛  []$####$]    []$####$]    []$####$]    []$####$]    []$####$]    []$####$]
                                               ⋮
         =_=_=_=_=      _──╱╲_         ╭╮            ●         __╬__          ╭╮         _──╱╲_     =_=_=_=_=
   ┐     []_ _ _ ]    ╱╱     .╲       ╱ ╱╲      ●_╱╱  ╲_●      ╲~~~╱         ╱ ╱╲      ╱╱     .╲    []_ _ _ ]
   │      │     │     ╲╲    ╱╲╱       ╲  ╱       ╲╲_✦✦_╱       ││  │         ╲  ╱      ╲╲    ╱╲╱     │     │
  ╶┴╴    ╭├_____│╮    ╱╱    ‾╲      ╱╱   ╲       ╱╱    ╲      ╱╱    ╲      ╱╱   ╲      ╱╱    ‾╲     ╭├_____│╮
        []________]  []_______]    {}______}    ()______)    {}______}    {}______}   []_______]   []________]
            ╭─╮          ┌─╮          ╭─╴          ┌─╮          ┌─╴          ┌─╴          ╭─╴          ╷ ╷
            ├─┤          ├─┤          │            │ │          ├─           ├─           │╶╮          ├─┤
            ╵ ╵          └─╯          ╰─╴          └─╯          └─╴          ╵            ╰─╯          ╵ ╵
```

<sub>Black pieces are filled with `$` and `#`, white pieces are hollow. The `┏ ┓ ┗ ┛` corners are the cursor (here on b7). In the terminal, the squares and the cursor are in color.</sub>

> 🚧 **Work in progress.** The board, the pieces, the cursor, piece selection and the info panel are done. Moving pieces and the rules of chess are next. See the [roadmap](#roadmap).

---

## Table of contents

- [Features](#features)
- [Roadmap](#roadmap)
- [Requirements and dependencies](#requirements-and-dependencies)
- [Build](#build)
- [Run](#run)
- [Controls](#controls)
- [Project structure](#project-structure)
- [How it works](#how-it-works)
- [Platform notes](#platform-notes)
- [Credits](#credits)

---

## Features

- ♜ **12 custom pieces**: a white and a black version of the pawn, knight, bishop, rook, queen and king, each drawn by hand in a 13 × 5 box.
- 🟩 **Colored checkerboard**: green and light beige squares, with custom RGB colors.
- 🔢 **Big coordinates**: ranks `1` to `8` on the left and files `A` to `H` below the board, drawn with Unicode box characters.
- 🎯 **Cursor**: four red corner marks around the current square, moved with the arrow keys and kept inside the board.
- ✋ **Selection**: `Space` on a piece highlights its square in a lighter green or beige. The highlight stays until you press `Space` again.
- 📋 **Info panel**: on the right of the board, the `EPICHESS` title, the cursor and selection coordinates, a move counter (always `0` until pieces can move), and the type and color of the piece under the cursor.
- 🅱️ **Bold pieces**: every piece is drawn in bold so it stands out from the squares.

---

## Roadmap

- [x] Board and starting position
- [x] Hand-drawn Unicode pieces
- [x] Colored squares
- [x] Rank and file labels
- [x] Cursor moved with the arrow keys
- [x] Select a piece
- [x] Info panel
- [ ] Only select your own pieces
- [ ] Move the selected piece
- [ ] Legal moves for each piece
- [ ] Turns (white, then black)
- [ ] Captures
- [ ] Check and checkmate
- [ ] Special moves: castling, en passant, promotion

---

## Requirements and dependencies

Developed and tested on **Linux** (Ubuntu, ARM64 virtual machine).

### Tools

| Dependency | Why it is needed | How to get it on Debian/Ubuntu |
|---|---|---|
| **C compiler** (`cc`) | Compiles the sources | `sudo apt install build-essential` |
| **make** | Runs the `Makefile` | Comes with `build-essential` |

### Libraries

| Library / header | Used in | Purpose |
|---|---|---|
| **ncursesw** (`<ncursesw/curses.h>`, linked with `-lncursesw`) | `chess.c`, `board/`, `tools/` | Terminal screen, keyboard input, colors, text (`initscr`, `getch`, `keypad`, `init_color`, `init_pair`, `attron`, `mvprintw`, `curs_set`…) |
| **ncurses wide-character API** (`mvaddwstr`, `mvaddnwstr`, enabled with `-D_XOPEN_SOURCE_EXTENDED`) | `board/board.c` | Draws the Unicode pieces, labels, title and cursor |
| `<locale.h>` (`setlocale`) | `chess.c` | Turns on UTF-8 so the Unicode characters display correctly |
| `<wchar.h>` (`wchar_t`, `wint_t`) | `all.h`, `design/pieces.c` | Wide-character strings for the drawings |
| `<string.h>` (`strcmp`) | `tools/user_infos.c` | Text of the info panel |

To install the ncursesw development files:

```bash
sudo apt install libncurses-dev
```

### Terminal

- A terminal with **UTF-8** and a font that has the box-drawing characters (`╭ ╮ ╰ ╯ ╱ ╲ ┏ ┓…`).
- **Custom colors** (`can_change_color()`): without them, the green and beige squares will not show up as intended.
- At least **168 columns × 43 lines**: 112 for the board, the rest for the info panel. Maximize the window, or zoom out with `Ctrl` `-` if something is cut off.

---

## Build

From the `chess/` folder:

```bash
make
```

This compiles every `.c` file listed in the `Makefile` with:

```
cc -std=c11 -D_XOPEN_SOURCE_EXTENDED -Wall -Wextra
```

It then links them against `-lncursesw` into the `chess` executable.

| Command | Effect |
|---|---|
| `make` / `make all` | Builds `chess` |
| `make clean` | Deletes the object files (`*.o`) |
| `make fclean` | `clean` and also deletes the `chess` executable |
| `make re` | `fclean`, then a full rebuild |

> If the linker says `file not recognized` about a `.o` file, it was built on another system (for example on macOS through a shared folder). Run `make re`.

---

## Run

```bash
./chess
```

The board and the info panel appear right away.

---

## Controls

| Key | Action |
|---|---|
| `↑` `↓` `←` `→` | Move the cursor from square to square |
| `Space` | Select the piece under the cursor, or unselect it |
| `Q` (capital) | Quit |

---

## Project structure

```
chess/
├── Makefile          # build rules (all, clean, fclean, re)
├── all.h             # enums, t_game and t_cell structures, prototypes, extern drawings
├── chess.c           # ncurses setup and game loop
├── board/
│   ├── board.c       # starting position, board display, cursor
│   ├── select.c      # piece selection with the space bar
│   └── move.c        # (empty for now: moving pieces)
├── design/
│   └── pieces.c      # every Unicode drawing: pieces, digits, letters, cursor corners
└── tools/
    ├── colors.c      # custom RGB colors and color pairs
    └── user_infos.c  # info panel and EPICHESS title
```

---

## How it works

1. **The game state** (`t_game`, set up by `game_init`): one structure holds the whole game:
   - `board`: an 8 × 8 array of `t_cell`, each with a `type` (`NONE`, `PAWN`, `KNIGHT`… `KING`) and a `color` (`C_WHITE` or `C_BLACK`);
   - `cursor` and `selected`: square positions (row and column from 0 to 7). `selected` is `(-1, -1)` when nothing is selected;
   - `turn`, `moves`, `castling`, `en_passant` and `status`, ready for the rules of chess.

   `init_pieces` fills the board with the starting position.
2. **The drawings** (`design/pieces.c`): each piece is a `const wchar_t *[5]`, i.e. 5 lines of 13 wide characters. The `drawings[color][type]` table gives the right drawing for any square, so the board itself only stores types and colors.
3. **Selection** (`selected`): when `Space` is pressed, it only updates `game->selected`. It selects the piece under the cursor, or clears the selection if that square is already selected or empty. It draws nothing.
4. **Display** (`board_display`): the selection is updated first. Then for each square, the 5 lines of its drawing are written in bold with `mvaddnwstr` at position `(row × 5 + line, 7 + column × 13)`. The color pair depends on the square (`(row + column)` even or odd) and on whether it is selected: pairs `1`/`2` for normal squares, `10`/`11` for the selected one. The rank digits are drawn in the left margin, the file letters below the board and the title on the right.
5. **Cursor** (`move_board`): the arrow keys (`KEY_LEFT`, `KEY_RIGHT`…) move the cursor without leaving the board. Only the four corner characters are drawn, in red, so the piece underneath stays visible.
6. **Info panel** (`user_infos`): written with `mvprintw` from column 123: cursor and selection coordinates, move counter, and the piece under the cursor.
7. **Game loop** (`main`): draw once, then read a key, clear the screen, redraw everything, refresh, and repeat until `Q` is pressed.

---

## Platform notes

- **Linux:** works (tested on Ubuntu, ARM64).
- **macOS:** not tested yet. ncurses from Homebrew (`brew install ncurses`) should provide the wide-character API, but the `Makefile` will probably need its include and library paths (`brew --prefix ncurses`), and the `<ncursesw/curses.h>` include path may differ.
- **Windows:** not supported, because of ncurses. It might work under WSL with the Linux steps above.

---

## Credits

Game by **Natsuka**

Have fun! ♟️



## Bugs trouvés

2 à 4. Lectures en dehors du plateau (aucun effet visible, mais comportement indéfini en C)
Elles ont été confirmées avec AddressSanitizer :

Quand rien n'est sélectionné, board[-1][-1] est lu à chaque affichage : display_pawn.c:8 et :37. Le tableau est lu avant le test row < 0.
Après chaque coup joué, en_passant() est appelée alors que selected vaut déjà -1 : move_pawn.c:78. La lecture a lieu avant le return de la ligne 80.
Quand on clique la dernière rangée, move_pawn_forward lit board[8] pour un blanc, ou board[-1] pour un noir : move_pawn.c:8. La case du milieu est lue avant de vérifier que le curseur est deux cases devant.
5. N'importe quelle pièce se déplace comme un pion et devient un pion (problème à venir)
move_pieces.c:8 appelle move_pawn sans vérifier le type de la pièce sélectionnée. Avec seulement des pions, ça ne se voit pas. Mais avec le plateau complet, un roi sélectionné qui avance d'une case devient un pion.

7. Cliquer ailleurs ne désélectionne pas
select.c:15 contient le commentaire, mais pas le code.
