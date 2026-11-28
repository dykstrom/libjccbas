# AGENTS.md

## What is this

libjccbas is the JCC BASIC standard library — the runtime library for BASIC programs compiled with the [JCC compiler](https://github.com/dykstrom/jcc). It implements ~30 standard BASIC functions (string, math, type-conversion, formatting, I/O, screen/cursor, date/time, and GOSUB/RETURN control-flow support). It also provides a runtime garbage collector (`jcc_gc`, a precise mark-and-sweep collector) for JCC's LLVM backend. It's distributed as the static library `libjccbas.a` on Windows, macOS, and Linux.

## Stack

| Piece | Choice |
|-------|--------|
| Language | C |
| Build (native) | GNU Make with a single `Makefile` |
| Compiler | Clang/LLVM on all platforms (MSYS2 on Windows) |
| Packaging/release | `make dist` and `scripts/release.sh`; GitHub Actions publishes the release |
| Versioning | `VERSION` file at the repo root, single source of truth |
| Testing | Custom C harness (`tests/assert.h`), one executable per module |

## Directory index

| Path | What's there |
|------|-------------|
| `include/` | Public C headers (`jccbas.h` and `jccbas/*.h`) — packaged for distribution |
| `src/` | C implementations (`core.c`, `strings.c`, `gosub.c`, `jcc_gc.c`) plus the internal `mem_util` module (not distributed) |
| `tests/` | Unit tests, one `test_*.c` per module, plus `assert.h` with colored-output assertion macros |
| `scripts/` | `release.sh` — bumps `VERSION`, commits, tags. Bash; macOS/Linux only |
| `.github/workflows/` | `build.yml` (per-platform build + test), `release.yml` (dist bundles, publishes to Releases) |
| `build/`, `obj/`, `dist/` | Generated: library and test executables, objects, release bundles. Removed by `make clean` |
| `docs/` | Durable project context. Sub-folder layout below shows where each kind of doc goes. |

```
docs/
├── system/         ← what the code does today (updated as code changes)
├── architecture/   ← what the system must do (updated when rules change)
├── adr/            ← architecture decisions (immutable once shipped)
├── reference/      ← long-form rationale (append-only)
└── working-notes/  ← research; NOT authoritative — rules live in architecture/ + adr/
```

## Commands

| What | Command |
|------|---------|
| Build library + tests | `make` (Clang builds for the host platform and architecture) |
| Run all tests | `make test` (runs every test executable; fails if a test exits non-zero or prints FAIL) |
| Run one test | `./build/test_strings` (macOS/Linux) or `./build/test_strings.exe` (Windows) |
| Clean | `make clean` (removes `build/`, `obj/` and `dist/`) |
| Version | `make version` |
| Lint | `make lint` (actionlint + shellcheck, skipped if not installed) |
| Package | `make dist PLATFORM=macos-arm64 ARCHIVE=tar.gz` (archive in `dist/`) |
| Release | `make release NEW_VERSION=X.Y.Z` (tests, bumps `VERSION`, commits, tags; does **not** push) |

Terminal-dependent tests (INKEY$, POS, CSRLIN, read_line) check `isatty()` and skip gracefully when not run in a real terminal, so they pass silently under CI or piped output rather than failing. `make test` captures test output, so POS and CSRLIN always skip there. Run their executables directly in a terminal to exercise them.
