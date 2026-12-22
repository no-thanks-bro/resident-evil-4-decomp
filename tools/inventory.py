#!/usr/bin/env python3
"""List every function of the game once, with what is known about it.

  inventory.py            write config/functions.csv and config/module_funcs.csv, print the summary
  inventory.py --summary  only the summary
  inventory.py em10       what em10 consists of: its functions with the first copy of each

config/functions.csv     image,addr,size,name,unit,kind,dup_of
  Every function of main, and of the modules only the DISTINCT ones: those whose masked code (the words
  with relocated fields cleared) occurs in no earlier image. dup_of = image:addr of the first function with
  the same masked code (only filled for main; a module's repeats are not listed here at all).
  unit is kept when the file is rewritten. kind is a first guess: lib = the ranges in LIB (compiler
  runtime, CRI ADX/Sofdec, cselib, the Sony libraries, newlib; in a module everything from __do_global_dtors
  on), asm = game code that looks hand-written (syscalls, or mostly VU0 instructions and no C++ name), game = rest.
config/module_funcs.csv  image,functions,runs
  One row for each module, its functions in address order as runs: '=5' = the next 5 functions are first
  copies (they are in functions.csv), 'em10:0x100+57' = the same code as the 57 consecutive functions of
  em10 that start at 0x100. This is about 20 times smaller than one row for each function. Library:
  module_functions(name) -> [(addr, 'image:addr' of the first copy)].
"""
import csv
import hashlib
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import image as im  # noqa: E402
import demangle as dm  # noqa: E402

FCSV = os.path.join(im.ROOT, 'config', 'functions.csv')
MCSV = os.path.join(im.ROOT, 'config', 'module_funcs.csv')
# library ranges of main, by the first and the last function of each (None = to the end of .text)
LIB = [('ENTRYPOINT', '_exit', 'start-up'), ('exit', '_fini', 'gcc runtime'),
       ('__do_global_dtors', '__muldi3', 'gcc runtime'), ('__muldi3', 'ahxsbf_mult_win15', 'gcc runtime and CRI ADX'),
       ('CseSetupThrd', None, 'cselib, Sony SDK, newlib, CRI Sofdec')]


