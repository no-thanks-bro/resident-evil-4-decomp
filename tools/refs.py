#!/usr/bin/env python3
"""Who calls, reads or points to a function or a data address, over every image.

  refs.py X                 users of X: a mangled or demangled name, an address of main (0x...), em10:0x...
  refs.py X --from          the other direction: what the function X calls and reads
  refs.py --strings [RE] [--image em10]   strings with their users (main by default)
  refs.py --ctors [--image em10|all]      static constructors and destructors in the order of the lists
  refs.py --units [--csv]   proposed source files of main, with the evidence for each start

Users in modules are given for the first copy of a function only; '(+N copies)' counts the modules that
hold the same code. Users of main addresses inside a named object are found by address: 0x3ca1e8 is
shown as CamCtrl+0x8, and `refs.py CamCtrl` lists the users of every address up to the next symbol
(sizes are not known). main is linked, so its references are recovered (see image.py).

--units: in GCC 2.9x every object holds its functions in source order, then its weak ones (inline
functions, implicit members, each only in the first object that needs it), then _GLOBAL_$I$ / $D$. So a
new file starts for sure ('hard') after $D$ (or $I$), and where weak functions are followed by an
ordinary one. 'soft' starts are guesses: a change of class or name family, allowed only where no static
function and no literal is shared across the place; 'dup' means that a string literal occurs twice around
it, which one file would not have. Two files without any of this between them stay joined, and one
file may be split at a soft start.
"""
import bisect
import collections
import os
import pickle
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import demangle as dm  # noqa: E402
import image as im  # noqa: E402

PK = os.path.join(im.ROOT, 'build', 'refs.pkl')
SHORT = {0: 'lo', 1: 'hi', 2: 'call', 3: 'pointer', 7: 'gp'}
READ = {32: 'read', 33: 'read', 34: 'read', 35: 'read', 36: 'read', 37: 'read', 39: 'read', 49: 'read', 55: 'read',
        30: 'read', 54: 'read', 40: 'write', 41: 'write', 43: 'write', 57: 'write', 63: 'write', 31: 'write',
        62: 'write', 9: 'address', 2: 'jump', 3: 'call'}


def build():
    """main address -> [(image, address of the word, how)], from the first copies and all module data."""
    import inventory
    main, idx, copies, missing = im.load('main'), {}, collections.Counter(), {}
    for n, rows in inventory.scan():
        img = im.load(n)
        text = img.sections['.text']
        own = [(f.addr, f.addr + f.size) for f, _, ref, _ in rows if ref == f.ref or n == 'main']
        st = [a for a, _ in own]
        for f, _, ref, _ in rows:
            if ref != f.ref:
                copies[ref] += 1
        for a, (t, tgt, add) in img.reloc_at.items():
            if t == 1:
                continue
            if n != 'main':
                if not isinstance(tgt, str):
                    continue
                s = main._sn.get(tgt)
                if s is None:
                    missing.setdefault(tgt, []).append((n, a))
                    continue
                tgt = s.addr + (add if add < 0x80000000 else add - (1 << 32))
            if text[0] <= a < text[1]:
                i = bisect.bisect_right(st, a) - 1
                if i < 0 or a >= own[i][1]:
                    continue
                how = READ.get(img.word(a) >> 26, SHORT[t])
            else:
                how = 'pointer'
            idx.setdefault(tgt, []).append((n, a, how))
    d = {'key': key(), 'idx': idx, 'copies': dict(copies), 'missing': missing}
    os.makedirs(os.path.dirname(PK), exist_ok=True)
    tmp = PK + '.%d' % os.getpid()
    with open(tmp, 'wb') as f:
        pickle.dump(d, f, 4)
    os.replace(tmp, PK)
    return d


def key():
    p = os.path.dirname(os.path.abspath(__file__))
    return tuple(int(os.stat(os.path.join(p, x)).st_mtime) for x in ('image.py', 'inventory.py', 'refs.py'))


def index():
    try:
        with open(PK, 'rb') as f:
            d = pickle.load(f)
        if d['key'] == key():
            return d
    except (OSError, KeyError, EOFError, pickle.PickleError):
        pass
    return build()


def local_index(img):
    """address -> [(address of the word, how)] inside one image."""
    out = {}
    lo, hi = img.sections['.text']
    for a, (t, tgt, add) in img.reloc_at.items():
        if t != 1 and isinstance(tgt, int):
            out.setdefault(tgt, []).append((a, READ.get(img.word(a) >> 26, SHORT[t]) if lo <= a < hi else 'pointer'))
    return out


