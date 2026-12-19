# Module layout

The library has four modules. Three of them match libjcccol. [ADR 0005](../adr/0005-group-the-library-into-modules-like-libjcccol.md) records why.

| Module | Source | Public header | Tests |
|--------|--------|---------------|-------|
| core | `src/core.c` | `include/jccbas/core.h` | `tests/test_core.c` |
| strings | `src/strings.c` | `include/jccbas/strings.h` | `tests/test_strings.c` |
| GOSUB | `src/gosub.c` | `include/jccbas/gosub.h` | `tests/test_gosub.c` |
| GC | `src/jcc_gc.c` | `include/jccbas/jcc_gc.h` | `tests/test_jcc_gc.c` |

`include/jccbas.h` includes all four public headers.

- `core.c` holds the functions that use the keyboard, the screen, or the clock: INKEY$, POS, CSRLIN, DATE$, TIME$, TIMER and SLEEP. It also holds RANDOMIZE and RND. INKEY$, DATE$ and TIME$ return strings, but they live here so that the platform helpers they share with SLEEP and TIMER can be `static`.
- `strings.c` holds the other string functions, the conversions between numbers and strings, COMMAND$, and line input.
- `gosub.c` holds the GOSUB/RETURN stack. libjcccol has no counterpart.

## Function catalog

The library implements ~30 functions:

| Category | Functions |
|----------|-----------|
| String | CHR$, COMMAND$, INSTR, LCASE$, LEFT$, LTRIM$, MID$, RIGHT$, RTRIM$, SPACE$, STR$, STRING$, UCASE$ |
| Type conversion | MKD$, CVD, MKS$, CVS, MKI$, CVI, MKL$, CVL |
| Math | RANDOMIZE, RND |
| Formatting | HEX$, OCT$ |
| I/O | INKEY$ |
| Screen/cursor | POS, CSRLIN |
| System | DATE$, TIME$, SLEEP, TIMER |
| Control flow | GOSUB/RETURN stack management (`bas_gosub_push`, `bas_gosub_pop`, `bas_gosub_init`, `bas_gosub_depth`) |

JCC's LLVM backend generates some BASIC built-ins inline, so it does not call a library version of them. These built-ins are ASC, CDBL, CINT, FIX, INT, SGN, LBOUND, and UBOUND. Version 3.0.0 removed them from the library, see [#9](https://github.com/dykstrom/libjccbas/issues/9).

## Internal helpers

The platform helpers are `static` functions in `core.c`: `key_pressed`, `read_key`, `sleep_millis`, `system_time` and `cursor_position`. Each one has a Windows branch and a branch for macOS and Linux.

The only helpers that several files share are `bas_malloc` and `bas_realloc` in `src/mem_util.c`. Their header `src/mem_util.h` is internal and is never distributed. See [adding-functions.md](adding-functions.md#code-conventions).

## Special (non-intrinsic) functions

Some functions exist to support the compiler rather than to implement a BASIC intrinsic:

- **String concatenation** (`strings.c`): `bas_add_str_str` implements the `+` operator on strings. Called by generated code, not a BASIC intrinsic.
- **Writing in place** (`strings.c`): `bas_lset`, `bas_rset` and `bas_mid_set` implement assignment to fixed-length strings (`STRING * n`) and the LSET, RSET and MID$ statements. They write into a buffer that the caller passes in, and allocate nothing. See [public-api.md](public-api.md#functions-that-write-in-place).
- **Line input** (`strings.c`): `bas_read_line` reads a line from standard input, dynamically allocating memory for variable-length input and returning a null-terminated string. Used by the compiler to implement BASIC's INPUT statement.
- **GOSUB/RETURN stack** (`gosub.c`): runtime support for BASIC's GOSUB/RETURN control flow, called directly by LLVM IR the JCC compiler generates using `blockaddress` and `indirectbr` instructions. See [gosub.md](gosub.md).
- **GC support** (`jcc_gc.c`): the runtime garbage collector — a precise mark-and-sweep collector with compiler-managed roots (a shadow stack). Called by JCC-generated code, not a BASIC intrinsic. The `jcc_gc.h` API is fixed by [jcc#63](https://github.com/dykstrom/jcc/issues/63) §3.2; this is the canonical copy (libjcccol vendors an identical one). See [garbage-collection.md](garbage-collection.md).
