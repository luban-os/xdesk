# luban-desktop-host

opensal's provider on the host: a window this machine's display gives -- its input, the host's input method, its
clipboard, its density -- with Dear ImGui drawn into it, and a system's sound played. Implemented on SDL3
(`compat.sdl3`: X11 on Linux, native on Windows and macOS), one backend for every system. Dynamically linked: static
musl has no `dlopen`.

| In `src/` | What it holds |
|---|---|
| `host.cppm` | `luban.desktop.host`: the interface (`Window`, `Speaker`, the fonts of this machine) |
| `host.cpp` | the window: events, frames, fonts, keyboard grab, clipboard, mirrors |
| `pointer.cpp` | the pointer over a remote surface, drawn from the theme by `cursorkit` at the screen's density |
| `speaker.cpp` | audio samples played through SDL |
| `imgui_backends.cpp` | Dear ImGui's SDL3 backends |

`cursors/luban.path` is the Luban pointer theme, in [cursorkit's text](../../docs/cursor-themes.md), carried in the
program. SDL's and Dear ImGui's headers are read here for the backends only.

## Use

```toml
[dependencies]
luban-desktop-host = { path = "../window" }
```

```cpp
import luban.desktop.host;

luban::desktop::host::Options options{.title = "Luban OS"};
auto window = luban::desktop::host::Window::open(options);   // or why there is none
while ((*window)->begin_frame(1000)) {
    // lay out with imgui
    (*window)->end_frame();
}
```

## Test

`mcpp build --workspace` builds it. It has no test here: it is driven by the program that opens the window, whose tests
are in [Luban OS](https://github.com/luban-os/luban). The theme it carries is tested with `modules/cursor`.
