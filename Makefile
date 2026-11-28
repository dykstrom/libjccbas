# Makefile for libjccbas - JCC BASIC standard library
#
# Builds the static library build/libjccbas.a and its tests with Clang on
# macOS, Linux, and Windows (MSYS2). Clang targets the host platform and
# architecture; there is no cross-compilation.

# Compiler and tools. We use LLVM Clang by default on all platforms.
# Override from the command line (e.g., `make CC=clang-21`) or environment.
#
# The `origin` check is required because make pre-defines CC=cc and AR=ar as
# built-in implicit variables; a plain `CC ?= clang` would be a no-op and we'd
# silently end up with gcc on Linux.
ifeq ($(origin CC),default)
    CC := clang
endif
ifeq ($(origin AR),default)
    AR := ar
endif
RANLIB ?= ranlib

# Directories
SRC_DIR := src
INCLUDE_DIR := include
OBJ_DIR := obj
BUILD_DIR := build
TEST_DIR := tests

# Output
LIB_PATH := $(BUILD_DIR)/libjccbas.a

# Version (single source of truth: the VERSION file at the repo root).
# Bumped by scripts/release.sh as part of `make release`.
VERSION := $(shell cat VERSION 2>/dev/null || echo 0.0.0)

# Source files. Every .c file in src goes into the library.
SOURCES := $(wildcard $(SRC_DIR)/*.c)
OBJECTS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SOURCES))

# Compiler flags, the same as libjcccol's. -MMD -MP emits .d files alongside
# each .o as a side-effect of compilation, so header dependencies are tracked
# without a header list. -std=c11 makes glibc hide POSIX functions unless a
# .c file defines _POSIX_C_SOURCE (or _XOPEN_SOURCE) before its includes.
CFLAGS := -Wall -Wextra -Werror -std=c11 -O2 -I$(INCLUDE_DIR) -MMD -MP
LDLIBS :=
ARFLAGS := rcs

# Platform specifics. Executables get .exe on Windows (MSYS2/MinGW or native
# OS=Windows_NT), and the tests need libm on Linux. EXE is baked into the
# test-binary pattern rule below so make matches `build/test_core.exe`
# against `tests/test_core.c` without auto-appending a second .exe.
EXE :=
UNAME_S := $(shell uname -s)
ifneq (,$(findstring MINGW,$(UNAME_S)))
    EXE := .exe
endif
ifeq ($(OS),Windows_NT)
    EXE := .exe
endif
ifeq ($(UNAME_S),Linux)
    LDLIBS += -lm
endif

# Test files. Every .c file in tests becomes one test executable. Test
# objects live under obj/tests/ so tests/core.c would not collide with
# src/core.c at obj/core.o. tests/assert.h is found through the quoted
# #include, so tests/ is deliberately not on the include path, where it
# would shadow the system <assert.h>.
TEST_OBJ_DIR := $(OBJ_DIR)/tests
TEST_SOURCES := $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS := $(patsubst $(TEST_DIR)/%.c,$(TEST_OBJ_DIR)/%.o,$(TEST_SOURCES))
TEST_BINARIES := $(patsubst $(TEST_DIR)/%.c,$(BUILD_DIR)/%$(EXE),$(TEST_SOURCES))

# Dist target inputs (override from command line):
#   PLATFORM=<name>   — used in archive filename and stage directory,
#                       e.g. macos-arm64, linux-x86_64, windows-x86_64.
#   ARCHIVE=<format>  — "tar.gz" (default) or "zip".
DIST_DIR := dist
# Normalize uname -s to the names the GitHub Actions matrix uses
# (macos/linux/windows), so a local `make dist` matches the artifact names
# CI produces.
DIST_OS := $(shell uname -s | tr A-Z a-z)
ifeq ($(DIST_OS),darwin)
    DIST_OS := macos
endif
ifneq (,$(findstring mingw,$(DIST_OS)))
    DIST_OS := windows
endif
ifeq ($(OS),Windows_NT)
    DIST_OS := windows
endif
PLATFORM ?= $(DIST_OS)-$(shell uname -m)
ARCHIVE ?= tar.gz
# Archives are named libjccbas-<version>-<platform>.<ext>. JCC downloads
# them from GitHub Releases by this name, so it must not change.
DIST_NAME := libjccbas-$(VERSION)-$(PLATFORM)
DIST_STAGE := $(DIST_DIR)/$(DIST_NAME)

.PHONY: all clean test help dirs release version dist lint

.PRECIOUS: $(OBJ_DIR)/%.o $(TEST_OBJ_DIR)/%.o

# Default target: the library and all test executables
all: dirs $(LIB_PATH) $(TEST_BINARIES)

help:
	@echo "libjccbas - JCC BASIC standard library"
	@echo ""
	@echo "Available targets:"
	@echo "  all        - Build the library and the tests (default)"
	@echo "  test       - Build and run all tests"
	@echo "  lint       - Lint workflows (actionlint) and scripts (shellcheck) if installed"
	@echo "  dist       - Stage and archive a release bundle (PLATFORM=… ARCHIVE=tar.gz|zip)"
	@echo "  clean      - Remove all build artifacts"
	@echo "  version    - Print the current library version"
	@echo "  release    - Cut a release (requires NEW_VERSION=X.Y.Z; macOS/Linux only)"
	@echo "  help       - Show this help message"

# Create necessary directories
dirs:
	@mkdir -p $(OBJ_DIR) $(TEST_OBJ_DIR) $(BUILD_DIR)

# Build the static library
$(LIB_PATH): $(OBJECTS)
	@echo "Creating static library: $@"
	$(AR) $(ARFLAGS) $@ $^
	$(RANLIB) $@

# Compile source files to object files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@echo "Compiling: $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Compile test source files to object files. Kept separate from the link
# step so a test can grow to multiple translation units.
$(TEST_OBJ_DIR)/%.o: $(TEST_DIR)/%.c
	@echo "Compiling: $<"
	$(CC) $(CFLAGS) -c $< -o $@

# Link test executables. $(filter %.o,$^) lets additional helper objects
# join the link without picking up $(LIB_PATH) as an input file.
$(BUILD_DIR)/%$(EXE): $(TEST_OBJ_DIR)/%.o $(LIB_PATH)
	@echo "Linking test: $@"
	$(CC) $(filter %.o,$^) -L$(BUILD_DIR) -ljccbas -o $@ $(LDLIBS)

# Build and run all tests. The assertions in tests/assert.h print FAIL but
# do not set an exit code, so a test fails if it exits non-zero or if its
# output contains FAIL. All tests run, even after a failure. Output is
# captured, so tests that need a terminal on stdout skip themselves.
test: all
	@failed=""; \
	for test in $(TEST_BINARIES); do \
		echo "$$test"; \
		output=$$(./$$test 2>&1); \
		status=$$?; \
		echo "$$output"; \
		if [ $$status -ne 0 ] || echo "$$output" | grep -q FAIL; then \
			failed="$$failed $$test"; \
		fi; \
	done; \
	echo ""; \
	if [ -n "$$failed" ]; then \
		echo "Failed tests:$$failed"; \
		exit 1; \
	fi; \
	echo "All tests passed"

# Clean build artifacts
clean:
	rm -rf $(OBJ_DIR) $(BUILD_DIR) $(DIST_DIR)

# Stage and archive a release bundle. Used by .github/workflows to package
# per-platform tarballs/zips, so the layout is defined here (one place)
# rather than duplicated across workflow YAML.
#
# Layout produced under $(DIST_STAGE):
#   lib/libjccbas.a
#   include/jccbas.h
#   include/jccbas/*.h
#   README.md
#   LICENSE
#
# Only headers from include/ are copied, so the internal src/mem_util.h is
# never distributed.
dist: dirs lint $(LIB_PATH)
	@echo "Staging dist bundle: $(DIST_STAGE) (ARCHIVE=$(ARCHIVE))"
	rm -rf $(DIST_STAGE) $(DIST_STAGE).tar.gz $(DIST_STAGE).zip
	mkdir -p $(DIST_STAGE)/lib $(DIST_STAGE)/include/jccbas
	cp $(LIB_PATH) $(DIST_STAGE)/lib/
	cp $(INCLUDE_DIR)/jccbas.h $(DIST_STAGE)/include/
	cp $(INCLUDE_DIR)/jccbas/*.h $(DIST_STAGE)/include/jccbas/
	cp README.md LICENSE $(DIST_STAGE)/
ifeq ($(ARCHIVE),zip)
	cd $(DIST_DIR) && zip -r $(DIST_NAME).zip $(DIST_NAME)
else
	tar -czf $(DIST_STAGE).tar.gz -C $(DIST_DIR) $(DIST_NAME)
endif

# Optional lint pass. actionlint covers .github/workflows/ (and transitively
# runs shellcheck on workflow `run:` blocks if shellcheck is on PATH).
# shellcheck handles standalone scripts under scripts/. Both are gated on
# `command -v` so a contributor without the tools installed still gets a
# usable `make dist`; install with `brew install actionlint shellcheck`.
lint:
	@if command -v actionlint >/dev/null 2>&1; then \
		echo "Running actionlint..."; \
		actionlint; \
	else \
		echo "actionlint not installed — skipping (brew install actionlint)"; \
	fi
	@if command -v shellcheck >/dev/null 2>&1; then \
		echo "Running shellcheck..."; \
		shellcheck scripts/*.sh; \
	else \
		echo "shellcheck not installed — skipping (brew install shellcheck)"; \
	fi

# Print the current version (from the VERSION file)
version:
	@echo $(VERSION)

# Cut a release: run tests, bump VERSION, commit, and tag.
# Usage: make release NEW_VERSION=3.1.0
#
# The push (which triggers the CI release workflow) is left to the user; the
# script prints the exact `git push` invocation after creating the local
# commit and tag. The script is bash and targets macOS/Linux only; see the
# comment at the top of scripts/release.sh for the Windows steps.
release:
	@if [ -z "$(NEW_VERSION)" ]; then \
		echo "Usage: make release NEW_VERSION=X.Y.Z"; \
		exit 1; \
	fi
	./scripts/release.sh $(NEW_VERSION)

# Dependency tracking. .d files are produced as a side-effect of compilation
# via -MMD -MP in CFLAGS, so no dedicated rule is needed.
-include $(OBJECTS:.o=.d)
-include $(TEST_OBJECTS:.o=.d)
