# cursorkit

Pointers drawn from vector shapes, at exactly the size asked: a theme's text format, one rasterizer, Xcursor files, and
the shake that says someone is looking for the pointer. The same shapes are a window's pointer at a screen's density
(24 px at 100 %, 30 at 125 %, 36 at 150 %...) and the Xcursor theme a desktop installs -- never a picture made bigger
or smaller. It depends on nothing but the C++ standard library.

| In `src/` | What it holds |
|---|---|
| `cursorkit.cppm` | `cursorkit`: the interface |
| `cursorkit.cpp` | the text read, the rasterizer, Xcursor files, the theme written, the shake |

[`tool/`](tool/) is `cursor-make`, which writes a theme from the command line. The theme's text, how it is drawn and
what a shake is: [pointer themes](../../docs/cursor-themes.md).

## Use

```toml
[dependencies]
cursorkit = { path = "../cursor" }
```

```cpp
import cursorkit;

auto theme = cursorkit::parse(text);                         // what it gets wrong is said with its line
if (!theme) { /* theme.error(): "line 12: L takes x y, after M" */ }
auto arrow = cursorkit::render(*theme->find("default"), 30); // 30 px for its 24 units, straight ARGB
auto file = cursorkit::xcursor(*theme->find("text"), cursorkit::kThemeSizes);
cursorkit::write_theme(*theme, out, "Luban", cursorkit::kThemeSizes, /*as_default=*/true);

cursorkit::Shake shake;                                      // each move, in logical pixels and seconds
shake.move(x, y, seconds);
if (shake.shaking(now)) { /* draw it bigger */ }
```

Users: `modules/window` (its pointer over a desktop, grown while shaken; opensal `'p'` says how), which carries the
Luban theme (`modules/window/cursors/luban.path`).

## Test

`tests/unit/test_cursorkit.cpp`, on the Luban theme: `mcpp test --workspace`.
