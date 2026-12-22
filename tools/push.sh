#!/usr/bin/env bash
# Push `main` to the remote `origin` - the only way anything is pushed. Never forces.
# Without a remote it does nothing (the user decides if and where this repo is published).
# Last line: "PUSH: OK ..." | "PUSH: SKIPPED - no remote" (exit 0) | "PUSH: FAILED - <why>" (exit 1)
set -u
cd "$(dirname "${BASH_SOURCE[0]}")/.."; cd "$(git rev-parse --git-common-dir)/.."
no() { echo "PUSH: FAILED - $*"; exit 1; }
git remote get-url origin >/dev/null 2>&1 || { echo "PUSH: SKIPPED - no remote"; exit 0; }
[ -f .git/hooks/pre-push ] || no "the pre-push hook is missing (tools/check_personal.sh --install-hooks)"
out="$(GIT_TERMINAL_PROMPT=0 GCM_INTERACTIVE=never timeout 300 git push origin main 2>&1 </dev/null)"; rc=$?
echo "$out"
[ $rc -eq 0 ] && { echo "PUSH: OK $(git rev-parse --short main) is on origin/main"; exit 0; }
case "$out" in
*"PERSONAL CHECK FAIL"*) no "the personal check refused it; the commits are still local" ;;
*"non-fast-forward"*|*"fetch first"*|*"[rejected]"*) no "origin has commits this clone lacks; do NOT force - ask the user" ;;
esac
no "network or GitHub login; the commits are safe and the next push carries them"
