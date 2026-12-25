# xdesk-base

The parts of the xdesk desktop that need nothing but C++ and the operating system, each usable on its own.

| Module | In `src/` | What it is |
|---|---|---|
| `xdesk.apps` | `apps/` | the applications on the system (desktop entries): found, searched, started |
| `xdesk.config` | `config/` | a desktop's settings: a profile's defaults and a person's own (INI under the XDG config directories); what a person keeps between sessions (`state.json`, `keys.json`, `wuxian.json`), in JSON read and written here |
| `xdesk.scenes` | `scenes/` | the wallpaper engine's scenes, computed on the CPU into ARGB pixels |
| `xdesk.words` | `words/` | the desktop's words in a person's language, through `luban.i18n` |

A terminal's screen (`luban.term`) is base's kit, since Luban uses it too; the system is reached through `mcpplibs.os`.
Where windows go is `xdesk-layout`; what draws or serves Wayland is `xdesk-compositor`.

## Use

```toml
[dependencies]
xdesk-base = { path = "../base" }
```

```cpp
import xdesk.apps;
import xdesk.config;
```

## Test

`tests/unit/test_xdesk_apps.cpp`, `test_xdesk_config.cpp`, `test_xdesk_scenes.cpp` and `test_xdesk_words.cpp`:
`mcpp test --workspace`.
