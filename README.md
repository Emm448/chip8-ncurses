# CHIP-8 EMU

> Who said you can't play games on a TTY?

A small CHIP-8 emulator written in C that runs entirely in the terminal, using
ncurses. No window, no GPU, no mouse: just characters.

![Snake running in a terminal](imgs/snake.png)

## Features

- All the original CHIP-8 instructions
- 60 Hz timers, independent from the CPU speed (about 600 instructions per second)
- Pixel persistence to reduce the typical CHIP-8 flicker
- Sound through the terminal bell
- Core completely separated from ncurses, so other frontends can be added

## Build

You need gcc and the ncurses development files (`libncurses-dev` on Debian and
derivatives).

```
git clone https://github.com/Emm448/chip8-ncurses
cd chip8-ncurses
sh compile.sh
```

Yes, there is no Makefile :)

## Run

```
./emulator path/to/game.ch8
```

The terminal must be at least **132 columns x 37 rows**. You can check yours with
`tput cols` and `tput lines`: if it is too small, reduce the font size.

ROMs are not included.

## Controls

The CHIP-8 has a 16-key hexadecimal keypad, mapped to the left side of the keyboard:

```
CHIP-8          Keyboard
1 2 3 C         1 2 3 4
4 5 6 D         Q W E R
7 8 9 E         A S D F
A 0 B F         Z X C V
```

Press `ESC` to quit. Keys are lowercase, so keep Caps Lock off.

## Known limitations

- **Keyboard:** terminals report when a key is pressed, but not when it is released.
  The emulator keeps each key down for a few frames, so the controls may feel
  slightly different from a real keypad, and holding two keys together is unreliable.
- **Sound:** it uses the terminal bell, which many terminals disable by default.
  If `printf '\a'` is silent in your shell, the emulator will be silent too.

## Project structure

| File | Content |
|---|---|
| `emulator.c` | Main loop and timing |
| `src/chip8.c` | CHIP-8 core: memory, registers, instructions |
| `src/gfx_ncurses.c` | ncurses frontend: drawing, keyboard, sound |

## Tests

The core passes the CORAX+ and Flags tests of
[Timendus' CHIP-8 test suite](https://github.com/Timendus/chip8-test-suite).
