# xdesk-compositor

The parts of the xdesk desktop that serve Wayland and draw, over wlroots and
the C graphics libraries:

| Module | What |
|---|---|
| `xdesk.compositor` | a Wayland compositor whose output is an opensal surface: windows by `xdesk.layout`, the keys (a table, `keys.json` over it), the chooser of arrangements (Super+m), the window switcher, the keys' sheet, a window's menu and its application's rules, a window dragged with the preview of where it lands, the pointer's shape told to the window (or drawn in the frames for one that does not draw it) |
| `xdesk.draw` | drawing: rectangles, images, text (pixman, FreeType, HarfBuzz) |
| `xdesk.shell` | the shell: bars, launcher, notifications, and the overlays (chooser, switcher, sheet, menu, sizes, layouts) as pictures and hit areas |
| `xdesk.native.wayland`, `xdesk.native.text` | the binding modules: the C headers are read there only |

In `src/`: `compositor/` (the server by area: `server.cpp`, `windows.cpp`, `input.cpp`, `drag.cpp`, `keys.cpp`,
`overlay.cpp`, `switchers.cpp`, `control.cpp`, `bus.cpp` and the rest), `draw/`, `shell/`, `native/`.

Depends on: `opensal`, `openbus`, `xdesk-base`, `xdesk-layout`, wlroots and the C graphics libraries. Linux only.

## Use

```toml
[dependencies]
xdesk-compositor = { path = "../compositor" }
```

`apps/xdesk` is its consumer: `xdesk.compositor`'s `Options` start a session on an opensal stream.

## Test

The arrangements it shows are tested in `modules/layout`. The desktop runs without a screen, under a provider that
gives input through the control socket -- `{"input": [...]}` (move, click with a count, button, wheel, key, keydown,
keyup), the same path the window's input takes -- and reads what happened from `xdesk msg state`. The tests that drive
it under the Luban OS window are in [Luban OS](https://github.com/luban-os/luban). Here: `mcpp build -p xdesk-app`,
`xdesk --probe` (one headless frame) and `tests/e2e/test_keys_table.cpp`.