def print_users(rows, copies, base=None):
    """rows: (image, word address, how, target address)"""
    grp = collections.OrderedDict()
    for n, a, how, t in sorted(rows, key=lambda r: (r[0] != 'main', r[0], r[1])):
        img = im.load(n)
        f = img.in_func(a)
        k = (n, f.addr if f else a)
        grp.setdefault(k, (f, img, collections.OrderedDict()))[2].setdefault(
            how + ('+0x%x' % (t - base) if base is not None and t != base else ''), []).append(a)
    for (n, a), (f, img, hs) in grp.items():
        c = copies.get('%s:0x%x' % (n, a), 0)
        print('  %-15s %-46s %s%s' % ('%s:0x%x' % (n, a), (f.demangled if f else img.label(a) + ' (data)')[:46],
                                      ', '.join(h + (' x%d' % len(v) if len(v) > 1 else '') for h, v in hs.items()),
                                      '  (+%d copies)' % c if c else ''))
    print('%d users' % len(grp))


def users(x):
    d = index()
    m = im.load('main')
    img, addr = m, None
    mo = re.fullmatch(r'(\w+):(.+)', x) if '::' not in x else None
    if mo and mo.group(1) in im.names():
        img, x = im.load(mo.group(1)), mo.group(2)
    if re.fullmatch(r'0x[0-9a-fA-F]+', x):
        addr = int(x, 16)
    else:
        f = img.func(x)
        s = img._sn.get(x) or next((s for s in img.symbols if s.addr and dm.demangle(s.name) == x), None)
        if not f and not s and img is m:
            f = im.find(x)
            if f:
                img = im.load(f.image)
        if x in d['missing'] and not f and not s:
            print('%s: not in main; imported by' % x)
            return print_users([(n, a, READ.get(im.load(n).word(a) >> 26, 'pointer'), 0) for n, a in d['missing'][x]], d['copies'])
        if not f and not s:
            sys.exit('refs.py: nothing called ' + x)
        addr = f.addr if f else s.addr
    end, named = addr + 1, img.sym_at(addr)
    if named and not img.func(addr):                      # a data object: up to the next symbol
        i = bisect.bisect_right(img._labels, addr)
        end = img._labels[i] if i < len(img._labels) else addr + 0x1000
        e = img.sections.get(img.section(addr) or '', (0, end))[1]
        end = max(addr + 1, min(end, e))
    s = img.cstring(addr) if not img.in_func(addr) else None
    print('%s:0x%x %s%s' % (img.name, addr, dm.demangle(named or '') or img.label(addr), '  "%s"' % s if s and len(s) > 2 else ''))
    if img is m:
        rows = [(n, a, h, t) for t in range(addr, end) for n, a, h in d['idx'].get(t, ())] if end - addr < 200000 else []
    else:
        li = local_index(img)
        rows = [(img.name, a, h, t) for t in range(addr, end) for a, h in li.get(t, ())]
        rows += [(n, a, READ.get(im.load(n).word(a) >> 26, 'pointer'), addr)      # other modules import it by name
                 for n, a in d['missing'].get(named, ()) if n != img.name]
    print_users(rows, d['copies'], addr)


def uses(x):
    f = im.find(x)
    if not f:
        sys.exit('refs.py: no function ' + x)
    img = im.load(f.image)
    print('%s %s, %d bytes' % (f.ref, f.demangled, f.size))
    seen = collections.OrderedDict()
    for a in range(f.addr, f.addr + f.size, 4):
        r = img.reloc_at.get(a)
        if r and r[0] != 1:
            seen.setdefault((r[1], r[2]), []).append(READ.get(img.word(a) >> 26, SHORT[r[0]]))
    for (t, add), hs in seen.items():
        if isinstance(t, int) and f.addr < t < f.addr + f.size:
            continue
        n = t if isinstance(t, str) else img.label(t)
        s = img.cstring(t) if isinstance(t, int) and not img.in_func(t) and not img.sym_at(t) else None
        print('  %-8s %s%s%s%s' % (hs[0], dm.demangle(n) or n, '+0x%x' % add if add else '',
                                   ' x%d' % len(hs) if len(hs) > 1 else '', '  %r' % s if s and len(s) > 2 else ''))


def strings(img):
    """[(address, text, [functions that use it])] for the literals that code or data point to."""
    out = []
    for t, us in sorted(local_index(img).items()):
        if img.section(t) in ('.rodata', '.data', '.sdata') and not img.sym_at(t):
            s = img.cstring(t)
            if s and len(s) > 2 and (img.word(t - 1 & ~3) >> (8 * ((t - 1) & 3)) & 255) == 0:
                fs = []
                for a, h in us:
                    f = img.in_func(a)
                    if (f.name if f else '(data)') not in fs:
                        fs.append(f.name if f else '(data)')
                out.append((t, s, fs))
    return out


