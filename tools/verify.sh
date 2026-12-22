#!/usr/bin/env bash
# The full check of this checkout. Exit 0 only when everything holds.
#
#   tools/verify.sh            incremental: rules, configure, build, hashes, every C function
#   tools/verify.sh --clean    the same from an empty build/ (checkpoints, and the final proof)
#
# Prints "progress: ..." (from the build) and, last, "VERIFY PASS - files: <n> of 136 identical, ..."
# (which says what is not rebuilt yet) or "VERIFY FAIL - <why>".
# The expected hashes are config/checksums.sha1, written once from the disc by
# tools/extract.py. This script, that file and tools/land.sh are protected: a lane cannot
# land a change to them.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."
fail() { echo "VERIFY FAIL - $*"; exit 1; }
t0=$(date +%s)
tools/dk.sh python3 tools/check_rules.py || fail "code rules (see above)"
# The outputs go first: a link that fails must never leave an old, good file to be hashed.
if [ "${1:-}" = "--clean" ]; then tools/dk.sh bash -c 'find build -mindepth 1 -delete' || fail "could not empty build/"
else tools/dk.sh bash -c 'rm -rf build/out' ; fi
tools/dk.sh python3 configure.py || fail "configure.py"
tools/dk.sh ninja -k 20 || fail "the build"
# build/out/ mirrors disc/: every file listed in config/checksums.sha1 is hashed; the ones that cannot be
# rebuilt yet are in config/not_rebuilt.txt and are named on the last line, never passed over silently.
files="$(tools/dk.sh python3 tools/check_files.py)" || { echo "$files"; fail "a rebuilt file differs from the game's or is missing"; }
files="$(echo "$files" | tail -1)"
tools/dk.sh python3 tools/progress.py || fail "tools/progress.py (a function counted as C does not match, or the count is broken)"
echo "timing: $(( $(date +%s) - t0 )) s"
echo "VERIFY PASS - $files"
