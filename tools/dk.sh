#!/usr/bin/env bash
# Run a command inside this checkout's toolchain container.
#
#   tools/dk.sh <cmd> [args...]        e.g. tools/dk.sh python3 tools/x.py ; tools/dk.sh ninja
#   tools/dk.sh -i <cmd> [args...]     the same with stdin connected (needed for a heredoc or a pipe)
#   tools/dk.sh --build                build the image            tools/dk.sh --versions
#   tools/dk.sh --reset [--wipe]       remove this checkout's container (--wipe: its asm/ and build/ too)
#   tools/dk.sh --ps                   every container of this project
#
# How it is built, and why:
#  - Every checkout (the main folder and each .lanes/<N>) has ONE container that stays up,
#    so a call costs about 0.1 s instead of a container start each time.
#  - asm/ and build/ are Docker volumes, not shared folders: thousands of small files are
#    about 100 times faster there. They are therefore visible only from inside the container
#    (tools/dk.sh cat build/x.map), not to host tools.
#  - disc/ and tools/compilers/ exist once, in the main folder, and are mounted read-only
#    into the lanes.
#  - `ninja` and configure.py work in build/tree/, a copy of the source on the fast side that
#    tools/tree.py brings up to date first; verify.sh does the same.
#  - stdin is closed unless -i is given, and every command has a time limit, so that a
#    command that waits for input can never hang a lane.
#
# Env: DK_TIMEOUT seconds (default 900).
set -euo pipefail
export MSYS_NO_PATHCONV=1 MSYS2_ARG_CONV_EXCL='*'

IMAGE=re4-decomp-toolchain:latest
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd -P)"
common="$(cd "$ROOT" && cd "$(git rev-parse --git-common-dir)" && pwd -P)"
MAIN="$(dirname "$common")"
if [ "$ROOT" = "$MAIN" ]; then ID=main; else ID="lane-$(basename "$ROOT")"; fi
NAME="re4-$ID"
host() { if command -v cygpath >/dev/null 2>&1; then cygpath -m "$1"; else printf '%s\n' "$1"; fi; }

STDIN=()
case "${1:-}" in
ninja)      set -- python3 /work/tools/tree.py "$@" ;;      # the build works on its own copy of the source
--build)    shift; exec docker build -t "$IMAGE" -f "$(host "$ROOT/docker/Dockerfile")" "$@" "$(host "$ROOT/docker")" ;;
--ps)       exec docker ps -a --filter name='^re4-' --format '{{.Names}}\t{{.Status}}' ;;
--reset)    docker rm -f "$NAME" >/dev/null 2>&1 || true
            [ "${2:-}" = "--wipe" ] && { docker volume rm "$NAME-asm" "$NAME-build" >/dev/null 2>&1 || true; }
            echo "container $NAME removed"; exit 0 ;;
--versions) set -- cat /opt/toolchain-versions.txt ;;
-i)         shift; STDIN=(-i) ;;
-h|--help|"") sed -n '2,26p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
esac

start() {
    docker image inspect "$IMAGE" >/dev/null 2>&1 || { echo "dk.sh: no image - run: tools/dk.sh --build" >&2; exit 1; }
    mkdir -p "$MAIN/disc" "$MAIN/tools/compilers" "$ROOT/asm" "$ROOT/build"
    local args=(-d --init --name "$NAME" --cpu-shares=256 -w /work -v "$(host "$ROOT"):/work"
                -v "$NAME-asm:/work/asm" -v "$NAME-build:/work/build")
    if [ "$ID" != main ]; then
        mkdir -p "$ROOT/disc" "$ROOT/tools/compilers"
        args+=(-v "$(host "$MAIN/disc"):/work/disc:ro" -v "$(host "$MAIN/tools/compilers"):/work/tools/compilers:ro")
    fi
    # All containers of the project share the same cores; four stay free for the rest of the PC.
    local n; n="$(nproc)"; [ "$n" -gt 8 ] && args+=(--cpuset-cpus "0-$((n - 5))")
    docker run "${args[@]}" "$IMAGE" sleep infinity >/dev/null 2>&1 || true   # a second caller may have won the race
}
state="$(docker inspect -f '{{.State.Running}}' "$NAME" 2>/dev/null || true)"
if [ "$state" = false ]; then docker start "$NAME" >/dev/null; elif [ "$state" != true ]; then start; fi

WD=/work
cwd="$(pwd -P)"
case "$cwd/" in "$ROOT"/*) [ "${cwd#"$ROOT"/.lanes}" = "$cwd" ] && WD="/work${cwd#"$ROOT"}" ;; esac
exec docker exec ${STDIN[@]+"${STDIN[@]}"} -w "$WD" "$NAME" timeout -k 5 "${DK_TIMEOUT:-900}" "$@"
