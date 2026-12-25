# xdesk

Luban OS's desktop: a desktop that knows its devices through openhal and its windows as opensal
surfaces, so it does not depend on one display server. C++23 modules; the program runs on Linux
(wlroots), its core and tests on Linux, macOS and Windows.

| Package | What |
|---|---|
| `modules/openwx` | the window model the desktop implements (a specification on its way to openlifa) |
| `modules/base` | `xdesk-base`: apps, config, scenes, words |
| `modules/layout` | `xdesk-layout`: tiling and its columns |
| `modules/compositor` | `xdesk-compositor`: the wlroots compositor that speaks opensal.wire, its drawing and shell |
| `modules/window` | `luban-desktop-host`: a window of this machine's display as opensal's provider (SDL3, Dear ImGui) |
| `modules/opensal-wlr` | `opensal-wlr`: any wlroots compositor's output as an opensal surface |
| `modules/cursor` | `cursorkit`: pointers drawn from vector shapes; `tool/` is `cursor-make` |
| `modules/tray` | `tray`: a status-area icon, its menu and notifications (Linux, Windows, macOS) |
| `apps/xdesk` | `xdesk`: the program a session runs (index: `luban:xdesk`) |

What it shares with Luban OS comes from [base](https://github.com/luban-os/base) (`opensal`,
`openbus`, `luban.xbus`, `luban.telemetry`, `luban.i18n`, `luban.testkit`).

## Build and test

```bash
xlings install              # mcpp and mtest, as .xlings.json pins them
mcpp build -p xdesk-app     # the program (Linux)
mcpp build --workspace      # every package (Linux)
mtest run --set full        # tests/unit
tools/xdesk_release.sh      # the release archive from a dist build
```

## License

Apache-2.0.
