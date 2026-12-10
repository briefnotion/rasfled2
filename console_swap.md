# New console: how to put it on the Pi and check it

The console is now imterm's (vtmux engine) inside rasfled's own screen, tabs, colors and corpo mode.

## Before building
Install the console's fonts, once.  Either run imterm's `build/install` (or `build/install --fonts`), or:

    sudo apt update
    sudo apt install fonts-dejavu-core fonts-dejavu-extra fonts-noto-core fonts-noto-cjk

rasfled starts without them; some characters then show as boxes or question marks.

## Build
As usual (`build/m`).  `CMakeLists.txt` changed (three new files in `source/vtmux/`), so the first build reconfigures itself.

## Check, about five minutes
Stop at the first thing that is wrong.

| # | Do | Expect |
|---|----|--------|
| 1 | Start rasfled | It starts and **all text is there**, on every screen.  (Missing text everywhere would mean the font texture is too big.) |
| 2 | Open the `[]` tab | A bash prompt |
| 3 | `ls --color /usr` | Colors |
| 4 | `tput cols; tput lines` | About 126 and 32 at 1280x720 |
| 5 | `ping localhost`, then Ctrl+C | It stops |
| 6 | `seq 500`, then Shift+PageUp, Shift+End | Look back, then return |
| 7 | `less /etc/services`, arrows, `q` | Pages, then the prompt comes back |
| 8 | Tap the console, `+`, then `1` and `2` | A second console; switching works |
| 9 | `exit` in console 2 | Its button goes away |
| 10 | Switch corpo mode (tap the hidden button by the version number) | The console fades with the rest of the screen |
| 11 | Start the car, or whatever brings up the sidebar | The console gets narrower and stays readable |
| 12 | Run vtweather or vtshow | Pictures line up with the text |
| 13 | Run `yes` in the console and watch the LEDs; then Ctrl+C | They animate smoothly throughout |
| 14 | `' restart'` from the command line, then open `[]` | A working console |

## What changed that you will notice
- Programs get colors, bold, italic and underline.  `TERM` is `xterm-256color`.
- The grid fills the space it has (it was always 87x26).
- Scrollback: Shift+PageUp / PageDown / Home / End, or the mouse wheel.
- The "Gfx on top" button is gone: backgrounds, then drawings, then letters.
- Ctrl+Shift+arrows and similar send the usual xterm sequences.
- Ctrl+C works in the console even if rasfled itself was started in the background.
- Delete still sends Ctrl+D (so on an empty line it still ends the shell), but holding it no longer repeats.
- A console closes when its shell exits, even if something it started is still running.
- A heavy flood of output no longer holds up the screen (the old console did this too: measured here, a frame could wait over a
  quarter of a second, and the LEDs run from the same loop).
- A program that does not read what you type can no longer freeze rasfled.

## Going back
The new console is one commit, `2.403_261210`.  To take it out again, with that commit's hash from `git log`:

    git revert <hash>

## How it was tested (without the Pi or the car)
On x86 Linux, against ImGui 1.91.9b:

- The whole of rasfled builds and links with `-Wall -Wextra -Werror` under GCC 15 and GCC 12 (also with `char` unsigned, as on ARM).
- It ran on a virtual 1280x720 screen, sandboxed, old and new side by side, driven by scripted typing and clicking.
- The new console files, `screen4.cpp`, `main.cpp`, `panels.cpp` and `system.cpp` also compile for 32-bit ARM (GCC 12) without warnings.
- The scripts were repeated with AddressSanitizer and UndefinedBehaviorSanitizer: no reports.
- The font texture was measured for ImGui 1.87 to 1.91: within 2048x2048 (a Pi 3's limit) at screen scale 1.0.
- CPU use of the main loop was about the same as the old console's.  Memory is about 40 MB higher.

A second reviewer then read the whole change and found the flood stall, the Delete repeat, the freeze and a console that stayed
open after its shell exited.  All four were reproduced and fixed; the builds and scripts were run again.

Not tested: running on ARM, the Pi's graphics driver, the LEDs and car hardware, touch input, and a real car sidebar (it was forced on in a test copy).

## Licence
`source/vtmux/` is GPL-3.0; rasfled is MIT.  As the author of both you can ship them together, but the combination is then GPL
unless you relicense the vtmux files.
