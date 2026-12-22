#!/usr/bin/env bash
# The full check of this checkout. Exit 0 only when everything holds.
#
#   tools/verify.sh            incremental: rules, configure, build, hashes, every C function
#   tools/verify.sh --clean    the same from an empty build/ (checkpoints, and the final proof)
#
# Prints "progress: ..." (from the build) and, last, "VERIFY PASS - files: <n> of 136 identical, ..."
# (which says what is not rebuilt yet) or "VERIFY FAIL - <why>".
# The whole check runs in build/tree/, a copy of this checkout made at the start (tools/tree.py: every file
# compared by content), so an edit during the check does not mix two states.
# The expected hashes are config/checksums.sha1, written once from the disc by
# tools/extract.py. This script, that file and tools/land.sh are protected: a lane cannot
# land a change to them.
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."
fail() { echo "VERIFY FAIL - $*"; exit 1; }
if [ "${1:-}" != --inside ]; then
    export DK_TIMEOUT="${DK_TIMEOUT:-1800}"
    case "${1:-}" in
    "")      out="$(tools/dk.sh python3 tools/tree.py bash tools/verify.sh --inside 2>&1)"; rc=$? ;;
    --clean) out="$(tools/dk.sh python3 tools/tree.py --clean bash tools/verify.sh --inside 2>&1)"; rc=$? ;;
    *)       fail "unknown option $1" ;;
    esac
    echo "$out"
    last="$(echo "$out" | tail -1)"
    [ $rc -eq 0 ] && case "$last" in "VERIFY PASS - "*) exit 0 ;; esac
    case "$last" in "VERIFY FAIL - "*) exit 1 ;; esac
    fail "the check did not come to its end (exit $rc)"
fi

[ "$(pwd -P)" = /work/build/tree ] || fail "--inside is only for this script itself"
t0=$(date +%s)
python3 tools/check_rules.py || fail "code rules (see above)"
# The outputs go first: a link that fails must never leave an old, good file to be hashed.
rm -rf build/out || fail "could not empty build/out"
python3 configure.py || fail "configure.py"
ninja -k 20 >build/ninja.log 2>&1 || { grep -v '^\[' build/ninja.log | tail -60; fail "the build"; }
tail -1 build/ninja.log
# build/out/ mirrors disc/: every file listed in config/checksums.sha1 is hashed; the ones that cannot be
# rebuilt yet are in config/not_rebuilt.txt and are named on the last line, never passed over silently.
files="$(python3 tools/check_files.py)" || { echo "$files"; fail "a rebuilt file differs from the game's or is missing"; }
files="$(echo "$files" | tail -1)"
python3 tools/progress.py || fail "tools/progress.py (a function counted as C does not match, or the count is broken)"
echo "timing: $(( $(date +%s) - t0 )) s"
echo "VERIFY PASS - $files"
