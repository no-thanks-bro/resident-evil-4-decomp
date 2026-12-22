#!/usr/bin/env python3
"""Mechanical rules for src/ and include/ (tools/verify.sh runs this; protected file).

    python3 tools/check_rules.py [--list]

FAIL (nothing lands):
  - asm pasted into C: .word / .byte / .incbin, or a function whose body is only asm. Allowed:
    the INCLUDE_ASM / INCLUDE_RODATA macros, include/include_asm.h, and include/vu0*.h
    (inline helpers for the vector unit);
  - words of the working process (agent, batch, lane, parked, queue, scores in %): the code
    must read as if only the game existed, so that no clean-up is needed at the end;
  - addresses of the original kept as comments in bulk (dumps) and very large data arrays
    (game data belongs to the disc, not into the repo).
COUNT (reported, never silently): `FAKE` comments - code written only to match, which nobody
would have written like that. Every such place carries `/* FAKE: why */`.
"""
import os
import re
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
ASM_OK = re.compile(r"^include/(include_asm\.h|vu0\w*\.h|macro\.inc)$")
PROCESS = re.compile(r"\b(sub-?agents?|batch(es)? ?\d+|lane[ /]?\d+|parked|mis-?match(es)?|"
                     r"claude|opus|best \d+(\.\d+)?%|\d+(\.\d+)?% match)\b", re.I)
RAW = re.compile(r"\.(word|byte|half|dword|incbin)\b", re.I)
FAKE = re.compile(r"\bFAKE\b")


def comments(text):
    for m in re.finditer(r"/\*.*?\*/|//[^\n]*", text, re.S):
        yield text.count("\n", 0, m.start()) + 1, m.group(0)


def main():
    bad, fake = [], []
    for top in ("src", "include"):
        for d, _, files in os.walk(os.path.join(ROOT, top)):
            for f in sorted(files):
                if not f.endswith((".c", ".cpp", ".h", ".hpp", ".inc")):
                    continue
                p = os.path.join(d, f)
                rel = os.path.relpath(p, ROOT).replace(os.sep, "/")
                t = open(p, encoding="utf-8").read()
                if not ASM_OK.match(rel):
                    for i, line in enumerate(t.split("\n"), 1):
                        if RAW.search(line):
                            bad.append("%s:%d: raw asm data" % (rel, i))
                    for m in re.finditer(r"\)\s*\{\s*(__asm__|asm)\b[^;]*;\s*\}", t):
                        bad.append("%s:%d: a function that is only asm" % (rel, t.count("\n", 0, m.start()) + 1))
                for m in re.finditer(r"\{(\s*(0x[0-9A-Fa-f]+|-?\d+)\s*,){256,}", t):
                    bad.append("%s:%d: very large data array" % (rel, t.count("\n", 0, m.start()) + 1))
                for i, c in comments(t):
                    if PROCESS.search(c):
                        bad.append("%s:%d: a word of the working process in a comment" % (rel, i))
                    if FAKE.search(c):
                        fake.append("%s:%d" % (rel, i))
    for b in bad[:40]:
        print("RULE", b)
    if "--list" in sys.argv:
        print("\n".join(fake))
    print("rules: %d violations, %d FAKE places" % (len(bad), len(fake)))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
