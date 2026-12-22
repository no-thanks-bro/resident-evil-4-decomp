#!/usr/bin/env python3
"""How much of the game is matching C. Prints two lines:

    progress: 22.338% of game code in matching C (494,816 / 2,215,120 bytes; 1489 / 4974 functions)
    apart: 4 / 12 functions that are as a whole vector unit code (312 / 1,308 bytes), not in the number above

The second one: the functions of config/vector_functions.csv. They stand in the source as one asm block
(tools/check_rules.py checks the list), so they are not C and count in neither side of the first line.

    tools/dk.sh python3 tools/progress.py [--done | --units]
      --done    the finished functions instead, one image:addr per line (copies too)
      --units   a table per unit instead

Counted: the rows of config/functions.csv (image,addr,size,name,unit,kind,dup_of) with kind `game`
and no dup_of, each once (the first image that has the function). It is done when a unit of the build
compiles it from C for that image and tools/try.py's comparison says MATCH.

What is C comes from build/manifest.json, written by configure.py:
    {"units": [{"src": "src/em10.cpp",            only units that are linked into the build
                "images": ["em10", "em11"],       every image this source is built for
                "functions": {"init_10": "em10:0x1f2b8"}}]}   optional: functions that no table
                                                  names under the name used in the source
Every function of such a unit's object counts, except those still included as assembly (the unit is
compiled with -DSKIP_ASM, which leaves them out), and except copies of inline functions whose place in
main is in another unit. Assembly sources never count.

Exit 1 when a function that is C does not match (named on stderr) or a table is missing.
"""
import collections
import concurrent.futures as cf
import csv
import hashlib
import importlib
import json
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "tools"))
VECTOR = os.path.join(ROOT, "config", "vector_functions.csv")
FUNCTIONS = os.path.join(ROOT, "config", "functions.csv")
MANIFEST = os.path.join(ROOT, "build", "manifest.json")
MEMO = os.path.join(ROOT, "build", "progress_cache.json")


def ref(image, addr):
    return "%s:0x%x" % (image, int(addr, 16) if isinstance(addr, str) else addr)


def tool_version():
    """Part of every key: what is compared, and how, is decided by the tools and the tables."""
    h = hashlib.sha1()
    for d, end in (("tools", ".py"), ("config", "")):
        for f in sorted(os.listdir(os.path.join(ROOT, d))):
            p = os.path.join(ROOT, d, f)
            if f.endswith(end) and os.path.isfile(p):
                with open(p, "rb") as fh:
                    h.update(f.encode() + b"\0" + hashlib.sha1(fh.read()).digest())
    return h.hexdigest()[:16]


def unit_range(src, _memo={}):
    """Where the code of a unit of main starts and ends."""
    if not _memo:
        import split
        _memo.update({u: d[".text"] for u, d in split.units()})
    return _memo.get(os.path.splitext(src)[0].split("/", 1)[-1], (0, 1 << 32))


def unit_result(job):
    """One source for one image -> (key, [[ref, matches, text]], [names without an original])."""
    src, image, names, memo, version = job
    T = importlib.import_module("try")
    import cc
    import objcmp
    path = os.path.join(ROOT, src)
    try:
        c = cc.compile(path, image=image, add=T.SKIP)
    except cc.CompileError as e:
        return None, [[src, False, "does not compile: %s" % str(e).split("\n")[0]]], []
    key = "%s %s %s %s" % (c.key, image, version, hashlib.sha1(json.dumps(names, sort_keys=True).encode()).hexdigest()[:8])
    if key in memo:
        return key, memo[key][0], memo[key][1]
    specs = ["%s@%s" % (n, r) for n, r in names.items() if r.split(":")[0] == image]
    _, res, _, errs = T.evaluate(path, specs, image, every=True)
    known = {r.name for r in res}
    lost = [n for n in objcmp.Obj(c.obj).funcs if n not in known]
    if image == "main":
        # a copy of an inline function that belongs to another unit is not in the build: tools/deadstrip.py
        # removes it, and checks that the unit has all its functions and no other
        a, e = unit_range(src)
        res, lost = [r for r in res if a <= r.addr < e], []
    out = [[ref(image, r.addr), r.match, "" if r.match else T.head(r)] for r in res]
    out += [[src, False, e] for e in errs]
    return key, out, lost


