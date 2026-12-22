#!/usr/bin/env python3
"""Turn a unit that is still assembly into a source file: src/<unit>.cpp with one INCLUDE_ASM line per function.

    tools/dk.sh python3 tools/newunit.py UNIT...

The build is the same after it (configure.py && ninja). Then every line is replaced by its function, one after the
other. Inline functions at the end of the unit (weak in the symbol table) and `_GLOBAL_$I$...` get lines
of their own too; they go when the class, or the static object, that makes the compiler write them is there.
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import deadstrip  # noqa: E402
import image as im  # noqa: E402
import split  # noqa: E402

ROOT = im.ROOT


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return 0
    split.split()
    with open(deadstrip.UNITS, encoding='utf-8') as f:
        units = json.load(f)
    names = {'func_%08X' % x: n for x, n in deadstrip.names()}
    weak = {s.name for s in im.load('main').symbols if s.kind == 'weak'}
    for u in a:
        p = os.path.join(ROOT, 'src', u + '.cpp')
        if u not in units or os.path.exists(p):
            print('%s: %s' % (u, 'src/%s.cpp exists' % u if u in units else 'no such unit in config/units.csv'))
            return 1
        w = ['#include "%s.h"' % u] if os.path.exists(os.path.join(ROOT, 'include', u + '.h')) else []
        w += ['#include "include_asm.h"', '']
        fs = [f[0] for f in units[u]['functions']]
        for i, n in enumerate(fs):
            if n in weak and i and fs[i - 1] not in weak:
                w.append('/* inline functions */')
            w += ['INCLUDE_ASM(%s);' % names.get(n, n), '']
        with open(p, 'w', encoding='utf-8', newline='\n') as f:
            f.write('\n'.join(w[:-1]) + '\n')
        print('src/%s.cpp: %d functions' % (u, len(fs)))
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
