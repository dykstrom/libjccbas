# 0006. Replace Maven with make dist and a release script

*2026-11-28*

## Context

libjccbas used Make to build and test, and Maven only to package and release. The Maven assembly plugin needed a profile and a descriptor for each of the six platforms. The Maven release plugin kept a `-SNAPSHOT` version in `pom.xml` and made two commits per release. CI installed a JDK and Maven only to put a C library in an archive. libjcccol packages with `make dist` and releases with `scripts/release.sh` and a `VERSION` file. ADR 0005 already grouped the source files like libjcccol. The alternative was to keep Maven and align only the source folders.

## Decision

We will use libjcccol's folder layout, its compiler flags, its `Makefile` targets `dist`, `lint`, `version` and `release`, a `VERSION` file, `scripts/release.sh` and its workflows. We will remove `pom.xml` and `main/assembly/`.

## Consequences

Building, packaging and releasing need only Clang, Make, bash and git. Both libraries now share one release process. Archive names do not change, so JCC still finds the archives. Inside the archive, the headers move from `inc/` to `include/`. JCC copies only `libjccbas.a`, so this does not affect it. Releases from Windows are manual, because `release.sh` is bash. The stricter flags `-Wextra -Werror -std=c11` required feature macros in the source files that call POSIX functions. The test runner still differs from libjcccol, because `tests/assert.h` does not set an exit code.
