# opensal-wlr

A wlroots compositor's output as an opensal surface. The bridge runs beside the compositor: it takes the picture
(screencopy), injects input (virtual keyboard and pointer) and follows the size it is shown at (output management), all
through the compositor's standard Wayland protocols, and speaks `opensal.wire` on a byte stream. Any compositor that
implements those protocols can be shown this way. It speaks the Wayland wire itself, so a static program can carry it
without libwayland.

A session without a shell of its own (`X-Luban-Shell=none` in its session file) asks the window to be it (opensal
`Shell`): the bridge tells it the applications the session lists and its windows (foreign-toplevel), and starts an
application or brings a window forward when it asks.

A compositor that captures its pointer apart (ext-image-copy-capture's cursor session, wlroots 0.19 and later) has it
drawn by the window: the bridge asks for opensal `Cursor` and `CursorImage`, sends each image the pointer takes (`'C'`)
and captures the frames without it. Without that protocol, or a window that does not draw pointers, the pointer is in
the frames.

| In `src/` | What it holds |
|---|---|
| `wlr.cppm` | `opensal.wlr`: sessions (`wayland-sessions` files), applications, `bridge`, `run_session` |
| `session.cpp` | the session files read, and a session run as a headless desktop |
| `bridge.cpp` | the bridge: frames, input, output size, shell, clipboard, pointer |
| `wayland.cppm`, `wayland.cpp` | `opensal.wlr.wayland`: the Wayland wire |

Depends on: `opensal`, `mcpplibs.os` (the Wayland socket as a connection carrying handles, shared memory with no name,
programs). It bridges Linux compositors.

## Use

```toml
[dependencies]
opensal-wlr = { path = "../opensal-wlr" }
```

```cpp
import opensal.wlr;

auto session = opensal::wlr::find_session("labwc", opensal::wlr::session_dirs(env));
if (session) return opensal::wlr::run_session(*session, {.env = env});   // on standard input and output
```

## Test

`tests/unit/test_luban_wlr.cpp` plays the compositor and the window: `mcpp test --workspace`.
