# Build system

libjccbas uses GNU Make to compile, test, package and release. Clang builds the static library `libjccbas.a` on every platform. The `Makefile` follows the one in libjcccol, so the two libraries share targets, directory names and archive layout.

## Makefile

A single `Makefile` builds the library and the tests. It has no file lists:

- Every `.c` file in `src/` goes into the library.
- Every `.c` file in `tests/` becomes one test executable.
- Clang writes a `.d` file next to each object (`-MMD -MP`), and `make` includes these files. A changed header therefore recompiles every object that includes it.

The test files include `tests/assert.h` with a quoted `#include`, which finds it in the same folder. `tests/` is not on the include path, because there it would hide the system `<assert.h>`.

`CC` defaults to `clang` and `AR` defaults to `ar`. You can override both on the command line, for example `make CC=clang-21`. The `Makefile` uses `ifeq ($(origin CC),default)` instead of `?=`, because make predefines both, and a plain `CC ?= clang` would build with `cc`.

### Compiler flags

The compiler flags are `-Wall -Wextra -Werror -std=c11 -O2 -MMD -MP`, the same as libjcccol's. Warnings are errors. There is no `-g`, so the library has no debug info.

With `-std=c11`, glibc declares only ISO C functions. A file that calls a POSIX function must define `_POSIX_C_SOURCE 200809L` before its first `#include`, as `src/core.c` and `tests/test_core.c` do. `_POSIX_C_SOURCE` does not make XSI functions such as `putenv` visible. `tests/test_jcc_gc.c` also defines `_XOPEN_SOURCE 700` for them. macOS headers declare these functions without the macros, so a missing macro breaks only the Linux build. The macros are harmless on Windows.

### Platforms

Clang builds for the host platform and architecture. There is no cross-compilation and no architecture detection. On Windows, the MSYS2 environment decides the target: CLANG64 builds x86_64 and CLANGARM64 builds ARM64. Both are MSYS2 Clang environments, so both Windows archives are built against the UCRT C runtime, not the older `msvcrt`. A Windows program that links `libjccbas.a` must also target UCRT.

Platform differences in the `Makefile`:

| Platform | Difference |
|----------|------------|
| Windows | Test executables get the `.exe` suffix. The `Makefile` detects Windows when `uname -s` contains `MINGW` or when `OS` is `Windows_NT`. |
| Linux | Test executables link with `-lm`. |

### Version

`VERSION` at the repo root holds the library version, and the `Makefile` reads it into `$(VERSION)`. The version is used only for archive names and `make version`. It is not passed to the compiler. `scripts/release.sh` bumps it, see [`release-process.md`](release-process.md).

## Targets

| Target | What it does |
|--------|--------------|
| `make` (`all`) | Builds `build/libjccbas.a` and all test executables. |
| `make test` | Builds, then runs every test executable and prints its output. Exits non-zero if any test exits non-zero or prints `FAIL`. |
| `make dist` | Stages and archives a release bundle in `dist/`, see below. |
| `make lint` | Runs actionlint and shellcheck, if they are installed. |
| `make version` | Prints the version from `VERSION`. |
| `make release NEW_VERSION=X.Y.Z` | Cuts a release, see [`release-process.md`](release-process.md). |
| `make clean` | Removes `build/`, `obj/` and `dist/`. |
| `make help` | Lists the targets. |

The assertions in `tests/assert.h` print `FAIL` but do not set an exit code. This is why `make test` also searches the test output for `FAIL`. It runs all tests, even after a failure, and lists the failed tests at the end. libjcccol's `make test` instead stops at the first test that exits non-zero, because its test framework sets the exit code.

`make test` captures test output, so stdout is not a terminal. The POS and CSRLIN tests in `test_core` then skip. Run `./build/test_core` directly in a terminal to exercise them.

## Output layout

| Path | Contents |
|------|----------|
| `build/libjccbas.a` | The library |
| `build/test_*` (`.exe` on Windows) | Test executables |
| `obj/` | Library objects and their `.d` files |
| `obj/tests/` | Test objects and their `.d` files |
| `dist/` | Release bundles from `make dist` |

## Dist bundles

