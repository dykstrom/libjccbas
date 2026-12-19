# Release process

A release is a `v*` tag on a commit on `master` (or `main`). Pushing the tag triggers `.github/workflows/release.yml`. The workflow builds and tests the six platforms, runs `make dist` on each, and uploads the archives to a GitHub Release. Nobody needs Maven, a JDK or the `gh` CLI locally to release. The process is the same as libjcccol's.

The `VERSION` file at the repo root is the single source of truth for the version. Either the release script or a feature change bumps it, as described below. There is no `-SNAPSHOT` development version between releases.

## Cutting a release on macOS or Linux

Merge `dev` into `master`, then start from a clean tree on `master`:

```bash
make release NEW_VERSION=X.Y.Z         # tests, bumps VERSION, commits, tags. Does not push
git show HEAD && git tag -n1 vX.Y.Z    # review
git push --follow-tags origin master   # publish. This triggers release.yml
```

`scripts/release.sh` refuses to run off `master`/`main`, on a dirty working tree, on a version that is not `X.Y.Z`, or when the tag already exists locally or on `origin`. It then runs `make clean` and `make test`, and takes one of two paths, depending on `VERSION`:

- **`VERSION` differs from the target.** The script writes the file, commits `Release vX.Y.Z`, and tags. That commit is made on `master`. Merge `master` back into `dev` after the release.
- **`VERSION` already equals the target.** The script prints `VERSION already X.Y.Z — skipping bump commit` and creates only the tag. This happens when a feature change bumped `VERSION` and it reached `master` through `dev`.

To abort before pushing, run `git tag -d vX.Y.Z`. If the script created a bump commit, also run `git reset --hard HEAD~1`. Do not run the reset on the second path: there is no release commit, so the reset discards the last real commit instead. `release.sh` prints the right abort commands at the end of each run.

## Cutting a release on Windows

`release.sh` is bash and runs on macOS and Linux only. On Windows, run the same git steps by hand:

```bash
echo X.Y.Z > VERSION
git commit -am "Release vX.Y.Z"
git tag -a vX.Y.Z -m "Release vX.Y.Z"
git push --follow-tags
```

## The release workflow

`release.yml` has three jobs:

1. `verify-branch` fails the release unless the tag's commit is an ancestor of `origin/master` or `origin/main`.
2. `build-and-test` builds, tests and runs `make dist` on all six platforms in parallel. It keeps the archives for 90 days.
3. `create-release` creates the GitHub Release with the six archives:
   - `libjccbas-X.Y.Z-windows-x86_64.zip`
   - `libjccbas-X.Y.Z-windows-arm64.zip`
   - `libjccbas-X.Y.Z-macos-arm64.tar.gz`
   - `libjccbas-X.Y.Z-macos-x86_64.tar.gz`
   - `libjccbas-X.Y.Z-linux-x86_64.tar.gz`
   - `libjccbas-X.Y.Z-linux-arm64.tar.gz`

The archive contents are described in [`build-system.md`](build-system.md#dist-bundles).

## If the release workflow fails

Fix the problem on `master`, then delete the tag locally and on GitHub and cut the release again:

```bash
git tag -d vX.Y.Z
git push origin :refs/tags/vX.Y.Z
```

## Release notes

The `create-release` job writes the release notes. They hold a header, a What's Changed section that links the commit history, and Platform Support. They have no installation or usage steps, because JCC downloads the archive and extracts the library itself. The maintainer expands the notes by hand on the GitHub release page, after the release job has finished. The expanded notes replace What's Changed with these parts:

- A sentence that says whether the release is major or minor, which JCC issue it supports, and whether JCC must be updated to use it.
- The sections Breaking changes, New and Changed, with user-visible changes only. A section with nothing in it is left out.
- A link that compares the release with the previous tag, `compare/vA.B.C...vX.Y.Z`.

The notes of v4.0.0 and v4.1.0 follow this format.

## Version numbering

This project follows [Semantic Versioning](https://semver.org/):

- **MAJOR**: Incompatible API changes
- **MINOR**: New functionality, backwards compatible
- **PATCH**: Backwards compatible bug fixes
