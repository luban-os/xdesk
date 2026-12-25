# AGENTS.md

`luban-os/xdesk` is Luban OS's desktop (README.md). Design: xlings'
`.agents/docs/2026-12-12-luban-repos-and-desktop-design.md` and
`2026-12-11-ecosystem-unified-design.md` (supplement three).

- **Dependencies**: the standard library, mcpp-index's libraries, base (by git and branch until it is
  released); never xlings or Luban (`tools/lint.sh`, layers). A system's session takes the desktop
  from the index (`luban:xdesk`), not by linking.
- **C headers** only in a package's native binding (`modules/*/src/native`) and in the window's sources
  (`modules/window/src`); no preprocessor branch elsewhere.
- **One package for one part**, beneath `modules/`, the program in `apps/`; beside every `mcpp.toml` (tests excepted) a
  `README.md`, and no README has more than 50 lines (`tools/lint.sh`, layout).
- **Words** go through `luban.i18n`; every word the desktop shows has its Chinese (tests/unit).
- **Tests** are mcpplibs.mtest programs (`tests/unit`) with `clause{"ID"}` over `tests/ledgers/`.
- **Privacy**: nothing identifies a person (`tools/lint.sh`).
- Commits: `<type>(<scope>): <description>`; CI passes on Linux x86_64, macOS and Windows (aarch64 when xim:mesa has an aarch64
  artifact).
