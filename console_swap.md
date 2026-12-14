# New console: how to put it on the Pi and check it

The console is imterm's (vtmux engine) inside rasfled's own screen, colors and corpo mode.  From 2.405 it is worked by touch:
swipes and a radial menu, no buttons.

## Before building
Install the console's fonts, once.  Either run imterm's `build/install` (or `build/install --fonts`), or:

    sudo apt update
    sudo apt install fonts-dejavu-core fonts-dejavu-extra fonts-noto-core fonts-noto-cjk

rasfled starts without them; some characters then show as boxes or question marks.

## Build
As usual (`build/m`).  `CMakeLists.txt` changed (a new file, `source/radial_menu.cpp`), so the first build reconfigures itself.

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
| 8 | Swipe down on the console, **OK** | The old one goes left, a new one comes from the top |
| 9 | Swipe right, then left | Back to the first, then on to the second |
| 10 | Swipe up, **Cancel**; swipe up again, **OK** | Nothing happens; then it goes up and off the top |
| 11 | Drag across some words, then hold still half a second, move to **Paste**, let go | The words are typed at the prompt |
| 12 | Double tap a path; run `htop` and tap a column heading, then F10 | The path is marked; htop sorts, then quits |
| 13 | `exit` until none is left, then swipe down, **OK** | A hint on the empty screen; a new console |
| 14 | Switch corpo mode (tap the hidden button by the version number) | The console fades with the rest of the screen |
| 15 | Start the car, or whatever brings up the sidebar | The console gets narrower and stays readable |
| 16 | Run vtweather or vtshow | Pictures line up with the text |
| 17 | Run `yes` in the console and watch the LEDs; then Ctrl+C | They animate smoothly throughout |
| 18 | `' restart'` from the command line, then open `[]` | A working console |

## The radial menu (2.406)
Hold still half a second and the menu comes up.  Its items are yours: the last in every ring is a **+**.

| # | Do | Expect |
|---|----|--------|
| 1 | Long press, move onto **+**, let go; tap **Command** | A form: Name, Change directory first, Type this, Press Enter after, Has sub items.  The rest of the screen is darkened |
| 2 | Type a name, Tab twice, `echo hi`, Tab to **OK** and Enter (or tap **OK**) | The item is in the ring; rasfled's own command line (CMD:) got none of what was typed |
| 3 | Long press and drag onto it, let go | `echo hi` and its output at the prompt |
| 4 | A new command with **Has sub items**; open it by letting go on it, then **+** on that ring | Its own ring, taps only; a tap in the middle goes back a ring |
| 5 | **+**, **Internal**, **Corpo**, **OK**; then use it | Corpo mode switches |
| 6 | Same with **Theme** | The Running Color window comes up |
| 7 | **+**, **Edit**: Up, Down, Delete (twice), Edit, **Done** | The list changes as you go; nothing else is typed |
| 8 | Look in `radial_menu.json` where the other settings are | The items, as JSON |

An item that changes directory first types `cd <path>` and Enter; a path of `~` is the home of whoever rasfled runs as (under sudo,
root's), so type the full path.  With nothing checked, an item types at the prompt where the console already is.

## ImGui programs in the console (2.407): how to check it on the Pi
A program built with imterm's small library (`imterm/imterm_remote/`) draws inside the console.  Build imterm's demo once on the Pi,
with the same ImGui rasfled uses (the build needs `libglfw3-dev`; it takes about a minute and is quiet):

    IMGUI_DIR=/path/to/rasfled's/imgui  ~/source/imterm/tools/build_demo.sh ~/demo

`CMakeLists.txt` changed (`source/imgui_layer.cpp`), so the first build reconfigures itself.  Stop at the first thing that is wrong.

| # | Do | Expect |
|---|----|--------|
| 1 | Start rasfled, open the `[]` tab, run `~/demo/imgui_demo` | A small window with buttons and sliders appears where the text was |
| 2 | Tap **Press me**; drag the slider | The count goes up; the slider follows the finger |
| 3 | Tap in the text box and type (needs a keyboard) | The letters appear (the keyboard goes to the program) |
| 4 | Tick **animate** | A line wave moves smoothly; the LEDs keep animating |
| 5 | Long press on it, move to **Leave app**, let go | The text is back (the demo still runs: Ctrl+C ends it) |
| 6 | Run it again, then close it with Ctrl+C | The prompt is back |
| 7 | Swipe left or right (with a second console open) while it shows | The console slides, as without an app |
| 8 | Run `env -u IMTERM_IMGUI ~/demo/imgui_demo` | It opens its own window instead |
| 9 | Run imweather | It draws in the console; touches work |
| 10 | Run `~/demo/imgui_demo` and look at its buttons and bars; then switch corpo mode (the hidden button by the version number) | The demo has rasfled's blue look, and fades to corpo colours with the rest of the screen |
| 11 | Run `~/demo/imgui_demo --no-theme` in corpo mode | It keeps its own dark look in normal mode, and is shown in corpo colours while corpo mode is on |

2.408 (the look handed down to the program): rows 10 and 11.  The theme is sent whenever rasfled's colours change, so the LEDs and the
screen should run as smoothly during a fade as before; if a fade stutters while a program is showing, that is the thing to tell me.

A text-only program is unaffected.  If something goes wrong with a program that sends frames, the long press menu always has
**Leave app**.  Delete now deletes the character under the cursor (2.403 to 2.406 sent Ctrl+D).

## What changed in 2.405
- No tab buttons or `+`.  Swipe left or right between consoles, down for a new one, up to close one (asked first).  Nine at most.
  The only console cannot be swiped closed.
- A tap on the console no longer brings anything up.  Hold still half a second for the menu (Copy, Paste).
- Drag selects and copies at once; double tap a word, triple tap a line.  Paste also with the middle button, `Ctrl+Shift+V`,
  `Shift+Insert`.
- Programs that ask for the mouse get it; `Shift` keeps it for selecting.
- `Alt+Left` / `Alt+Right` move between consoles and no longer reach programs.
- A quick flick is a swipe (a quarter second, 80 pixels or more); how it feels on the real screen is the thing to try.  The figures
  are at the top of `source/gesture.h`.

## What changed in 2.403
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
The touch controls are one commit, `2.405_261211`; the new console itself is `2.403_261210`.  To take one out again, with that
commit's hash from `git log` (take `2.405` out before `2.403`):

    git revert <hash>

## How it was tested (without the Pi or the car)
2.405: built with the strict flags under GCC 15 and 12, and the whole program run on a virtual screen: swipes, OK and Cancel, the
menu, closing every console and making new ones, nine at once, corpo mode.  The widget's own checks are imterm's (`tests/run.sh`).
Not tried by touch.  The figures below are 2.403's.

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
