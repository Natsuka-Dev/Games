# 💣 Minesweeper

My own version of **Minesweeper**, played in the terminal. It is written in **C** with **ncurses** for display and keyboard input.

The map is drawn with Unicode box characters, each number has its own color, and the board can be anywhere from `9×9` to `100×100` with 5% to 40% mines.

```
┌───────────────────┐
│ 1 * . . . . . . . │
│ 1 1 2 . . . . . . │
│     1 . . . . . . │
│     1 2 . . . . . │
│       1 . . . . . │
│       1 . . . . . │
│ 1 1 1 2 . . . . . │
│ . . . . . . . . . │
│ . . . . . . . . . │
└───────────────────┘
```

---

## Table of contents

- [Requirements and dependencies](#requirements-and-dependencies)
- [Build](#build)
- [Run](#run)
- [Controls](#controls)
- [Rules and symbols](#rules-and-symbols)
- [Custom maps](#custom-maps)
- [Project structure](#project-structure)
- [How it works](#how-it-works)
- [Platform notes](#platform-notes)
- [Credits](#credits)

---

## Requirements and dependencies

Built and tested on **macOS on Apple Silicon** (MacBook M5, macOS 27, Apple clang 21).

### Tools

| Dependency | Why it is needed | How to get it on macOS |
|---|---|---|
| **C compiler** (`cc`, i.e. Apple clang) | Compiles the sources | `xcode-select --install` |
| **make** | Runs the `Makefile` | Comes with the Xcode Command Line Tools |

### Libraries

| Library / header | Used in | Purpose |
|---|---|---|
| **ncurses** (`<ncurses.h>`, `<curses.h>`, linked with `-lncurses`) | `main.c`, `map/map_colors.c`, `map/map_cursor.c`, `map/map_display.c` | Terminal screen, keyboard input, colors (`newterm`, `getch`, `printw`, `init_color`, `init_pair`, `attron`, `addwstr`, `napms`…) |
| **ncurses wide-character API** (`addwstr`, enabled with `-D_XOPEN_SOURCE_EXTENDED`) | `map/map_display.c` | Draws the Unicode borders `┌ ─ ┐ │ └ ┘` |
| `<locale.h>` (`setlocale`) | `map/map_display.c` | Turns on UTF-8 so the borders display correctly |
| `<stdlib.h>` (`malloc`, `free`) | `main.c`, `tools/` | Memory for the map |
| `<fcntl.h>`, `<unistd.h>` (`open`, `read`, `close`) | `tools/randint.c` | Reads random bytes from `/dev/random` |
| `<unistd.h>` (`write`) | `map/map_check.c` | Prints the argument error messages |
| `/dev/random` | `tools/randint.c` | Source of randomness for placing mines (no `rand()` or `srand()`) |

ncurses comes with the macOS SDK, so you do **not** need to install anything with Homebrew.

### Terminal

- **UTF-8** locale (the default on macOS), so the box characters are drawn properly.
- **Color support.** The game defines its own RGB colors with `init_color`. They look best in iTerm2. Other terminals may show approximate colors.
- A window that is **large enough** for the map. A map `L` cells long needs about `2 × L + 3` columns, and a map `W` cells wide needs about `W + 4` rows. The biggest map (`100 × 100`) needs about **203 columns × 104 rows**, so zoom out (`⌘ -`) for large maps.

---

## Build

From the `minesweeper/` folder:

```bash
make
```

This compiles every file in `map/` and `tools/` plus `main.c` with:

```
cc -Wall -Wextra -Werror -D_XOPEN_SOURCE_EXTENDED -g
```

It then links them against `-lncurses` into the `minesweeper` executable.

| Command | Effect |
|---|---|
| `make` / `make all` | Builds `minesweeper` |
| `make clean` | Deletes the object files (`*.o`) |
| `make fclean` | `clean` and also deletes the `minesweeper` executable |
| `make re` | `fclean`, then a full rebuild |

---

## Run

```bash
./minesweeper            # default map: 9 × 9 with 13 % mines (10 mines)
./minesweeper 20 15 20   # custom map: length 20, width 15, 20 % mines (60 mines)
```

A welcome screen with the controls and credits appears first. Press an **arrow key** to start.

> The first key you press is also applied to the board. Pressing `Space` on the welcome screen reveals the top-left cell, which could be a mine.

---

## Controls

| Key | Action |
|---|---|
| `↑` `↓` `←` `→` | Move the cursor across the map |
| `Space` | Reveal the cell under the cursor (does nothing on a flagged cell) |
| `f` | Put a flag on the cell, or remove it |
| `Q` (capital) | Quit (then press any key to close) |

> **Note:** the arrow keys are read as the terminal escape sequences `ESC [ A/B/C/D`. As a result, the capital letters `A` (up), `B` (down), `C` (right) and `D` (left) also move the cursor. Quitting needs a **capital** `Q`.

---

## Rules and symbols

| Symbol | Meaning |
|---|---|
| `.` | Hidden cell |
| `*` | Flag (during the game), or mine (when the game ends) |
| `1`–`8` | Number of mines in the 8 surrounding cells. Each number has its own color: 1 blue, 2 green, 3 red, 4 purple, 5 brown, 6 cyan, 7 black, 8 grey |
| *(blank)* | Revealed cell with no mine around it |
| Highlighted cell | Your cursor |

- Revealing a cell with **no neighbouring mine** automatically opens the whole empty area around it, together with its numbered border. Flags inside that area are removed.
- Revealing a **mine** ends the game. All mines are shown, the mine you clicked is highlighted in **red**, and wrong flags appear as a red `*`. Then *"Sorry but you failed!"* is printed.
- You **win** when every cell is revealed or flagged **and** the number of flags equals the number of mines. *"Congratulations! you managed to do a L x W minesweeper!"* is printed.
- When the game ends, press any key to exit.

---

## Custom maps

```bash
./minesweeper A B C
```

| Argument | Meaning | Allowed values |
|---|---|---|
| `A` | Length (number of **columns**) | `9` to `100` (included) |
| `B` | Width (number of **rows**) | `9` to `100` (included) |
| `C` | Percentage of mines | `5` to `40` (included) |

- Give **no arguments** (default map) or **exactly three**. Any other number of arguments prints an error and exits.
- The number of mines is `A × B × C / 100`, rounded down. For example, `20 × 15 × 20 % = 60 mines`.
- A value outside its range prints an error explaining the limit, and the game does not start.

---

## Project structure

```
minesweeper/
├── Makefile                  # build rules (all, clean, fclean, re)
├── all.h                     # t_elem / t_map structures and all prototypes
├── main.c                    # ncurses setup, game loop, win/lose messages
├── map/
│   ├── map_check.c           # argument checks (arg_check) and win condition (done)
│   ├── map_colors.c          # custom RGB colors and color pairs, colored cell printing
│   ├── map_cursor.c          # keyboard handling: move, reveal, flag
│   ├── map_display.c         # draws the board with its Unicode frame
│   └── map_partial_display.c # recursive flood-fill of empty areas
└── tools/
    ├── atoi.c                # my_atoi: string to int for the arguments
    ├── bombs_creation.c      # places the mines at random
    ├── cells_creation.c      # allocates and initialises the cells
    ├── digits_creation.c     # counts neighbouring mines for each cell
    ├── free_all.c            # frees the map
    └── randint.c             # random index taken from /dev/random
```

---

## How it works

1. **Arguments** (`arg_check`): the map size and mine percentage are read and checked, or the defaults (9 × 9, 13 %) are used.
2. **Map generation**:
   - `cells_creation` allocates `length × width` cells. Each cell has a visible value `val` (starts as `.`) and a hidden value `hidden_val` (starts as `0`).
   - `bombs_creation` places mines (`*`) on random cells chosen with `/dev/random`, never twice on the same cell.
   - `digits_creation` adds 1 to the hidden value of the 8 neighbours of each mine, with the map edges taken into account.
3. **Game loop** (`main`): read a key, update the state (`map_cursor`), redraw (`map_display`), wait 25 ms, and repeat until you win, lose or quit.
4. **Flood fill** (`map_partial_display`): revealing a `0` marks it blank, then recursively reveals its 4 sides and 4 corners.
5. **Cleanup**: `endwin()` and `delscreen()` restore the terminal, and `free_all()` frees all memory. The game was checked for memory leaks with Valgrind.

---

## Platform notes

- **macOS:** works as it is (tested).
- **Linux:** not supported for now. The wide-character function `addwstr` lives in the separate **ncursesw** library on most distributions. Possible fix (untested): install the dev package (`sudo apt install libncurses-dev` on Debian/Ubuntu) and link with `-lncursesw` instead of `-lncurses` in the `Makefile`.
- **Windows:** not supported, because of ncurses and `/dev/random`. It might work under WSL with the Linux steps above.

---

## Credits

Game credits: **Natsuka** & **Tsuna**

Hope you enjoy it! 💣
