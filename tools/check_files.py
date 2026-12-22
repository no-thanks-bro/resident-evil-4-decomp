#!/usr/bin/env python3
"""Compare the rebuilt files (build/out/) with the game's: config/checksums.sha1, all 136 of them.

    tools/dk.sh python3 tools/check_files.py

A file must have the game's hash. One that is missing is an error too, unless config/not_rebuilt.txt
lists it: then it is reported as not rebuilt. For a wrong file the first different places are shown
with their unit and symbol. Last line: "files: 1 of 136 identical, 135 NOT REBUILT YET (modules/*.rel)".
Exit 0 only when nothing is wrong.
"""
import bisect
import fnmatch
import hashlib
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
OUT = os.path.join(ROOT, 'build', 'out')
sys.path.insert(0, os.path.join(ROOT, 'tools'))


def show(name):
    """Where a wrong file differs."""
    with open(os.path.join(OUT, name), 'rb') as f:
        new = f.read()
    with open(os.path.join(ROOT, 'disc', name), 'rb') as f:
        old = f.read()
    if len(new) != len(old):
        print('  %s: %d bytes, the original has %d' % (name, len(new), len(old)))
    diff = [i for i in range(0, min(len(new), len(old)), 4) if new[i:i + 4] != old[i:i + 4]]
    print('  %s: %d different words' % (name, len(diff)))
    if name != 'SLUS_211.34':
        print('  first at ' + ', '.join('0x%x' % i for i in diff[:8]))
        return
    import image
    import split
    m = image.load('main')
    starts = sorted((r[0], u, s) for u, d in split.units() for s, r in d.items())
    last = shown = None
    for i in diff:
        a = i + m.bias
        s = m.section(a)
        k = bisect.bisect_right(starts, (a, '~')) - 1
        unit = starts[k][1] if s and s != '.sndata' and k >= 0 else '-'
        key = (unit, s, m.label(a).split('+')[0])
        if key != last:
            last, shown = key, (shown or 0) + 1
            if shown > 12:
                print('    ...')
                break
            print('    0x%08X  %s %s  %s  is %s, should be %s' % (
                a, unit, s or 'file 0x%x' % i, m.label(a), new[i:i + 4][::-1].hex(), old[i:i + 4][::-1].hex()))


def main():
    if len(sys.argv) > 1:
        print(__doc__)
        return 0
    with open(os.path.join(ROOT, 'config', 'checksums.sha1')) as f:
        want = [line.split() for line in f if line.strip()]
    with open(os.path.join(ROOT, 'config', 'not_rebuilt.txt')) as f:
        todo = [x.strip() for x in f if x.strip() and not x.startswith('#')]
    good, wrong, open_ = 0, 0, []
    for sha, name in want:
        p, pat = os.path.join(OUT, name), next((t for t in todo if fnmatch.fnmatch(name, t)), None)
        if not os.path.exists(p):
            if pat:
                open_.append(pat)
            else:
                wrong += 1
                print('MISSING ' + name)
            continue
        with open(p, 'rb') as f:
            same = hashlib.sha1(f.read()).hexdigest() == sha
        if pat:
            wrong += 1
            print('config/not_rebuilt.txt: %s is rebuilt now, take it out' % name)
        elif same:
            good += 1
        else:
            wrong += 1
            print('WRONG ' + name)
            show(name)
    for t in todo:
        if t not in open_:
            wrong += 1
            print('config/not_rebuilt.txt: "%s" names no missing file, take it out' % t)
    if good + wrong + len(open_) < len(want):
        wrong += 1
    print('files: %d of %d identical%s%s' % (
        good, len(want), ', %d WRONG' % wrong if wrong else '',
        ', %d NOT REBUILT YET (%s)' % (len(open_), ' '.join(sorted(set(open_)))) if open_ else ''))
    return 1 if wrong else 0


if __name__ == '__main__':
    sys.exit(main())
