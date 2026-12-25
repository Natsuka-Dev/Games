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

> 🚧 **Work in progress.** Every piece can move and capture: pawns (with the two-step move, en passant and promotion), knights, bishops, rooks, queens and kings, and castling works on both sides. White and black take turns. The game detects check, and every piece except the pawn only plays legal moves: no move that leaves its own king attacked, and a pinned piece stays on its line. Two steps are left before the game is fully playable: the same rules for the pawn, then checkmate. For now, the game goes on until you quit. See the [roadmap](#roadmap) and the [known issues](#known-issues).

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
- ♚ **Kings**: move one square in any of the 8 directions, but never onto a square attacked by an enemy piece, next to the enemy king, or onto a protected enemy piece.
- ⚠️ **Check**: after every move, the game looks at the king of the side to move. If any enemy piece attacks it (pawn, knight, bishop, rook, queen), the info panel shows `CHECK` instead of `ONGOING`.
- 🛡️ **Legal moves only**: knights, bishops, rooks, queens and kings can never play a move that leaves their own king attacked. While in check, they can only block the attack, take the attacking piece or move the king to safety, and a pinned piece can only move along the line of the attack. Their `●` markers and capture tint only show these moves. Pawns do not follow this rule yet.
- 🏰 **Castling**: select the king and play it two squares toward a rook (`c` or `g` file); the rook jumps to the other side of the king. Castling is refused while the king is in check, or if a square it crosses or lands on is attacked. When castling is allowed, the two squares are marked with `●`. The right to castle is lost on one side when that rook moves or is taken, and on both sides when the king moves or castles.

  Bishops, rooks and queens stop at the first piece on their way and can take it if it is an enemy.
- 🔁 **Turns**: white moves first, then each side plays in turn.
- 📋 **Info panel**: on the right of the board: the cursor and selection coordinates, the type and color of the piece under the cursor, the move counter, whose turn it is, the game status (`ONGOING` or `CHECK`), and the four castling rights (`1` = still allowed, `0` = lost). Two bands above and below are kept for the future timers. The `EPICHESS` title sits above the board.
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
- [x] Castling (short and long, rights lost when the king or a rook moves)
- [x] Check detection (`CHECK` in the info panel)
- [x] King: no move onto an attacked square or next to the enemy king
- [x] Castling: not out of, through or into check
- [x] Only legal moves (out of check, pinned pieces) for the knight, bishop, rook, queen and king
- [ ] Only legal moves for the pawn
- [ ] Checkmate and stalemate
- [ ] Timers (place kept in the info panel)
- [ ] Move list in the info panel

---

## Known issues

- ♟️ **Pawns still ignore check**: while in check, a pawn can play a move that does not stop it, and a pinned pawn can leave its line and expose its king. The king can then be taken, and the game goes on without it.
- 🏁 **No end of game yet**: `CHECKMATE` is shown in the info panel, but no move sets it yet.

A test campaign of 100 automated games (about 10,000 moves) on the real game code found two bugs that are now fixed: a king moving to a8 could have its move applied twice, and rook and queen moves read outside the board right after a move. Everything else worked in those games: every capture, the two-step move, en passant, promotion to all four pieces, turns and move counter, and all 1,097 illegal moves tried were refused. Castling was added after that campaign, so it was not part of it.

A second campaign of 50 games, 5 of them played live on the real executable, tested check and castling. It found five bugs, all fixed since: selecting a rook while in check could crash or freeze the game, horizontal rook moves in check were judged on the wrong square, a pinned rook could leave its line, castling could leave the king or the rook with the wrong color, and queen moves read outside the board. It also showed that the king could step back along the line of the attack, and that the castling path is now checked in the move itself: both are fixed.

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
│   └── display_king.c     # king markers, capture tint and castling markers
├── move/
│   ├── move_cursor.c      # cursor on the board and in the promotion menu
│   ├── move_pieces.c      # move_all_pieces: tries each piece's move, unselects
│   ├── move_pawn.c        # pawn moves, captures, en passant, promotion
│   ├── move_knight.c      # knight moves and captures
│   ├── move_bishop.c      # bishop moves and captures
│   ├── move_rook.c        # rook moves and captures, cancel_castling (castling rights)
│   ├── move_queen.c       # queen moves and captures
│   └── move_king.c        # king moves, captures and castling
└── tools/
    ├── colors.c           # custom RGB colors and color pairs
    ├── is_check.c         # king_pos and is_check: is a square attacked?
    └── select.c           # piece selection with the space bar
```

---

## How it works

1. **The game state** (`t_game`, set up by `game_init`): one structure holds the whole game:
   - `board`: an 8 × 8 array of `t_cell`, each with a `type` (`NONE`, `PAWN`, `KNIGHT`… `KING`) and a `color` (`C_WHITE` or `C_BLACK`);
   - `cursor` and `selected`: square positions (row and column from 0 to 7). `selected` is `(-1, -1)` when nothing is selected;
   - `turn` (whose turn it is), `moves` (move counter), `en_passant` (the pawn that just made a two-step move, or `(-1, -1)`), `status` (`QUIT` ends the game) and `castling`, the four castling rights (white/black, short/long), all `true` at the start.

   `init_pieces` fills the board with the starting position. Row 0 is black's back rank, at the top of the screen.
2. **The drawings** (`design/pieces.c`): each piece is a `const wchar_t *[5]`, i.e. 5 lines of 13 wide characters. The `drawings[color][type]` table gives the right drawing for any square, so the board itself only stores types and colors.
3. **One frame** (`board_display`), called after every key press, in this order:
   1. `selected`: on `Space`, selects the piece under the cursor if it belongs to the side to move, or unselects the square if it was already selected;
   2. `move_all_pieces`: on `Space`, tries `move_pawn`, `move_rook`, `move_bishop`, `move_queen`, `move_knight` and `move_king`. Each one returns at once if the selected piece is not its type. If the cursor is on a square the piece can reach, the move is played: the piece is moved, the selection is cleared, `en_passant` is updated, the turn changes and `moves` goes up. If no move was played and the cursor is not on the selected piece, the selection is cleared;
   3. every square (`display_pieces`): the 5 lines of its drawing in bold at `(3 + row × 5 + line, 7 + column × 13)` (the board starts 3 lines down, under the title), with color pair `1`/`2` (green/beige) or `10`/`11` for the selected square;
   4. the move markers of the selected piece (`display_pawn_info`, `display_rook_info`, `display_bishop_info`, `display_queen_info`, `display_knight_info`, `display_king_info`): `●` in the middle of each reachable empty square, in pair `12`/`13` so the marker matches the square's color. Each enemy piece it can take gets its whole square re-colored with `mvchgat`, in pair `16` (olive, green squares) or `17` (tan, beige squares): only the background changes, the drawing stays. For a king that can still castle, the squares on its way are marked too;
   5. the cursor (`move_cursor`): the arrow keys move it without leaving the board, and only its four red corners are drawn so the piece underneath stays visible;
   6. `is_check` for the side to move, which sets `status`;
   7. `display_menu`: the rank and file labels, the `EPICHESS` title, the timer bands and the info panel. It comes after `move_cursor`, so the panel shows the cursor's new square, then `refresh`.
4. **Sliding pieces** (bishop, rook, queen) look along their directions one square at a time and stop at the first piece. **Knights and kings** check a fixed list of 8 squares. The same idea is used to draw the markers and to check the move.
5. **Castling** (`castling` in `move_king.c`): when the selected king is played two squares to the side and the matching right is still `true`, the king and the rook are moved together and both rights of that side are cleared. `cancel_castling`, called after every move, clears a right as soon as its rook is no longer in its corner. Castling is only allowed if `is_check` says that none of the king's three squares is attacked.
6. **Check** (`is_check` in `tools/is_check.c`): `is_check(game, color, square)` answers "would a king of `color` be attacked on this square?". From the square, it looks along the 4 diagonals (bishop, queen) and the 4 straight lines (rook, queen) up to the first piece, at the 8 knight jumps, at the 2 squares an enemy pawn would attack from, and at the enemy king next to it. The pieces of `color` block the lines. With the square `(-1, -1)`, it tests the real square of the king (found by `king_pos`) and sets `status` to `CHECK` or `ONGOING`: `board_display` does this once per frame for the side to move. The king's moves and castling call it on their target squares.

   To know if a move is legal, a piece first plays it on a **copy** of the game (`t_game copy = *game;`, the whole board is copied): the piece is put on the target square with its color and removed from its start square. Then `is_check(&copy, color, (t_pos){-1, -1})` tells whether its king would be attacked. The king passes its target square instead, with its start square emptied in the copy, so it does not hide the attack with its own body. The squares are always checked against the board edges before the copy is written.
7. **Promotion** (`promotion`): when a pawn reaches the last row, a small loop of its own shows the four pieces and a cursor. `←` `→` choose, `Space` confirms and replaces the pawn. `Q` sets `status` to `QUIT`.
8. **Game loop** (`main`): first measure the terminal with `getmaxyx`; while it is too small, show a message and wait (resizing the window wakes `getch` up with `KEY_RESIZE`, and the size is measured again). Then draw once, then read a key, clear the screen, draw a frame, and repeat until `Q` is pressed or `status` is `QUIT`. `endwin` then restores the terminal.

---

## Platform notes

- **Linux:** works (tested on Ubuntu, ARM64).
- **macOS:** works with ncurses from Homebrew (`brew install ncurses`), built with the include and library paths shown in [Build](#build).
- **Windows:** not supported, because of ncurses. It might work under WSL with the Linux steps above.

---

## Credits

Game by **Natsuka**

Have fun! ♟️
