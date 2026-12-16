# 🔺 Spike Game

A **troll platformer** that runs in the terminal, written in **C** with **ncurses**.

You control a little `O` across a 134-column ASCII level full of **hidden spikes**, platforms that appear out of nowhere, and walls that close behind you. Traps show up only when you trigger them, so expect to die a lot. The death counter at the top of the screen keeps track.

```
Deaths: 0




                                                           $

                   _   _
                 _|     |_
               _|         |_
_O____________|_____________|_________________________________ ...
```

*(the first screen, after one press on `→`)*

---

## Table of contents

- [Requirements and dependencies](#requirements-and-dependencies)
- [Build and run](#build-and-run)
- [Controls](#controls)
- [Gameplay](#gameplay)
- [Project structure](#project-structure)
- [How it works](#how-it-works)
- [Known quirks](#known-quirks)

---

## Requirements and dependencies

Tested on **macOS on Apple Silicon** (macOS 27, Apple clang 21).

| Dependency | Why it is needed | How to get it |
|---|---|---|
| **C compiler that supports C23** | The `Makefile` compiles with `-std=c23` | macOS: `xcode-select --install` (on macOS, `gcc` is Apple clang). Linux: GCC 14+ or Clang 18+ |
| **make** | Runs the `Makefile` | Comes with the Xcode Command Line Tools. Linux: `sudo apt install make` |
| **ncurses** (`<ncurses.h>`, `-lncurses`) | Screen drawing and keyboard input (`initscr`, `getch`, `printw`, `clear`, `refresh`, `endwin`) | Comes with the macOS SDK. Linux: `sudo apt install libncurses-dev` |
| `<stdio.h>`, `<unistd.h>` | Standard C and POSIX headers (included, but not really used) | Come with the compiler |

### Terminal

- At least **135 columns wide** (the level is 134 characters long) and about **20 rows tall**. Make the window wider or zoom out (`⌘ -`) if the level wraps onto the next line.
- Any terminal that sends the standard arrow-key escape sequences (Terminal, iTerm2, VS Code terminal…).

---

## Build and run

From the `spike_game/` folder:

```bash
make        # builds the "spike" executable
./spike     # starts the game
```

Or, in one step:

```bash
make play
```

| Command | Effect |
|---|---|
| `make` / `make all` | Compiles `spike_game1.c` and `display_spike.c`, then links them into `spike` with `-lncurses` |
| `make play` | Builds if needed, then starts the game |
| `make clean` | Deletes the `spike` executable and `spike_game1.o` (but not `display_spike.o`, see [Known quirks](#known-quirks)) |

Without `make`:

```bash
gcc -std=c23 -Wall -Wextra -Werror spike_game1.c display_spike.c -o spike -lncurses
```

---

## Controls

| Key | Action |
|---|---|
| `→` | Move right |
| `←` | Move left |
| `↑` | Jump one row up (only when you are standing on the ground or a platform) |
| `↓` | Drop down one row |
| `Ctrl + C` | Quit (there is no quit key) |

> The arrow keys are read as the escape sequences `ESC [ A/B/C/D`, so the capital letters `A` `B` `C` `D` also work.

The screen is redrawn **only when you press a key**. There is no real-time timer, so take your time.

> The screen stays **blank at startup**. Press `→` (or `↑`) to make the level appear.

---

## Gameplay

| Symbol | Meaning |
|---|---|
| `O` | You |
| `_` `\|` `/` | Ground, platforms and walls |
| `*` | Spikes. Touching one kills you |
| `$` | Collectible that also works as a **checkpoint** |
| `?` | Mystery block: touch it and something in the level changes… |

- **Gravity:** after a jump you stay in the air for a few moves, then you fall one row each time you move sideways.
- **Death:** the counter goes up and you go back to the start, or to the **checkpoint** if you already picked up the `$`.
- **Goal:** get through the whole level, trigger every `?`, and reach the very last one. The game then closes and gives you back your terminal.

There are no spoilers here. Some traps react to *where* you are, others to *how many moves* you have made since a certain point. Watch the level change as you go.

### Debug HUD

The values under the level are debug information:

| Label | Meaning |
|---|---|
| `Digit` | Horizontal position `X` (column, 0–133) |
| `Letter` | Last key received (`A`/`B`/`C`/`D` for the arrows) |
| `Gravity` | Vertical position `Y` (row, 0 = top, 9 = ground) |
| `Stop Gravity` | Moves left before gravity pulls you down again |
| `Change` | Move counter that drives the animated traps |
| `Unlock` | Current progress stage of the level |

---

## Project structure

```
spike_game/
├── Makefile          # build rules (all, play, clean)
├── spike_game1.c     # main(): level, input, gravity, collisions, traps, deaths, checkpoint
├── display_spike.c   # animated set pieces: the two growing pyramids of spikes and the "42" drawing
└── display_spike.h   # prototypes for display_spike.c
```

---

## How it works

- The level is a `char tab[10][135]` grid that is **rebuilt every frame**. The ground is row 9, and each row ends with `'\0'` so it can be printed with `printw("%s\n", …)`.
- **Progress flags** (`unlock`, `unlock2`, `dollar`) record which parts of the level have been triggered. The matching platforms, walls and spikes are drawn again every frame.
- **Animated traps:** the `moves` counter starts once you pass a certain point. `display_first_pyramid()` and `display_second_pyramid()` then make spike pyramids grow one step per move.
- **Collisions:** you cannot go through `|` or `/`, and you can only jump when there is ground under you.
- **Deaths:** each trap is a test on the player's position (`X`, and usually `Y`), sometimes combined with the `moves` counter. When it matches, the spike is usually shown, `deaths` goes up, and the player and level state are reset.
- **Ending:** touching the last `?` calls `endwin()`, which closes ncurses and gives the terminal back.

---

## Known quirks

- The game sometimes counts **two deaths** for a single trap, which makes it even harder.
- `make clean` tries to delete `display.o` instead of `display_spike.o`, so `display_spike.o` stays after a clean.
- The `Makefile` also contains a few practice targets (`a`, `b`, `c`, `toto`, `tata`) that have nothing to do with the game.
- Standing on column 23 resets the `moves` counter to 1 every time.
- Walking into the hole at column 124, or past the right edge before the end wall appears, reads and writes outside the level grid. The behaviour then becomes unpredictable.
- If the terminal ever looks broken after quitting with `Ctrl + C`, type `reset` and press `Enter`.
