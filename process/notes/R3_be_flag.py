#!/usr/bin/env python3
"""The bits of be_flag become the names that the headers have for them, by the class of the object.

    tools/dk.sh python3 process/notes/R3_be_flag.py [FILE...]      changes these files, or all of src/ and include/
        --skip NAME,NAME    leave these out        --left    only say which numbers are left

The class of every use comes from the compiler, as in tools/members.py. Bits without a name stay a number.
"""
import collections
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, "tools"))
import members  # noqa: E402

UNIT = {0x1: "BE_ALIVE", 0x200: "BE_DIE", 0x400: "BE_DIE_NOW"}
MODEL = {**UNIT, 0x2: "BE_TRANS", 0x4: "BE_MODEL", 0x8: "BE_ADD_COLOR", 0x10: "BE_FOOT_SHADOW", 0x20: "BE_MOVE",
         0x800: "BE_NO_SUSPEND", 0x1000: "BE_NO_CLIP", 0x2000: "BE_PARTS_ARRAY", 0x8000: "BE_NO_LIGHT", 0x10000: "BE_NO_ITEM",
         0x20000: "BE_FLAT_COLOR", 0x100000: "BE_CARRIED", 0x200000: "BE_CLOTH_RESET", 0x08000000: "BE_TRANS_2ND",
         0x10000000: "BE_NO_AIM", 0x20000000: "BE_RIDE", 0x40000000: "BE_NO_OFFSET_MAT"}
LIGHT = {**UNIT, 0x2: "LIGHT_BE_TRANS", 0x4: "LIGHT_BE_SCR"}
# the class that declares be_flag, or a class between it and the object: the nearest one counts
NAMES = {
    "cUnit": UNIT, "cModel": MODEL, "cLight": LIGHT, "cLightWork": LIGHT,
    "cModelInfo": {**UNIT, 0x2: "INFO_BE_SHAPE", 0x8: "INFO_BE_TRANS", 0x40: "INFO_BE_TRANS_2ND"},
    "ID_UNIT": {0x1: "ID_BE_ALIVE", 0x2: "ID_BE_NEW", 0x4: "ID_BE_MOVE", 0x8: "ID_BE_TRANS"},
    "cEsp": {0x1: "ESP_BE_ALIVE"},
    "cEspgen": {0x1: "GEN_BE_ALIVE", 0x2: "GEN_BE_DIE"},
    "Cloth": {0x1: "CLOTH_BE_ALIVE", 0x20: "CLOTH_BE_TRANS"},
    "cDataUnit": {0x1: "DATA_BE_ALIVE", 0x2: "DATA_BE_ALLOC"},
    "CameraControl": {0x1: "CAM_BE_ALIVE", 0x4: "CAM_BE_STOP"},
}
NUM = r"(?:0x[0-9A-Fa-f]+|\d+)\b"
LEFT = collections.Counter()


def names(n, table, cls, group):
    """The number as names joined with `|`, what is left of it as a number behind them."""
    if n == 0:
        return None
    if cls == "ID_UNIT" and n == 0xFF:
        return "ID_BE_FREE"
    out = []
    for bit in sorted(table):
        if n & bit:
            out.append(table[bit])
            n &= ~bit
    if n:
        LEFT[cls, "0x%X" % n] += 1
    if not out:
        return None
    if n:
        out.append("0x%X" % n)
    return out[0] if len(out) == 1 else "(%s)" % " | ".join(out) if group else " | ".join(out)


def convert(tail, table, cls):
    """The text behind a use of be_flag, with names."""
    m = re.match(r"(\s*(\|=|&=|==|!=|=|&(?!&))\s*(?:\w+ \| )?)(~?)(%s)" % NUM, tail)
    if not m:
        return tail
    new = names(int(m[4], 0), table, cls, bool(m[3]) or m[2] in ("&", "==", "!="))
    rest = tail[m.end():]
    c = re.match(r"(\) (?:==|!=) )(%s)" % NUM, rest)            # (be_flag & 0x3) != 0x3
    if c and new and m[2] == "&":
        r = names(int(c[2], 0), table, cls, True)
        rest = c[1] + r + rest[c.end():] if r else rest
    return m[1] + m[3] + (new or m[4]) + rest


def table_of(cls, types, path):
    todo = [cls.split("::")[-1]]
    while todo:
        n = todo.pop(0)
        if n in NAMES:
            return n
        for k in types.keys(n, path) or types.keys(n):
            todo += types.bases[k]
    return None


def main():
    args = sys.argv[1:]
    dry = "--left" in args and not args.remove("--left")
    skip = []
    if "--skip" in args:
        i = args.index("--skip")
        skip = args[i + 1].split(",")
        del args[i:i + 2]
    texts = members.load()
    types = members.Types(texts)
    real = types.owner
    types.owner = lambda c, name, path: ("raw", table_of(c, types, path) or c) if real(c, name, path) else None
    uses, lost, _ = members.resolve(texts, types, "be_flag")
    # the templates of manager.h see units of several classes
    uses += [members.Use(p, a, n, ("raw", "cUnit")) for p, a, n, _ in lost if p == "include/manager.h"]
    for p, a, _, why in (x for x in lost if x[0] != "include/manager.h"):
        print("LOOK %s:%d %s" % (p, texts[p].count("\n", 0, a) + 1, why))
    by = collections.defaultdict(list)
    for u in uses:
        by[u.path].append(u)
    for p, us in sorted(by.items()):
        if args and p not in args or os.path.basename(p).split(".")[0] in skip:
            continue
        t = texts[p]
        for u in sorted(us, key=lambda u: -u.pos):
            cls = u.owner[1]
            if cls not in NAMES:
                LEFT[cls, "no names"] += 1
                continue
            e = u.pos + len("be_flag")
            line = t.find("\n", e)
            t = t[:e] + convert(t[e:line], NAMES[cls], cls) + t[line:]
        t = re.sub(r"(\bsetBeFlag\()(%s)" % NUM, lambda m: m[1] + (names(int(m[2], 0), MODEL, "cModel", False) or m[2]), t)
        if t != texts[p] and not dry:
            with open(os.path.join(ROOT, p), "w", encoding="utf-8", newline="") as f:
                f.write(t)
    for k, n in sorted(LEFT.items()):
        print("left: %-16s %-12s %d" % (*k, n))


main()
