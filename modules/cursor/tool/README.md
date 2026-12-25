# cursor-make

A pointer theme's text made into an Xcursor theme, with [cursorkit](..).

In `src/`: `main.cpp`, the options and the preview sheet.

## Use

```bash
mcpp build -p cursor-make
cursor-make <theme.path> <out> [--name <Name>] [--sizes 24,30,...] [--default] [--preview <file.ppm>]
```

The theme is written under `<out>/share/icons/<Name>`; with `--default`, `<out>/share/icons/default` inherits it.
`--preview` draws every shape at every size on one sheet, the hotspots marked. The Luban theme:

```bash
cursor-make modules/window/cursors/luban.path out --name Luban --default
```

## Test

What it writes is `cursorkit`'s, tested in `tests/unit/test_cursorkit.cpp` (`mcpp test --workspace`).
