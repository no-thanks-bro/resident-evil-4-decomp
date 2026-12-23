#!/usr/bin/env python3
"""A first C++ draft of a whole room file (src/modules/rXXX.cpp), with the names, macros and casts of the headers.

    tools/dk.sh python3 tools/draft_room.py r111              all functions of the file that are not C++ yet
    tools/dk.sh python3 tools/draft_room.py r111 --all        the others too
    tools/dk.sh python3 tools/draft_room.py r111 R111Init     only these (name, or address as in func_00008C58)

The members of the room's work memory get their names as soon as `struct R111_WORK { ... };` stands in the .cpp, each member with its
offset in a comment (`cEmWrap em[4]; /* 0x10 */`): write that struct first, from a first run, then run it again.
Functions without a name are func_... in the text; give them one. What m2c cannot know is left as it comes: `temp_...`, `unk...`, `sp10`.
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import abi  # noqa: E402
import demangle as dm  # noqa: E402
import draft0  # noqa: E402
import funcasm  # noqa: E402
import image as im  # noqa: E402
import modunits  # noqa: E402

ROOT = im.ROOT
FLAGS = {'system_flag': ('SYS', 'SYSTEM_FLAG'), 'disp_flag': ('DPF', 'DISP_FLAG'), 'stop_flag': ('SPF', 'STOP_FLAG'),
         'status_flag': ('STA', 'STATUS_FLAG'), 'scenario_flag': ('SCF', 'SCENARIO_FLAG'), 'debug_flag': ('DBG', 'DEBUG_FLAG'),
         'room_flag': ('RMF', ''), 'field_0x1d0': ('HIT', '')}


def enums():
    out = set()
    for p in os.listdir(os.path.join(ROOT, 'include')):
        if p.endswith('.h'):
            out |= set(re.findall(r'^\s*enum (\w+)', open(os.path.join(ROOT, 'include', p), encoding='utf-8').read(), re.M))
    return out


def split(s):
    """The arguments of a call."""
    out, depth, cur, quote = [], 0, '', False
    for i, c in enumerate(s):
        if c == '"' and s[i - 1] != '\\':
            quote = not quote
        if not quote:
            depth += (c in '([{') - (c in ')]}')
            if c == ',' and not depth:
                out.append(cur.strip())
                cur = ''
                continue
        cur += c
    return out + [cur.strip()] if cur.strip() or out else []


def end_of(s, i):
    """The place behind the bracket that opens at i."""
    depth, quote = 0, False
    while i < len(s):
        if s[i] == '"' and s[i - 1] != '\\':
            quote = not quote
        if not quote:
            depth += (s[i] == '(') - (s[i] == ')')
            if not depth:
                return i + 1
        i += 1
    return len(s)


def bit(mask):
    return 31 - (mask.bit_length() - 1) if mask and not mask & (mask - 1) else None


class Room:
    def __init__(self, unit):
        self.unit = unit
        self.src = os.path.join(ROOT, 'src', 'modules', unit + '.cpp')
        self.text = open(self.src, encoding='utf-8').read() if os.path.exists(self.src) else ''
        row = modunits.load()['modules/' + unit if 'modules/' + unit in modunits.load() else unit]
        self.image = row['modules'][0]
        self.img = im.load(self.image)
        self.funcs = [f for f in self.img.funcs if modunits.unit_of(self.image, f.addr) == unit]
        self.enums, self.ret = enums(), draft0.returns()
        self.work, self.names = unit.upper() + '_WORK', {}
        self.done = {n for n, _ in ((m[1], 0) for m in re.finditer(r'^(?:static )?\w[\w ]*?\**\s*\**(\w+)\([^;\n]*\)\n\{', self.text, re.M))}
        for f in self.funcs:
            for r in self.img.relocs(f):
                if isinstance(r[2], str):
                    self.names[re.sub(r'[$.]', '_', r[2])] = r[2]
            self.names[re.sub(r'[$.]', '_', f.name)] = f.name

    def types(self):
        """The classes of the headers, and the structs of the room itself."""
        ty = draft0.Types()
        for m in re.finditer(r'^struct (\w+)(?:\s*:\s*public (\w+))?\s*\{(.*?)^\};', self.text, re.M | re.S):
            mem = [(int(x[4], 16), re.sub(r'const |struct ', '', x[1]).replace(' ', ''), x[2], x[3]) for x in
                   re.finditer(r'^\s+((?:struct |const |unsigned )*\w+\s*\**)\s*(\w+)((?:\[[^\]]*\])*);\s*/\*\s*(0x[0-9A-Fa-f]+)', m[3], re.M)]
            size = re.search(r'/\* size (0x[0-9A-Fa-f]+)', m[3])
            if mem:
                ty.h[m[1]] = (m[2], sorted(mem), int(size[1], 16) if size else 0, [])
        return ty

    def context(self, f, pwork):
        ty = self.types()
        c = [self.work] if self.work in ty.h else []
        old = draft0.CLS, draft0.WORK
        draft0.CLS, draft0.WORK = 'cModel', 'cObj'
        ty.fwd |= set(c) | {'cObj', 'cEmWrap'}
        try:
            t = draft0.context(self.img, f, ty, {}, self.ret)
        finally:
            draft0.CLS, draft0.WORK = old
        if c and pwork:
            t += 'extern %s* %s;\n' % (self.work, pwork)
        return t

    # -------------------------------------------------------------- one call
    def arg(self, a, p):
        a = re.sub(r'\b(0x[0-9A-F]+|\d+)U\b', r'\1', a)
        b = re.sub(r'\bconst\b|\bunsigned\b', '', p).strip()
        num = re.fullmatch(r'-?(0x[0-9A-Fa-f]+|\d+)', a)
        if p == 'bool' and num:
            return 'true' if int(a, 0) else 'false'
        if num and b in ('short', 'char', 'int', 'signed char', '') and a.startswith('0x'):
            v = int(a, 16)
            for w, n in ((32, 'int'), (16, 'short')):
                if b == n and v >> (w - 1) & 1:
                    return str(v - (1 << w))
        if num and p == 'signed char' and int(a, 0) > 127:
            return str(int(a, 0) - 256)
        if b in self.enums or b.split('::')[-1] in self.enums and '::' in b:
            return '(%s)%s' % (b, a)
        if p.endswith('*'):
            if num and int(a, 0) == 0:
                return 'NULL'
            if p == 'void*':
                m = re.fullmatch(r'&(\w+)', a)
                return '(void*)' + (m[1] if m and (m[1] in self.names and dm.parse(self.names[m[1]]) or m[1].startswith('func_')) else a)
        if p.endswith('&'):
            return a[1:] if a.startswith('&') else '*' + a if re.match(r'\w', a) else a
        return a

    def calls(self, t):
        """Every call with a mangled name, as the source writes it."""
        i = 0
        while True:
            m = re.compile(r'&?\b([A-Za-z_]\w*)\b').search(t, i)
            if not m:
                return t
            raw = self.names.get(m[1])
            n = dm.parse(raw) if raw else None
            if not n or n.kind not in ('func', 'oper', 'ctor', 'dtor', 'static'):
                i = m.end()
                continue
            name = {'ctor': n.cls, 'dtor': '~' + n.cls}.get(n.kind, n.base)
            if t[m.end():m.end() + 1] != '(' or m[0][0] == '&':
                new = m[0].replace(m[1], (n.cls + '::' if n.cls else '') + name)
                t = t[:m.start()] + new + t[m.end():]
                i = m.start() + len(new)
                continue
            e = end_of(t, m.end())
            args = [self.calls(x) for x in split(t[m.end() + 1:e - 1])]
            this = ''
            types = list(n.args or [])
            if n.cls and len(args) == len(types) + 1:
                o = re.sub(r'^\(\w+ ?\*\) ?', '', args.pop(0))
                this = o[1:] + '.' if re.match(r'&[\w\[\].>-]+$', o) else (o if re.match(r'[\w\[\].>()-]+$', o) else '(%s)' % o) + '->'
            elif n.cls:
                this = n.cls + '::'
            new = '%s%s(%s)' % (this, name, ', '.join(self.arg(a, types[k] if k < len(types) else '') for k, a in enumerate(args)))
            t = t[:m.start()] + new + t[e:]
            i = m.start() + len(new)

    # -------------------------------------------------------------- the text
    def flags(self, t):
        """The flag words through their macros."""
        word = r'pG->(%s)(?:\[(\d+)\])?' % '|'.join(FLAGS)
        room = r'RoomData\.getRoomSavePtr\((pG->room_no|0x[0-9A-F]+|\d+)\)->flag(?:\[0\])?'

        def number(mask, idx):
            b = bit(int(mask, 0) & 0xFFFFFFFF)
            return None if b is None else b + 32 * int(idx or 0)

        def flag(op, name, idx, mask):
            pre, enum = FLAGS[name]
            n = number(mask, idx)
            if n is None:
                return None
            if pre == 'HIT':
                return 'Flg_ck(pG->field_0x1d0, %d)' % n if op == 'CK' else None
            return '%s_%s(%s)' % (pre, op, '%s_%02X' % (enum, n) if enum else n)

        def rsf(op, no, mask):
            n = number(mask, 0)
            return None if n is None else 'RSF_%s(%s, %d)' % (op, no, n)

        def inv(m):
            return '0x%X' % (~int(m, 0) & 0xFFFFFFFF)
        # stores first; a pointer or value that m2c kept in a variable goes back into its place
        t = re.sub(r'^(\s+)(\w+) = (RoomData\.getRoomSavePtr\([^;]*\));\n\s+\2->flag(?:\[0\])? = (?:\(\w+\) )?\(?\2->flag(?:\[0\])? ([|&]) (\w+)\)?;',
                   r'\1\3->flag[0] = \3->flag[0] \4 \5;', t, flags=re.M)
        t = re.sub(r'(%s) = (?:\(\w+\) )?\(?%s ([|&]) (\w+)\)?;' % (room, room), lambda m:
                   (rsf('ON', m[2], m[5]) if m[4] == '|' else rsf('OFF', m[2], inv(m[5]))) + ';' if m[2] == m[3] and
                   number(m[5] if m[4] == '|' else inv(m[5]), 0) is not None else m[0], t)
        t = re.sub(r'%s = (?:\(\w+\) )?\(?%s ([|&]) (\w+)\)?;' % (word, word), lambda m:
                   ((flag('ON', m[1], m[2], m[6]) if m[5] == '|' else flag('OFF', m[1], m[2], inv(m[6]))) or m[0][:-1]) + ';'
                   if m[1] == m[3] and (m[2] or 0) == (m[4] or 0) else m[0], t)
        t = re.sub(r'\(?\b%s & (\w+)\)?' % room, lambda m: rsf('CK', m[1], m[2]) or m[0], t)
        t = re.sub(r'\(?%s & (0x[0-9A-F]+|\d+)\)?' % word, lambda m: flag('CK', m[1], m[2], m[3]) or m[0], t)
        t = re.sub(r'\(%s < 0\)|(?<=if \()%s < 0(?=\))' % (room, room), lambda m: 'RSF_CK(%s, 0)' % (m[1] or m[2]), t)
        t = re.sub(r'\(%s >= 0\)|(?<=if \()%s >= 0(?=\))' % (room, room), lambda m: '!RSF_CK(%s, 0)' % (m[1] or m[2]), t)
        for op, no in (('<', ''), ('>=', '!')):
            t = re.sub(r'\(%s %s 0\)|(?<=if \()%s %s 0(?=\))' % (word, op, word, op), lambda m:
                       no + flag('CK', m[1] or m[3], m[2] or m[4], '0x80000000'), t)
        return re.sub(r'!\(((?:RSF|RMF|STA|SCF|SYS|SPF|DPF|DBG|Flg)_\w+\([^()]*\))\)', r'!\1', t)

    def loops(self, t):
        """`loop_1: ... goto loop_1;` = an endless loop."""
        for m in re.finditer(r'^loop_(\d+):\n', t, re.M):
            n = m[1]
            e = re.search(r'^( +)goto loop_%s;\n' % n, t, re.M)
            if len(re.findall(r'\bloop_%s\b' % n, t)) == 2 and e:
                ls = t[m.end():e.start()]
                ind = e[1]
                body = ''.join('    ' + x + '\n' if x.strip() else '\n' for x in ls.split('\n')[:-1])
                return self.loops(t[:m.start()] + ind + 'for (;;) {\n' + body + ind + '}\n' + t[e.end():])
        return t

    def draft(self, f):
        pwork = next((m[1] for x in self.funcs for m in [re.search(
            r'jal\s+mem_calloc.*?sw\s+\$v0, %lo\((\w+)\)', funcasm.render(self.img, x, draft=True), re.S)] if m), None) \
            if not hasattr(self, 'pwork') else self.pwork
        self.pwork = pwork
        ctx = self.context(f, pwork)
        old, abi.context = abi.context, lambda *a: ctx
        keep = funcasm.dm
        try:
            run = funcasm.draft_start(self.img, f)
            funcasm.dm = type('Raw', (), {'parse': staticmethod(lambda n: None)})   # the names stay mangled: calls() needs them
            t, bad = funcasm.draft_end(self.img, f, run)
        finally:
            abi.context, funcasm.dm = old, keep
        if '{' not in t:
            return '/* %s: %s */\n' % (f.ref, '; '.join(bad))
        t = t[re.search(r'^\S.*\) \{$', t, re.M).start():]
        if pwork:
            t = re.sub(r'\b%s\b' % pwork, 'pWork', t)
        t = self.calls(t)
        t = re.sub(r'^s32 (R\w+(?:Init|Main)\()', r'void \1', t)
        t = draft0.tidy(t, {})
        t = re.sub(r'\(u32\) (?=pG)', '', t)
        t = self.loops(self.flags(t))
        t = re.sub(r'pWork = mem_calloc\([^,]*,', 'pWork = (%s*)mem_calloc(sizeof(%s),' % (self.work, self.work), t)
        t = re.sub(r'\bs32\b', 'int', t).replace('(void)', '()')
        t = re.sub(r'^(\S.*\)) \{$', r'\1\n{', t, flags=re.M)
        return '/* %s, %d bytes%s */\n%s' % (f.ref, f.size, ', NOT RELIABLE: ' + '; '.join(sorted(set(bad))) if bad else '', t)


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf8')
    r = Room(a[0])
    want = {x for x in a[1:] if not x.startswith('--')}
    asm = set(re.findall(r'^INCLUDE_ASM\(([^)]+)\);', r.text, re.M))
    order = r.funcs
    for f in order:
        n = dm.parse(f.name)
        if n and (n.cls or n.kind not in ('func',)) and not want:
            continue
        base = n.base if n else f.name
        if want and not want & {base, f.name}:
            continue
        if not want and '--all' not in a and asm and base in r.done:
            continue
        print(r.draft(f))


if __name__ == '__main__':
    main(sys.argv[1:])
