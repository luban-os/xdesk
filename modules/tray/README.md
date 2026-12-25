# tray

An application's icon in the system's status area, with its menu, its tooltip and the system's notifications: one
interface, an implementation for each system.

| System | How |
|---|---|
| Linux | StatusNotifierItem and DBusMenu (KDE, XFCE, Cinnamon, the GNOME of Ubuntu, waybar), spoken over D-Bus by `tray.dbus` itself: no GTK, no libdbus, a static build works; notifications through `org.freedesktop.Notifications` |
| Windows | `Shell_NotifyIcon`: the notification area, a popup menu, balloons |
| macOS | SDL's tray (the menu bar); notifications through the system's own command |

| In `src/` | What it holds |
|---|---|
| `tray.cppm`, `tray.cpp` | `tray`: the interface (`Icon`, `Status`, `rasterize`) |
| `dbus.cppm`, `dbus.cpp` | `tray.dbus`: the D-Bus wire format and a connection |
| `native/` | one unit for each system, chosen by `mcpp.toml`; system headers are read there only |

It needs the standard library and the system's C libraries; `compat.sdl3` for macOS.

## Use

```toml
[dependencies]
tray = { path = "../tray" }
```

```cpp
import tray;

auto icon = tray::Icon::create("example", "Example");    // or why this system has nowhere to show one
if (icon) {
    (*icon)->update({.title = "Example", .menu = {{.id = "quit", .label = "Quit"}}});
    for (const auto& chosen : (*icon)->take()) { /* "activate", "quit", "notification:<id>" */ }
}
```

## Test

`tests/unit/test_tray.cpp`: `mcpp test --workspace`. The status-notifier case is Linux's and runs with a `dbus-daemon`
of its own (skipped where there is none).
