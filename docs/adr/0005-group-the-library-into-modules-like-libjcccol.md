# 0005. Group the library into modules like libjcccol

*2026-11-28*

## Context

Each BASIC function had its own source file and public header. Several files shared the platform helpers `_kbhit`, `_getch`, `Sleep`, `_getsystime` and `get_cursor_position`, so these could not be `static`. The static archive exported them without a prefix, and user C code that defines the same names can collide with them at link time. libjcccol has three source files, `core.c`, `strings.c` and `jcc_gc.c`, so all of its helpers are `static`. The alternatives were to keep one file per function and rename the helpers with the `bas_` prefix, or to define the helpers as `static inline` functions in their internal headers.

## Decision

We will group the library like libjcccol: `core.c` and `strings.c` next to `jcc_gc.c`, with the public headers `jccbas.h`, `jccbas/core.h`, `jccbas/strings.h` and `jccbas/jcc_gc.h`, and one test executable per source file. INKEY$, DATE$ and TIME$ go in `core.c`, because they use the same platform helpers as SLEEP and TIMER. The GOSUB/RETURN stack gets its own module, `gosub.c` and `jccbas/gosub.h`, because it is support code for JCC's generated code and libjcccol has nothing like it.

## Consequences

The platform helpers are `static`, so the library exports only the `bas_*` and `jcc_gc_*` functions. `bas_malloc` and `bas_realloc` are the only helpers that several files share, and they have the `bas_` prefix. The exported names do not change, so JCC is not affected. A program that calls one string function now links all of `strings.o`. C code that included a header per function, such as `left.h`, must include `jccbas.h` instead. The history of a single function is harder to follow with `git log`, because the old files were merged. A new helper must go in the file that uses it, and must be `static` unless several files share it.
