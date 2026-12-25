# xdesk

The program a session runs (index: `luban:xdesk`): one desktop session, an opensal consumer whose standard input and
output are `opensal.wire`. Whatever shows it (the Luban OS window, a machine's display) is the provider. Linux only.

| In `src/` | What it holds |
|---|---|
| `main.cpp` | the options, `xdesk msg` (requests to the running desktop) and the session |
| `engine.cpp` | `xdesk --wallpaper-engine`: the scenes of `xdesk.scenes` on the background layer |
| `panel.cpp` | `xdesk --panel settings`: the settings' window, an ordinary client of the desktop |
| `waywire.cpp` | `xdesk.waywire`: the Wayland wire as those two clients need it |

`share/` holds the session files (`wayland-sessions`), the settings' desktop entry and the defaults (`xdesk.ini`).

## Use

```bash
mcpp build -p xdesk-app
xdesk --profile xdesk       # a session on standard input and output
xdesk msg state             # the running desktop's state (JSON); `xdesk msg` lists the requests
xdesk --probe               # one frame drawn headless, and its size said
tools/xdesk_release.sh      # the release archive from a dist build
```

## Test

`tests/e2e/test_keys_table.cpp` asks the built program for its key table and holds `docs/generated/xdesk-keys*.md`
to it (`mcpp build -p xdesk-app`, then `mcpp test --workspace`).