def init_lists(img):
    """(constructors, destructors) of an image, from the runs of pointers to _GLOBAL_$I$ / $D$ functions."""
    res = {'I': [], 'D': []}
    for a, (t, tgt, _) in sorted(img.reloc_at.items()):
        if t == 3 and isinstance(tgt, int) and not img.in_func(a):
            f = img.func(tgt)
            if f:
                for k in 'ID':
                    if f.name.startswith('_GLOBAL_$%s$' % k):
                        res[k].append((a, f))
    return res['I'], res['D']


def ctors(names):
    for n in names:
        i, d = init_lists(im.load(n))
        if not i and not d:
            continue
        print('%s: %d constructors, %d destructors (list address, function)' % (n, len(i), len(d)))
        for k, l in (('init', i), ('fini', d)):
            for a, f in l:
                p = dm.parse(f.name)
                print('  %s 0x%06x  0x%06x %6d  %s' % (k, a, f.addr, f.size, p.base if p else f.name))


def family(f):
    p = dm.parse(f.name) if f.named else None
    if p and p.cls:
        return p.cls
    n = p.base if p else f.name if f.named else ''
    m = re.match(r'[A-Z]{2,}(?=[A-Z][a-z]|\d|_|$)|[A-Z]+[a-z]*\d*[a-z]?(?=_)|[A-Z][a-z]+\d*|[a-z]+', n)
    return m.group() if m else ''


def units():
    """[dict(start, end, funcs, how, name, evidence)] for the game part of main."""
    import inventory
    m = im.load('main')
    kd = inventory.kinds(m)
    weak = {s.addr for s in m.symbols if s.kind == 'weak'}
    fs = [f for f in m.funcs if kd[f.addr] != 'lib']
    pos = {f.addr: i for i, f in enumerate(fs)}
    n = len(fs)

    def cl(f):
        k = f.name[:10]
        return 'I' if k == '_GLOBAL_$I' else 'D' if k == '_GLOBAL_$D' else 'w' if f.addr in weak else 'g' if f.named else '.'
    c = [cl(f) for f in fs]
    hard = {0: 'start'}
    for i in range(1, n):
        if fs[i].addr - (fs[i - 1].addr + fs[i - 1].size) > 0x10000:
            hard[i] = 'after a library range'
        elif c[i - 1] == 'D' or (c[i - 1] == 'I' and c[i] != 'D'):
            hard[i] = 'after _GLOBAL_$%s$' % c[i - 1]
        elif c[i - 1] == 'w' and c[i] in 'g.' and next((x for x in c[i:] if x != '.'), 'g') == 'g':
            hard[i] = 'after weak functions'
    # places that a static function or a literal joins
    joined = [0] * (n + 1)
    text = {}
    for i, f in enumerate(fs):
        for a in range(f.addr, f.addr + f.size, 4):
            r = m.reloc_at.get(a)
            if not r or r[0] == 1:
                continue
            t = r[1]
            j = pos.get(t)
            if j is not None and not fs[j].named and j != i:
                joined[min(i, j) + 1] += 1
                joined[max(i, j) + 1] -= 1
            elif m.section(t) == '.rodata' and m.sym_at(t) is None:
                text.setdefault(t, []).append(i)
    for t, us in text.items():
        if us[-1] != us[0]:
            joined[us[0] + 1] += 1
            joined[us[-1] + 1] -= 1
    for i in range(1, n + 1):
        joined[i] += joined[i - 1]
    conflict = sum(1 for i in hard if joined[i])
    # the same string at two addresses: a file must end between the users
    bytext, need = collections.defaultdict(list), []
    for t, us in text.items():
        s = m.cstring(t)
        if s and len(s) > 3:
            bytext[s].append((us[0], us[-1]))
    for l in bytext.values():
        l.sort()
        need += [(l[k][1], l[k + 1][0]) for k in range(len(l) - 1) if l[k][1] < l[k + 1][0]]
    fam = [family(f) for f in fs]
    run = [1] * n                                         # length of the run of one family that starts here
    last = None
    prevrun = [0] * (n + 1)                               # length of the family run that ends before here
    for i in range(n - 2, -1, -1):
        j = next((k for k in range(i + 1, min(n, i + 40)) if fam[k]), None)
        run[i] = run[j] + 1 if j and fam[j] == fam[i] and j not in hard else 1
    cnt = 0
    for i in range(n):
        if i in hard:
            cnt, last = 0, None
        prevrun[i] = cnt
        if fam[i]:
            cnt = cnt + 1 if fam[i] == last else 1
            last = fam[i]
    cuts = dict((i, ('hard', w)) for i, w in hard.items())
    last = None
    for i in range(1, n):
        if i in cuts:
            last = None
        elif fam[i] and last and fam[i] != last and prevrun[i] >= 3 and run[i] >= 3:
            j = i
            while not fam[j - 1]:                         # unnamed (static) functions in front go with the next file
                j -= 1
            j = next((k for k in range(j, i + 1) if not joined[k]), None)
            if j and j not in cuts:
                cuts[j] = ('soft', '%s -> %s' % (last, fam[i]))
        last = fam[i] or last
    srt = sorted(cuts)
    for a, b in sorted(need, key=lambda x: x[1] - x[0]):
        k = bisect.bisect_right(srt, a)
        if k < len(srt) and srt[k] <= b:
            continue
        free = [i for i in range(a + 1, b + 1) if not joined[i]]
        if free:
            i = max(free, key=lambda i: (bool(fam[i]) and fam[i] != fam[i - 1], -abs(i - (a + b) / 2)))
            cuts[i] = ('dup', 'a string occurs twice around it')
            srt = sorted(cuts)
    out = []
    files = {}
    for t, us in text.items():
        s = m.cstring(t)
        mo = re.search(r'([\w.]+\.(?:cpp|c))$', s or '')
        if mo and '/' in s:
            for u in us:
                files.setdefault(u, mo.group(1))
    for k, i in enumerate(srt):
        j = srt[k + 1] if k + 1 < len(srt) else n
        g = fs[i:j]
        nm = src = None
        for f in g:
            if f.name.startswith('_GLOBAL_'):
                nm, src = re.sub(r'^ps2_Bio4_Prog_', '', dm.parse(f.name).base), 'init symbol'
        named = {files[x] for x in range(i, j) if x in files}
        if not nm and len(named) == 1:
            nm, src = named.pop(), 'path string'
        elif nm and named - {nm}:
            src += ', but also strings ' + ' '.join(sorted(named - {nm}))
        elif len(named) > 1:
            nm, src = '+'.join(sorted(named)), 'several path strings: more than one file'
        fc = collections.Counter(x for x, y in zip(fam[i:j], c[i:j]) if x and y == 'g')
        out.append({'start': g[0].addr, 'end': g[-1].addr + g[-1].size, 'funcs': len(g), 'how': cuts[i][0],
                    'why': cuts[i][1], 'name': nm or '', 'src': src or '',
                    'families': ' '.join('%s:%d' % x for x in fc.most_common(4))})
    return out, conflict


