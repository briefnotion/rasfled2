# vtmux terminal engine

The parser and in-memory screen of the console (`terminal.h` uses it), copied from imterm
(https://github.com/briefnotion/imterm, `engine/`), which vendors it from vtmux
(https://github.com/briefnotion/vtmux, commit 6daae1d; `vtscreen/vtscreen.h` at de41d2e).
vtmux is GPL-3.0 (`LICENSE-vtmux`).

Changes made by imterm are marked `imterm:`.  The files are unchanged from imterm, so they can be
compared with `diff` and copied again when the engine improves.  imterm keeps the engine's tests.