`make dist PLATFORM=<name> ARCHIVE=tar.gz|zip` stages a bundle in `dist/libjccbas-<version>-<PLATFORM>/` and archives it as `dist/libjccbas-<version>-<PLATFORM>.<ARCHIVE>`. The bundle holds `lib/libjccbas.a`, the public headers in `include/`, `README.md` and `LICENSE`. The `Makefile` defines this layout in one place, so the workflows do not repeat it. It copies headers only from `include/`, so the internal header `src/mem_util.h` is never distributed.

The default `PLATFORM` maps `uname -s` to `macos`, `linux` or `windows` and appends `uname -m`, so a local `make dist` produces the same archive names as CI on macOS and Linux. The default `ARCHIVE` is `tar.gz`. CI passes `zip` on Windows.

JCC downloads the archive from GitHub Releases by the name `libjccbas-<version>-<platform>.<zip|tar.gz>` and copies out `libjccbas.a`, wherever it is in the archive. The file name pattern must not change. The folder layout inside the archive may.

`make dist` depends on `make lint`. Lint runs [actionlint](https://github.com/rhysd/actionlint) over `.github/workflows/` and [shellcheck](https://www.shellcheck.net/) over `scripts/*.sh`. Each tool runs only if `command -v` finds it, so a machine without them packages without linting. Install them with `brew install actionlint shellcheck`.

## Continuous integration

- `.github/workflows/build.yml` runs on pushes to every branch, and on pull requests from forks into `master` or `dev`. It does not run for tags. A same-repo pull request reports the job as skipped, because the push already built it. A newer run cancels an in-flight run for the same ref.
- `.github/workflows/release.yml` runs when a version tag (e.g. `v3.1.0`) is pushed. It fails unless the tag is on `master` or `main`. It creates a GitHub Release with the distribution archives.

Both workflows build on six platforms: Windows x86_64 and ARM64, macOS ARM64 and x86_64, and Linux x86_64 and ARM64. Each job runs `make`, `make test`, and `make dist`. The Windows jobs use MSYS2 with the CLANG64 environment on x86_64 and the CLANGARM64 environment on ARM64.

The Windows and non-Windows steps come in pairs that differ only in `shell:`. GitHub Actions reads `shell:` before it substitutes matrix values, so a matrix field cannot select it.

## Development requirements

- **Windows (x86_64 or ARM64):** Clang/LLVM, GNU Make, and a POSIX shell with `uname`. CI uses MSYS2, in the CLANG64 environment on x86_64 or the CLANGARM64 environment on ARM64. The llvm-mingw toolchain with GnuWin32 make 3.81, run from Git Bash, also works. `make dist` also needs `tar` or `zip`.
- **macOS (ARM64 or x86_64):** Clang/LLVM and GNU Make from the Xcode Command Line Tools or Homebrew.
- **Linux (ARM64 or x86_64):** Clang/LLVM and GNU Make.
- **Releasing:** bash and git, on macOS or Linux.

## Verifying Linux and Windows from macOS

macOS headers declare POSIX functions without the feature macros, so a missing macro breaks only the Linux build. Test Linux and Windows locally before a push if you can. CI builds all six platforms anyway.

**Linux.** Any Docker image with Clang and GNU Make works. Mount the repo read-only and build in a copy inside the container. A container runs as root, so a build in the mounted tree would leave root-owned build output there:

```sh
docker run --rm --platform linux/arm64 -v "$PWD":/w:ro ubuntu:24.04 bash -c \
  'apt-get update -qq && apt-get install -y -qq clang llvm make >/dev/null &&
   cp -r /w /tmp/b && cd /tmp/b && make test && make dist PLATFORM=linux-arm64'
```

For x86_64, use `--platform linux/amd64` and `PLATFORM=linux-x86_64`. On an arm64 Mac, Docker emulates x86_64, which is slower but works.

**Windows.** CI uses MSYS2 in the CLANG64 or CLANGARM64 environment. The llvm-mingw toolchain with any GNU Make and the POSIX shell from Git for Windows also works. In a virtual machine, copy the tree from the shared folder to a local folder and build there, so that the build does not write into the macOS tree. Git Bash has no `zip`, so only `make dist ARCHIVE=tar.gz` works there unless you install `zip`.
