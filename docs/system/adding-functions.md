# Adding functions and code conventions

## Adding a public BASIC function

1. Derive the exported name from the naming scheme in [public-api.md](public-api.md), for example `bas_left_str_i64`.
2. Choose the module, see [module-layout.md](module-layout.md). A function that uses the keyboard, the screen, or the clock goes in `core`, and a string function goes in `strings`.
3. Declare the function in the module's public header, for example `include/jccbas/strings.h`, in the section where it belongs.
4. Implement it in the module's source file, for example `src/strings.c`.
5. Add a `test_<name>` function to the module's test file, for example `tests/test_strings.c`, and call it from `main`.
6. Run `make test` to verify.

## Adding an internal helper

Make a helper a `static` function in the source file that uses it. If several source files need the same helper, put it in an internal module in `src/`, like `mem_util`, and give it the `bas_` prefix. Its header stays in `src/`, so `make dist` never distributes it.

## Platform-specific code

- Use `#ifdef _WIN32` for Windows-specific code, `#else` for Unix-like systems (macOS/Linux).
- Put platform-specific code in a `static` helper, like the ones at the top of `core.c`, so that the public functions have no `#ifdef`.
- A `.c` file that calls a POSIX function, such as `nanosleep` or `localtime_r`, must start with `#define _POSIX_C_SOURCE 200809L`, before any `#include`. A file that calls an XSI function, such as `putenv`, must also define `_XOPEN_SOURCE 700`. Without the macro, glibc hides these functions under `-std=c11`, and the build fails on Linux only. See [build-system.md](build-system.md#compiler-flags).
- Use functions that POSIX.1-2008 still has. For example, `usleep` was removed, so `sleep_millis` in `core.c` calls `nanosleep`.
- Terminal-dependent tests must check `isatty()` and skip gracefully when not run in an appropriate environment.
- On Windows the default stack is 1 MB. A test that declares large local arrays crashes there with exit code `0xC00000FD` (stack overflow) and prints nothing. Declare large arrays `static`, as the random number tests in `test_core.c` do.

## Code conventions

- Numeric parameters and returns use the C type of their BASIC type: `int64_t` for `INTEGER`, `int32_t` for `LONG`, `float` for `SINGLE` and `double` for `DOUBLE`. See the token table in [public-api.md](public-api.md#symbol-naming).
- String parameters are `const char *`. The exception is a buffer that the function writes into, which is `char *` and is followed by its length, see [public-api.md](public-api.md#functions-that-write-in-place).
- Allocate memory with `bas_malloc` and `bas_realloc` from `mem_util.h`, never with `malloc` or `realloc` directly. They never return `NULL`: on failure they print `libjccbas: out of memory` to stderr and exit with status 1. A `NULL` returned to JCC-generated code would be registered with the GC, stored in a root slot, and crash later in unrelated code. The exception is `jcc_gc.c`, which uses the C allocator directly so that it stays self-contained (libjcccol vendors an identical copy).
- Test assertions are inline functions in `tests/assert.h`, named `assert_equals_<type1>_<type2>(expected, actual)` with lower-case type tokens. Available variants: `i32`, `i64`, `f32`, `f64`, `str`, `ptr`, `bool`, plus array comparisons.
