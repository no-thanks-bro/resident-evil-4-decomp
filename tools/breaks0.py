#!/usr/bin/env python3
"""Where the `break;` statements of a function compiled without optimisation stand.

    tools/dk.sh python3 tools/breaks0.py 0x2bcd8 0x2cce0      addresses in em40 (--image for another one)
    tools/dk.sh python3 tools/breaks0.py 0x2bcd8 --all        with the conditional branches

One line for each unconditional `b`: its offset, its target, the last call or store before it. Without
optimisation each `break;`, `return;` and the end of each branch in front of an `else` has a `b` of its own:
  -> end of the switch, after a call or store     a `break;` inside an `if`, after that statement
  -> end of the switch, after a branch            the `break;` that ends the case, or `if (x) { break; }`
  -> a place nearby                               the end of a branch that has an `else`, or of an inner switch
"""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def rows(name):
    text = subprocess.run([sys.executable, os.path.join(ROOT, "tools", "funcasm.py"), name],
                          capture_output=True, text=True, check=True).stdout
    offset, out = 0, []
    for line in text.splitlines():
        if re.match(r"^ {4,5}[a-z]", line):
            out.append((offset, line.strip()))
            offset += 4
        elif line.startswith(".L"):
            out.append((offset, line.strip()))
    return out


def show(name, everything):
    code = rows(name)
    label = {line[:-1]: offset for offset, line in code if line.startswith(".L")}
    last = ""
    print("== " + name)
    for offset, line in code:
        m = re.match(r"jal\s+(\S+)", line)
        if m:
            last = "call " + m.group(1).split("__")[0]
        m = re.match(r"(sw|sb|sh|swc1)\s+\S+ (\S+)", line)
        if m:
            last = "store " + m.group(2)
        m = re.match(r"(b\w*)\s.*?(\.L\w+)$", line)
        if m and m.group(2) in label:
            if m.group(1) == "b" or everything:
                print("%5X %-5s -> %4X  after %s" % (offset, m.group(1), label[m.group(2)], last))
            last = "branch"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("address", nargs="+")
    ap.add_argument("--image", default="em40")
    ap.add_argument("--all", action="store_true")
    args = ap.parse_args()
    for address in args.address:
        show(args.image + ":" + address, args.all)


if __name__ == "__main__":
    main()