def collect(manifest, count_asm=False, memo_path=MEMO):
    """-> ({ref: unit source} of the matching C functions, [texts of misses], [functions without original])."""
    try:
        with open(memo_path) as f:
            memo = json.load(f)
    except (OSError, ValueError):
        memo = {}
    v = tool_version()
    jobs = [(u["src"], im, u.get("functions", {}), {}, v) for u in manifest["units"] for im in u["images"]
            if count_asm or not u["src"].endswith((".s", ".S"))]
    # keys need the preprocessor, so the memo goes along only with what belongs to the image
    by_image = collections.defaultdict(dict)
    for k, x in memo.items():
        by_image[k.split(" ")[1]][k] = x
    jobs = [(s, im, n, by_image[im], v) for s, im, n, _, v in jobs]
    if len(jobs) < 4:
        got = [unit_result(j) for j in jobs]
    else:
        with cf.ProcessPoolExecutor(min(12, os.cpu_count() or 1)) as ex:
            got = list(ex.map(unit_result, jobs))
    done, bad, lost, new = {}, [], [], {}
    for (src, *_), (key, res, un) in zip(jobs, got):
        if key:
            new[key] = [res, un]
        for r, ok, text in res:
            if ok:
                done[r] = src
            else:
                bad.append(text)
        lost += ["%s: %s" % (src, n) for n in un]
    if new != memo:
        os.makedirs(os.path.dirname(memo_path), exist_ok=True)
        with open(memo_path, "w") as f:
            json.dump(new, f)
    return done, bad, lost


def count(rows, done):
    """-> [done bytes, all bytes, done functions, all functions], {unit: the same four}."""
    tot, units = [0, 0, 0, 0], collections.defaultdict(lambda: [0, 0, 0, 0])
    for r in rows:
        if r["kind"] != "game" or r.get("dup_of"):
            continue
        n = int(r["size"], 0)
        for t in (tot, units[r.get("unit") or r["image"]]):
            t[1] += n
            t[3] += 1
            if ref(r["image"], r["addr"]) in done:
                t[0] += n
                t[2] += 1
    return tot, units


def line(t):
    return "progress: %.3f%% of game code in matching C (%s / %s bytes; %d / %d functions)" % (
        100.0 * t[0] / t[1] if t[1] else 0.0, format(t[0], ","), format(t[1], ","), t[2], t[3])


def split_vector(rows):
    """-> (the rows of C functions, the rows of the functions that are as a whole vector unit code)."""
    if not os.path.exists(VECTOR):
        return rows, []
    with open(VECTOR, newline="", encoding="utf-8") as f:
        v = {ref(r["image"], r["addr"]) for r in csv.DictReader(f)}
    both = [], []
    for r in rows:
        both[ref(r["image"], r["addr"]) in v].append(r)
    return both


def apart(t):
    return "apart: %d / %d functions that are as a whole vector unit code (%s / %s bytes), not in the number above" % (
        t[2], t[3], format(t[0], ","), format(t[1], ","))


def main():
    if len(sys.argv) > 1 and sys.argv[1] not in ("--done", "--units"):
        print(__doc__)
        return 0 if sys.argv[1] in ("-h", "--help") else 2
    for p in (FUNCTIONS, MANIFEST):
        if not os.path.exists(p):
            print("progress.py: %s is missing" % os.path.relpath(p, ROOT), file=sys.stderr)
            return 1
    with open(FUNCTIONS, newline="", encoding="utf-8") as f:
        rows = list(csv.DictReader(f))
    with open(MANIFEST, encoding="utf-8") as f:
        done, bad, lost = collect(json.load(f))
    rows, vector = split_vector(rows)
    tot, units = count(rows, done)
    if "--done" in sys.argv:
        print("\n".join(sorted(done)))
    elif "--units" in sys.argv:
        print("%-28s %9s %9s %11s %7s" % ("unit", "done", "bytes", "functions", ""))
        for u, t in sorted(units.items(), key=lambda x: (-x[1][0] / max(1, x[1][1]), x[0])):
            print("%-28s %9s %9s %5d/%-5d %6.2f%%" % (u, format(t[0], ","), format(t[1], ","), t[2], t[3], 100.0 * t[0] / max(1, t[1])))
    else:
        print(line(tot))
        print(apart(count(vector, done)[0]))
    for t in bad:
        print("C, but not matching: " + t, file=sys.stderr)
    for t in lost[:20]:
        print("no original known for " + t, file=sys.stderr)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
