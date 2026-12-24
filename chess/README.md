# ♟️ Chess

My own **chess** game, played in the terminal. It is written in **C** with **ncursesw** for display and keyboard input.

Every piece is a hand-drawn piece of Unicode art, 13 characters wide and 5 lines tall. The board is a green and beige checkerboard, the ranks and files are written in big box-drawing digits and letters, a cursor moves from square to square with the arrow keys, and the space bar selects a piece and plays it. When a piece is selected, the squares it can reach are marked with a `●` and the squares of the enemy pieces it can take turn a darker, brownish shade. An info panel on the right shows the `EPICHESS` title and the state of the game.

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

> 🚧 **Work in progress.** Every piece can move and capture: pawns (with the two-step move, en passant and promotion), knights, bishops, rooks, queens and kings. White and black take turns. Castling, check and checkmate come next: for now, the game goes on until you quit. See the [roadmap](#roadmap) and the [known issues](#known-issues).

---

## Table of contents

- [Features](#features)
- [Roadmap](#roadmap)
- [Known issues](#known-issues)
- [Requirements and dependencies](#requirements-and-dependencies)
- [Build](#build)
- [Run](#run)
- [Controls](#controls)
- [Design your own pieces](#design-your-own-pieces)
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
- ✋ **Selection**: `Space` on one of your pieces highlights its square in a lighter green or beige. You can only select the pieces of the side to move. `Space` on the same square, or on a square the piece cannot reach, unselects it.
- 🔵 **Move markers**: a selected piece shows a `●` in the middle of every empty square it can go to, in a darker shade of the square's color.
- 🟫 **Capture tint**: the square of every enemy piece the selected piece can take gets a darker, brownish background (olive on green squares, tan on beige ones). The piece drawing stays untouched.
- ♟️ **Pawns**: one step forward, two steps from the starting row, diagonal captures, en passant (only on the move right after the enemy's two-step move), and promotion.
- 👑 **Promotion menu**: a pawn reaching the last row opens a menu with the queen, rook, bishop and knight. Choose with `←` `→` and confirm with `Space`.
- ♞ **Knights**: jump in an L shape, over the other pieces.
- ♝ **Bishops**: move any number of squares diagonally.
- ♜ **Rooks**: move any number of squares up, down, left or right.
- ♛ **Queens**: move like a rook or a bishop.
- ♚ **Kings**: move one square in any of the 8 directions.

  Bishops, rooks and queens stop at the first piece on their way and can take it if it is an enemy.
- 🔁 **Turns**: white moves first, then each side plays in turn.
- 📋 **Info panel**: on the right of the board: the cursor and selection coordinates, the type and color of the piece under the cursor, the move counter and whose turn it is. Two bands above and below are kept for the future timers. The `EPICHESS` title sits above the board.
- 📐 **Terminal size check**: if the terminal is smaller than 181 columns × 46 lines at launch, the game shows the current and the needed size and waits. Enlarge the window (or zoom out) and the board appears; `Q` quits.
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
- [x] Only select your own pieces
- [x] Move the selected piece
- [x] Turns (white, then black)
- [x] Captures
- [x] Move markers (`●`) and capture tint
- [x] Pawn: one and two steps, captures
- [x] En passant
- [x] Promotion, with a choice menu
- [x] Rook
- [x] Bishop
- [x] Knight
- [x] Queen
- [x] King (one square in every direction)
- [x] Terminal size check at launch
- [ ] Castling
- [ ] Check and checkmate
- [ ] Timers (place kept in the info panel)
- [ ] Move list in the info panel

---

## Known issues

Found by a test campaign of 100 automated games (about 10,000 moves) played on the real game code:

- 👑 **King to a8**: a king that moves to the top-left corner (a8) from a7 or b8 can have its move applied twice. The king may change color, the same side plays again, and the game can crash. Cause: in `move_king`, the direction checks keep running after the move is played, once `selected` is already `(-1, -1)`.
- 🏰 **Castling** is not implemented yet: the king can only move one square.
- 🧹 **Rook and queen moves** read outside the board right after a move (no visible effect, found with AddressSanitizer). Same cause as the king: the loops keep using `selected` after it is reset.

Everything else worked in those 100 games: every capture, the two-step move, en passant (63 times), promotion to all four pieces, turns and move counter. All 1,097 illegal moves tried were refused.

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
| **ncursesw** (`<ncursesw/curses.h>`, linked with `-lncursesw`) | `chess.c`, `board/`, `display/`, `move/`, `tools/` | Terminal screen, keyboard input, colors, text (`initscr`, `getch`, `keypad`, `init_color`, `init_pair`, `attron`, `mvprintw`, `curs_set`…) |
| **ncurses wide-character API** (`mvaddwstr`, `mvaddnwstr`, enabled with `-D_XOPEN_SOURCE_EXTENDED`) | `display/`, `move/move_cursor.c`, `move/move_pawn.c` | Draws the Unicode pieces, labels, title, cursor, move markers and promotion menu |
| `<locale.h>` (`setlocale`) | `chess.c` | Turns on UTF-8 so the Unicode characters display correctly |
| `<wchar.h>` (`wchar_t`, `wint_t`) | `all.h`, `design/pieces.c` | Wide-character strings for the drawings |
| `<string.h>` (`strcmp`) | `display/display_infos.c` | Text of the info panel |

To install the ncursesw development files:

```bash
sudo apt install libncurses-dev
```

### Terminal

- A terminal with **UTF-8** and a font that has the box-drawing characters (`╭ ╮ ╰ ╯ ╱ ╲ ┏ ┓…`).
- **Custom colors** (`can_change_color()`): without them, the green and beige squares will not show up as intended.
- At least **181 columns × 46 lines**: 118 columns for the board and its labels, the rest for the info panel and the promotion menu. The game checks it at launch and asks you to enlarge the window if it is too small: maximize it, or zoom out with `Ctrl` `-` (`Cmd` `-` on macOS). Terminals like iTerm2 with a small font give more room.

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

On **macOS**, with ncurses from Homebrew, give `make` the include and library paths:

```bash
make CFLAGS="-std=c11 -D_XOPEN_SOURCE_EXTENDED -Wall -Wextra -I/opt/homebrew/opt/ncurses/include" \
     LDLIBS="-L/opt/homebrew/opt/ncurses/lib -lncursesw"
```

| Command | Effect |
|---|---|
| `make` / `make all` | Builds `chess` |
| `make clean` | Deletes the object files (`*.o`) |
| `make fclean` | `clean` and also deletes the `chess` executable |
| `make re` | `fclean`, then a full rebuild |

> If the linker says `file not recognized` about a `.o` file, it was built on another system (for example on macOS through a shared folder). Run `make re`.
>
> Every `.c` file must be listed in `SRC` in the `Makefile`. If you add or rename one and forget it there, the linker stops with `undefined reference` (or `Undefined symbols` on macOS).

---

## Run

```bash
./chess
```

The board and the info panel appear right away. If the terminal is too small, a message shows its current size and the size needed; enlarge the window and the board appears, or press `Q` to quit.

> If the terminal looks broken after the game exits (each line shifted to the right, typed text not shown), the game was stopped without restoring the terminal. Type `reset` and press `Enter`.

---

## Controls

| Key | Action |
|---|---|
| `↑` `↓` `←` `→` | Move the cursor from square to square |
| `Space` on one of your pieces | Select it (its moves are marked) |
| `Space` on a marked square | Play the move |
| `Space` on the selected square or elsewhere | Unselect |
| `←` `→` (promotion menu) | Choose the new piece |
| `Space` (promotion menu) | Confirm the choice |
| `Q` (capital) | Quit, also from the promotion menu and the "screen too small" message |

---

## Design your own pieces

Don't like my pieces? **Draw your own!** 🎨 Every drawing lives in [`design/pieces.c`](design/pieces.c): change it, run `make`, and your pieces are on the board.

Each piece has a white and a black version (`W_PAWN` / `B_PAWN`, `W_KNIGHT` / `B_KNIGHT`… `W_KING` / `B_KING`). A drawing is 5 strings of 13 characters, one per line of the square:

```c
const wchar_t *W_KNIGHT[5] = {
    L"    _──╱╲_   ",
    L"  ╱╱     .╲  ",
    L"  ╲╲    ╱╲╱  ",
    L"  ╱╱    ‾╲   ",
    L" []_______]  ",
};
```

A few rules so your drawing fits in its square:

- **Exactly 5 lines of exactly 13 characters.** Pad with spaces. Only the first 13 characters of a line are drawn, and a shorter line leaves a hole in the square's color.
- **Keep the `L` before each string**: the drawings are wide-character strings (`wchar_t`).
- **Use characters that take one column**: letters, digits, symbols and box-drawing characters (`─ │ ╭ ╮ ╱ ╲ ┏ ┓`…) are safe. Emoji, CJK characters and some shapes (`◤ ▛ ◆`…) can be drawn two columns wide or with another font, and spill onto the next square.
- **Keep the four corners light.** The cursor (`┏ ┓ ┗ ┛`) is drawn on the corners of the square, and the move marker `●` in the middle of line 3, column 7, on empty squares. Captures only change the background color, so they never hide your drawing.
- **Make the two colors easy to tell apart.** Every piece is printed in the same black ink, so in my set the black pieces are filled with `$` and `#` and the white ones are left hollow.

You can also restyle the rest of the board in the same file: the move marker (`CIRCLE`), the cursor corners (`CURSOR`), the rank digits (`DIGITS`), the file letters (`LETTERS`) and the `EPICHESS` title (`TITLE`). The square, marker and capture-tint colors are in [`tools/colors.c`](tools/colors.c).

---

## Project structure

```
chess/
├── Makefile          # build rules (all, clean, fclean, re)
├── all.h             # enums, t_game and t_cell structures, prototypes, extern drawings
├── chess.c           # ncurses setup, terminal size check and game loop
├── board/
│   └── board.c            # starting position (game_init)
├── design/
│   └── pieces.c           # every Unicode drawing: pieces, digits, letters, title, cursor and ● marker
├── display/
│   ├── display_all.c      # board_display (one frame) and the board itself
│   ├── display_infos.c    # info panel, timer bands, EPICHESS title, labels
│   ├── display_pawn.c     # pawn markers and capture tint (en passant included)
│   ├── display_knight.c   # knight markers and capture tint
│   ├── display_bishop.c   # bishop markers and capture tint
│   ├── display_rook.c     # rook markers and capture tint
│   ├── display_queen.c    # queen markers and capture tint
│   └── display_king.c     # king markers and capture tint
├── move/
│   ├── move_cursor.c      # cursor on the board and in the promotion menu
│   ├── move_pieces.c      # move_all_pieces: tries each piece's move, unselects
│   ├── move_pawn.c        # pawn moves, captures, en passant, promotion
│   ├── move_knight.c      # knight moves and captures
│   ├── move_bishop.c      # bishop moves and captures
│   ├── move_rook.c        # rook moves and captures
│   ├── move_queen.c       # queen moves and captures
│   └── move_king.c        # king moves and captures
└── tools/
    ├── colors.c           # custom RGB colors and color pairs
    └── select.c           # piece selection with the space bar
```

---

## How it works

1. **The game state** (`t_game`, set up by `game_init`): one structure holds the whole game:
   - `board`: an 8 × 8 array of `t_cell`, each with a `type` (`NONE`, `PAWN`, `KNIGHT`… `KING`) and a `color` (`C_WHITE` or `C_BLACK`);
   - `cursor` and `selected`: square positions (row and column from 0 to 7). `selected` is `(-1, -1)` when nothing is selected;
   - `turn` (whose turn it is), `moves` (move counter), `en_passant` (the pawn that just made a two-step move, or `(-1, -1)`), `status` (`QUIT` ends the game) and `castling`, kept for later (not used yet).

   `init_pieces` fills the board with the starting position. Row 0 is black's back rank, at the top of the screen.
2. **The drawings** (`design/pieces.c`): each piece is a `const wchar_t *[5]`, i.e. 5 lines of 13 wide characters. The `drawings[color][type]` table gives the right drawing for any square, so the board itself only stores types and colors.
3. **One frame** (`board_display`), called after every key press, in this order:
   1. `selected`: on `Space`, selects the piece under the cursor if it belongs to the side to move, or unselects the square if it was already selected;
   2. `move_all_pieces`: on `Space`, tries `move_pawn`, `move_rook`, `move_bishop`, `move_queen`, `move_knight` and `move_king`. Each one returns at once if the selected piece is not its type. If the cursor is on a square the piece can reach, the move is played: the piece is moved, the selection is cleared, `en_passant` is updated, the turn changes and `moves` goes up. If no move was played and the cursor is not on the selected piece, the selection is cleared;
   3. the labels, title and info panel background, then every square: the 5 lines of its drawing in bold at `(3 + row × 5 + line, 7 + column × 13)` (the board starts 3 lines down, under the title), with color pair `1`/`2` (green/beige) or `10`/`11` for the selected square;
   4. the move markers of the selected piece (`display_pawn_info`, `display_rook_info`, `display_bishop_info`, `display_queen_info`, `display_knight_info`, `display_king_info`): `●` in the middle of each reachable empty square, in pair `12`/`13` so the marker matches the square's color. Each enemy piece it can take gets its whole square re-colored with `mvchgat`, in pair `16` (olive, green squares) or `17` (tan, beige squares): only the background changes, the drawing stays;
   5. the cursor (`move_cursor`): the arrow keys move it without leaving the board, and only its four red corners are drawn so the piece underneath stays visible;
   6. the info panel text (`game_infos`), then `refresh`.
4. **Sliding pieces** (bishop, rook, queen) look along their directions one square at a time and stop at the first piece. **Knights and kings** check a fixed list of 8 squares. The same idea is used to draw the markers and to check the move.
5. **Promotion** (`promotion`): when a pawn reaches the last row, a small loop of its own shows the four pieces and a cursor. `←` `→` choose, `Space` confirms and replaces the pawn. `Q` sets `status` to `QUIT`.
6. **Game loop** (`main`): first measure the terminal with `getmaxyx`; while it is too small, show a message and wait (resizing the window wakes `getch` up with `KEY_RESIZE`, and the size is measured again). Then draw once, then read a key, clear the screen, draw a frame, and repeat until `Q` is pressed or `status` is `QUIT`. `endwin` then restores the terminal.

---

## Platform notes

- **Linux:** works (tested on Ubuntu, ARM64).
- **macOS:** works with ncurses from Homebrew (`brew install ncurses`), built with the include and library paths shown in [Build](#build).
- **Windows:** not supported, because of ncurses. It might work under WSL with the Linux steps above.

---

## Credits

Game by **Natsuka**

Have fun! ♟️