def digest(img, f):
    return hashlib.md5(struct.pack('<%dI' % (f.size // 4), *img.masked(f))).digest()


def is_vu0(w):
    return w >> 26 in (18, 54, 62)


def kinds(img):
    """addr -> kind for every function of an image."""
    if img.name == 'main':
        rg = [(img.func(a).addr, img.func(b).addr + img.func(b).size if b else 1 << 32) for a, b, _ in LIB]
    else:
        d = img.func('__do_global_dtors')
        rg = [(d.addr, 1 << 32)] if d else []
    out = {}
    for f in img.funcs:
        if any(a <= f.addr < b for a, b in rg):
            out[f.addr] = 'lib'
            continue
        ws = struct.unpack_from('<%dI' % (f.size // 4), img.data, f.addr - img.bias)
        vu = sum(map(is_vu0, ws))
        hand = any(w & 0xFC00003F == 0x0C or w in (0x42000018, 0x42000038, 0x42000039) for w in ws)
        out[f.addr] = 'asm' if hand or (vu * 2 > len(ws) and not dm.parse(f.name)) else 'game'
    return out


def scan():
    """[(image, [(func, digest, ref of the first copy, kind)])] in image order."""
    first, out = {}, []
    for n in im.names():
        img = im.load(n)
        k, rows = kinds(img), []
        for f in img.funcs:
            h = digest(img, f)
            r = first.setdefault(h, (f.ref, k[f.addr]))
            rows.append((f, h, r[0], k[f.addr] if n == 'main' else r[1]))
        out.append((n, rows))
    return out


def runs(data):
    """The compact form of every module."""
    where, seqs, out = {}, {}, []
    for n, rows in data:
        hs, fs = [r[1] for r in rows], [r[0] for r in rows]
        seqs[n], seen = (hs, fs), set()

        def note(p, q):
            for x in range(p, q):
                if hs[x] not in seen:
                    where.setdefault(hs[x], []).append((n, x))
                    seen.add(hs[x])
        if n != 'main':
            i, toks = 0, []
            while i < len(hs):
                if rows[i][2] == rows[i][0].ref:
                    j = i
                    while j < len(hs) and rows[j][2] == rows[j][0].ref:
                        j += 1
                    toks.append('=%d' % (j - i))
                    note(i, j)
                else:
                    best = (0, None)
                    for m, p in where[hs[i]][:200]:
                        s, j = seqs[m][0], 0
                        while i + j < len(hs) and p + j < len(s) and s[p + j] == hs[i + j] and \
                                rows[i + j][2] != rows[i + j][0].ref and (m != n or p + j < i):
                            j += 1
                        if j > best[0]:
                            best = (j, '%s+%d' % (seqs[m][1][p].ref, j))
                    j = i + best[0]
                    toks.append(best[1])
                    note(i, j)
                i = j
            out.append((n, len(hs), ' '.join(toks)))
        note(0, len(hs))
    return out


def module_functions(name, _memo={}):
    """[(addr, first copy)] of a module, from the two CSV files and image.py."""
    if not _memo:
        with open(MCSV, newline='') as f:
            _memo['rows'] = {r['image']: r['runs'].split() for r in csv.DictReader(f)}
        with open(FCSV, newline='') as f:
            _memo['main'] = [(int(r['addr'], 16), r['dup_of'] or 'main:' + r['addr'])
                             for r in csv.DictReader(f) if r['image'] == 'main']
    if name in _memo:
        return _memo[name]
    out, fs = [], im.load(name).funcs
    for t in _memo['rows'][name]:
        if t[0] == '=':
            out += [(f.addr, f.ref) for f in fs[len(out):len(out) + int(t[1:])]]
        else:
            ref, n = t.split('+')
            m, a = ref.split(':')
            src = out if m == name else module_functions(m)
            p = next(i for i, x in enumerate(src) if x[0] == int(a, 16))
            out += [(f.addr, s[1]) for f, s in zip(fs[len(out):], src[p:p + int(n)])]
    _memo[name] = out
    return out


def write(data):
    units = {}
    if os.path.exists(FCSV):
        with open(FCSV, newline='') as f:
            units = {(r['image'], r['addr']): (r['unit'], r['kind']) for r in csv.DictReader(f)}
    with open(FCSV, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['image', 'addr', 'size', 'name', 'unit', 'kind', 'dup_of'])
        for n, rows in data:
            for fn, _, ref, kind in rows:
                own = ref == fn.ref
                if n == 'main' or own:
                    a = '0x%x' % fn.addr
                    w.writerow([n, a, fn.size, fn.name, units.get((n, a), ('', ''))[0], kind, '' if own else ref])
    with open(MCSV, 'w', newline='') as f:
        w = csv.writer(f, lineterminator='\n')
        w.writerow(['image', 'functions', 'runs'])
        w.writerows(runs(data))


def summary(data):
    tot, big, vu = {}, [], {}
    print('%-9s %6s %9s %6s %8s %9s %8s' % ('image', 'funcs', 'bytes', 'named', 'distinct', 'dist.byt', 'dist.game'))
    show, rest = [], [0] * 6
    alias = {}
    for n, rows in data:
        for f, h, ref, k in rows:
            if f.named:
                alias.setdefault(h, f.name)
    gained = 0
    for n, rows in data:
        d = [r for r in rows if r[2] == r[0].ref]
        line = [len(rows), sum(r[0].size for r in rows), sum(r[0].named for r in rows), len(d),
                sum(r[0].size for r in d), sum(r[0].size for r in d if r[3] != 'lib')]
        show.append((n, line))
        img = im.load(n)
        for f, h, ref, k in rows:
            if n == 'main' and not f.named and h in alias and f.size >= 32:
                gained += 1
            g = 'main' if n == 'main' else 'modules'
            t = tot.setdefault((g, k), [0, 0, 0, 0, 0])
            t[0] += 1
            t[1] += f.size
            if ref == f.ref:
                t[2] += 1
                t[3] += f.size
                t[4] += f.named or h in alias
                if k != 'lib':
                    if f.size > 4000:
                        big.append(f)
                    c = sum(map(is_vu0, struct.unpack_from('<%dI' % (f.size // 4), img.data, f.addr - img.bias)))
                    if c:
                        v = vu.setdefault(g, [0, 0])
                        v[0] += 1
                        v[1] += f.size
    show.sort(key=lambda x: -x[1][5])
    for n, l in show[:16]:
        print('%-9s %6d %9d %5d%% %8d %9d %8d' % (n, l[0], l[1], 100 * l[2] // l[0], l[3], l[4], l[5]))
    for n, l in show[16:]:
        rest = [x + y for x, y in zip(rest, l)]
    print('%-9s %6d %9d %5d%% %8d %9d %8d' % ('%d others' % len(show[16:]), rest[0], rest[1],
                                             100 * rest[2] // rest[0], *rest[3:]))
    print('\n%-14s %7s %9s | distinct %6s %9s %6s' % ('', 'funcs', 'bytes', 'funcs', 'bytes', 'named'))
    for (g, k), t in sorted(tot.items()):
        print('%-8s %-5s %7d %9d | %15d %9d %5d%%' % (g, k, t[0], t[1], t[2], t[3], 100 * t[4] // max(t[2], 1)))
    s = {g: sum(t[3] for (x, k), t in tot.items() if x == g and k != 'lib') for g in ('main', 'modules')}
    print('distinct game bytes: main %d + modules %d = %d' % (s['main'], s['modules'], sum(s.values())))
    print('unnamed functions of main that have a named copy in a module (32 bytes or more): %d' % gained)
    print('distinct game functions with VU0 instructions: %s' % ', '.join(
        '%s %d (%d bytes)' % (g, *v) for g, v in vu.items()))
    big.sort(key=lambda f: -f.size)
    print('distinct game functions over 1,000 instructions: %d, %d bytes; the biggest:' % (
        len(big), sum(f.size for f in big)))
    for f in big[:12]:
        print('  %-14s %6d instructions  %s' % (f.ref, f.size // 4, f.demangled[:70]))


def main(a):
    if a and a[0] in ('-h', '--help'):
        print(__doc__)
        return
    if a and not a[0].startswith('-'):
        img = im.load(a[0])
        for addr, ref in module_functions(a[0]):
            f = img.func(addr)
            print('0x%06x %6d %-16s %s' % (addr, f.size, '' if ref == f.ref else ref, f.demangled))
        return
    data = scan()
    if '--summary' not in a:
        write(data)
        for n, rows in data[1:]:                          # the compact file must give back every function
            assert [r[2] for r in rows] == [x[1] for x in module_functions(n)], n
    summary(data)


if __name__ == '__main__':
    main(sys.argv[1:])