def show_units(csvform):
    us, conflict = units()
    if csvform:
        import csv
        w = csv.writer(sys.stdout, lineterminator='\n')
        w.writerow(['start', 'end', 'funcs', 'start_evidence', 'why', 'name', 'name_from', 'families'])
        for u in us:
            w.writerow(['0x%x' % u['start'], '0x%x' % u['end'], u['funcs'], u['how'], u['why'], u['name'], u['src'], u['families']])
        return
    print('%-8s %6s %5s %-4s %-24s %s' % ('start', 'bytes', 'funcs', 'by', 'name', 'families of the ordinary functions / why'))
    for u in us:
        print('0x%06x %6d %5d %-4s %-24s %s  [%s]%s' % (u['start'], u['end'] - u['start'], u['funcs'], u['how'], u['name'] or '?',
                                                        u['families'], u['why'], ' ' + u['src'] if 'more' in u['src'] or 'also' in u['src'] else ''))
    k = collections.Counter(u['how'] for u in us)
    print('%d proposed units: %d hard, %d soft, %d by a doubled string; %d with a known file name; '
          '%d hard starts contradicted by a shared static or literal' % (
              len(us), k['hard'], k['soft'], k['dup'], sum(bool(u['name']) for u in us), conflict))


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    names = ['main']
    if '--image' in a:
        i = a.index('--image')
        names = im.names() if a[i + 1] == 'all' else [a[i + 1]]
        del a[i:i + 2]
    if a[0] == '--strings':
        rx = re.compile(a[1] if len(a) > 1 else '')
        for n in names:
            for t, s, fs in strings(im.load(n)):
                if rx.search(s):
                    print('%s:0x%x %r  %s' % (n, t, s[:90], ', '.join((dm.demangle(x) or x)[:40] for x in fs[:4]) +
                                              (' +%d' % (len(fs) - 4) if len(fs) > 4 else '')))
    elif a[0] == '--ctors':
        ctors(names)
    elif a[0] == '--units':
        show_units('--csv' in a)
    elif '--from' in a:
        a.remove('--from')
        uses(a[0])
    else:
        users(a[0])


if __name__ == '__main__':
    main(sys.argv[1:])
