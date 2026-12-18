# ♟️ Chess

My own **chess** game, played in the terminal. It is written in **C** with **ncursesw** for display and keyboard input.

Every piece is a hand-drawn piece of Unicode art, 13 characters wide and 5 lines tall. The board is a green and beige checkerboard, the ranks and files are written in big box-drawing digits and letters, and a cursor moves from square to square with the arrow keys.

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

> 🚧 **Work in progress.** The board, the pieces and the cursor are done. Moving pieces and the rules of chess are next. See the [roadmap](#roadmap).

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
- 🎯 **Cursor**: four corner marks around the selected square, moved with the arrow keys and kept inside the board.

---

## Roadmap

- [x] Board and starting position
- [x] Hand-drawn Unicode pieces
- [x] Colored squares
- [x] Rank and file labels
- [x] Cursor moved with the arrow keys
- [ ] Select a piece and move it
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
| **ncursesw** (`<ncursesw/curses.h>`, linked with `-lncursesw`) | `chess.c`, `board/board.c`, `tools/colors.c` | Terminal screen, keyboard input, colors (`initscr`, `getch`, `keypad`, `init_color`, `init_pair`, `attron`, `curs_set`…) |
| **ncurses wide-character API** (`mvaddwstr`, `mvaddnwstr`, enabled with `-D_XOPEN_SOURCE_EXTENDED`) | `board/board.c` | Draws the Unicode pieces, labels and cursor |
| `<locale.h>` (`setlocale`) | `chess.c` | Turns on UTF-8 so the Unicode characters display correctly |
| `<wchar.h>` (`wchar_t`, `wint_t`) | `all.h`, `design/pieces.c` | Wide-character strings for the drawings |
| `<stdlib.h>` (`malloc`) | `board/board.c` | Memory for the 8 × 8 board |

To install the ncursesw development files:

```bash
sudo apt install libncurses-dev
```

### Terminal

- A terminal with **UTF-8** and a font that has the box-drawing characters (`╭ ╮ ╰ ╯ ╱ ╲ ┏ ┓…`).
- **Custom colors** (`can_change_color()`): without them, the green and beige squares will not show up as intended.
- At least **112 columns × 43 lines**. Maximize the window, or zoom out with `Ctrl` `-` if the board is cut off.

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

> The board appears after the **first key press**. Press any arrow key to start.

---

## Controls

| Key | Action |
|---|---|
| `↑` `↓` `←` `→` | Move the cursor from square to square |
| `q` | Quit |

---

## Project structure

```
chess/
├── Makefile          # build rules (all, clean, fclean, re)
├── all.h             # t_board structure, prototypes and extern declarations of the drawings
├── chess.c           # ncurses setup and game loop
├── board/
│   └── board.c       # board creation, starting position, board display, cursor
├── design/
│   └── pieces.c      # every Unicode drawing: pieces, digits, letters, cursor corners
└── tools/
    ├── colors.c      # custom RGB colors and color pairs
    └── pieces.c      # (empty for now)
```

---

## How it works

1. **The board** (`board_creation`): an 8 × 8 array of `t_board` squares is allocated. Each square stores:
   - `piece`: a pointer to the drawing to show (`W_KING`, `B_PAWN`, `EMPTY`…);
   - `color`: `0` for white, `1` for black;
   - `is_free`: whether the square is empty.

   `init_pieces` then sets up the starting position.
2. **The drawings** (`design/pieces.c`): each piece is a `const wchar_t *[5]`, i.e. 5 lines of 13 wide characters. They are constant: moving a piece will only change which drawing a square points to.
3. **Display** (`board_display`): for each square, the 5 lines of its drawing are written with `mvaddnwstr` at position `(row × 5 + line, 7 + column × 13)`. The color pair depends on the square (`(row + column)` even or odd) and on the piece color. The rank digits are drawn in the left margin and the file letters below the board.
4. **Cursor** (`move_board`): the selected square is stored as a column and a row from 0 to 7. The arrow keys (`KEY_LEFT`, `KEY_RIGHT`…) change it without leaving the board, and only the four corner characters are drawn, so the piece underneath stays visible.
5. **Game loop** (`main`): read a key, clear the screen, redraw the board and the cursor, refresh, and repeat until `q` is pressed.

---

## Platform notes

- **Linux:** works (tested on Ubuntu, ARM64).
- **macOS:** not tested yet. ncurses from Homebrew (`brew install ncurses`) should provide the wide-character API, but the `Makefile` will probably need its include and library paths (`brew --prefix ncurses`), and the `<ncursesw/curses.h>` include path may differ.
- **Windows:** not supported, because of ncurses. It might work under WSL with the Linux steps above.

---

## Credits

Game by **Natsuka**

Have fun! ♟️
