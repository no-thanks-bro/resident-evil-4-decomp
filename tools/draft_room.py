#!/usr/bin/env python3
"""A first C++ draft of a whole room file (src/modules/rXXX.cpp), with the names, macros and casts of the headers.

    tools/dk.sh python3 tools/draft_room.py r111              all functions of the file that are not C++ yet
    tools/dk.sh python3 tools/draft_room.py r111 --all        the others too
    tools/dk.sh python3 tools/draft_room.py r111 --file       the whole file with #include lines, the work memory and the declarations;
                                                              INCLUDE_ASM for what m2c could not read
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
import newunit  # noqa: E402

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


HEADERS = draft0.read_headers()
draft0.read_headers = lambda: dict(HEADERS)     # read once: every function asks for them


class Room:
    def __init__(self, unit):
        self.unit = unit
        self.src = os.path.join(ROOT, 'src', 'modules', unit + '.cpp')
        self.text = open(self.src, encoding='utf-8').read() if os.path.exists(self.src) else ''
        row = modunits.load()['modules/' + unit if 'modules/' + unit in modunits.load() else unit]
        self.image = row['modules'][0]
        self.img = im.load(self.image)
        self.funcs = [f for f in self.img.funcs if modunits.unit_of(self.image, f.addr) == unit]
        inline = newunit.module_functions(unit, self.image)
        self.light = any(n.startswith('create__t8cManager1Z6cLight') for n, _ in inline)
        self.funcs = [f for f, (_, weak) in zip(self.funcs, inline) if not weak]
        self.tasks = {r[2] for f in self.funcs for r in self.img.relocs(f) if 'LO16' in r[1]}
        self.enums, self.ret, self.used = enums(), draft0.returns(), set()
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
            if p == 'void*' and a != 'NULL':
                if 'M2C_ERROR' in a:
                    return 'NULL'
                a = re.sub(r'^\(void \*\) ?', '', a)
                return '(void*)' + re.sub(r'^&(?=func_|[A-Z]\w*$|r\w\w\w_\w+$)', '', a)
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
            self.used.add((n.cls, n.base))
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
            b = bit(int(mask, 0) & 0xFFFFFFFF) if re.match(r'\d', mask) else None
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
            return '0x%X' % (~int(m, 0) & 0xFFFFFFFF) if re.match(r'\d', m) else m
        # stores first; a pointer or value that m2c kept in a variable goes back into its place
        t = re.sub(r'^(\s+)(\w+) = (RoomData\.getRoomSavePtr\([^;]*\));\n\s+\2->flag(?:\[0\])? = (?:\(\w+\) )?\(?\2->flag(?:\[0\])? ([|&]) (\w+)\)?;',
                   r'\1\3->flag[0] = \3->flag[0] \4 \5;', t, flags=re.M)
        t = re.sub(r'^(\s+)(\w+) = (RoomData\.getRoomSavePtr\([^;]*\));\n\s+\2->flag(?:\[0\])? ([|&])= (~?)(\w+);', lambda m:
                   m[1] + (rsf('ON' if m[4] == '|' else 'OFF', re.search(r'\((.*)\)', m[3])[1], m[6]) or 'x') + ';'
                   if m[4] == '|' or m[5] else m[0], t, flags=re.M)
        t = re.sub(r'^(\s+)(\w+) = (RoomData\.getRoomSavePtr\(([^;]*)\));\n\s+\2->flag(?:\[0\])? &= (0x7FFFFFFF);', r'\1RSF_OFF(\4, 0);', t, flags=re.M)
        t = re.sub(r'^(\s+)%s ([|&])= (~?)(\w+);' % word, lambda m: '%s%s;' % (m[1], flag(
            'ON' if m[4] == '|' else 'OFF', m[2], m[3], m[6] if m[4] == '|' or m[5] else inv(m[6])) or m[0].strip()[:-1]), t, flags=re.M)
        t = re.sub(r'(%s) = (?:\(\w+\) )?\(?%s ([|&]) (\w+)\)?;' % (room, room), lambda m:
                   (rsf('ON', m[2], m[5]) if m[4] == '|' else rsf('OFF', m[2], inv(m[5]))) + ';' if m[2] == m[3] and
                   number(m[5] if m[4] == '|' else inv(m[5]), 0) is not None else m[0], t)
        t = re.sub(r'%s = (?:\(\w+\) )?\(?%s ([|&]) (\w+)\)?;' % (word, word), lambda m:
                   ((flag('ON', m[1], m[2], m[6]) if m[5] == '|' else flag('OFF', m[1], m[2], inv(m[6]))) or m[0][:-1]) + ';'
                   if m[1] == m[3] and (m[2] or 0) == (m[4] or 0) else m[0], t)
        t = re.sub(r'\(%s & (\w+)\)' % room, lambda m: rsf('CK', m[1], m[2]) or m[0], t)
        t = re.sub(r'\b%s & (\w+)' % room, lambda m: rsf('CK', m[1], m[2]) or m[0], t)
        t = re.sub(r'\(%s & (0x[0-9A-F]+|\d+)\)' % word, lambda m: flag('CK', m[1], m[2], m[3]) or m[0], t)
        t = re.sub(r'%s & (0x[0-9A-F]+|\d+)' % word, lambda m: flag('CK', m[1], m[2], m[3]) or m[0], t)
        t = re.sub(r'\bif ((?:RSF|RMF|STA|SCF|SYS|SPF|DPF|DBG|Flg)_CK\([^()]*\)|Flg_ck\([^()]*\)) \{', r'if (\1) {', t)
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
            if len(re.findall(r'\bloop_%s\b' % n, t)) != 2:
                continue
            ind = re.match(r' *', t[m.end():])[0]
            w = re.match(r'( +)if \((.*)\) \{\n((?:\1 +\S.*\n|\n)*?)\1 +goto loop_%s;\n\1\}\n' % n, t[m.end():])
            if w:
                return self.loops(t[:m.start()] + '%swhile (%s) {\n%s%s}\n' % (ind, w[2], w[3], ind) + t[m.end() + w.end():])
            e = re.search(r'^%sgoto loop_%s;\n' % (ind, n), t, re.M)
            if e and e.start() >= m.end():      # a jump forwards is no loop
                body = ''.join('    ' + x + '\n' if x.strip() else '\n' for x in t[m.end():e.start()].split('\n')[:-1])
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
            void = f.name in self.tasks or re.match(r'R\w+(Init|Main)__Fv$', f.name)
            run = funcasm.draft_start(self.img, f, 'void' if void else None)
            funcasm.dm = type('Raw', (), {'parse': staticmethod(lambda n: None)})   # the names stay mangled: calls() needs them
            t, bad = funcasm.draft_end(self.img, f, run)
        finally:
            abi.context, funcasm.dm = old, keep
        if '{' not in t:
            return '/* %s: %s */\n' % (f.ref, '; '.join(bad))
        t = t[re.search(r'^\S.*\) \{$', t, re.M).start():]
        if pwork:
            t = re.sub(r'\b%s\b' % pwork, 'pWork', t)
        for m in list(re.finditer(r'^\s+(temp_\w+) = pG->room_data;\n', t, re.M)):      # a file of the room
            if len(re.findall(r'\b%s = ' % m[1], t)) == 1:
                t = re.sub(r'\b%s\b' % m[1], 'pG->room_data', t.replace(m[0], '\n' if m[0].startswith('\n') else '', 1))
        t = re.sub(r'pG->room_data(?:->unk([0-9A-F]+)|\[(\w+)\]) \+ (?:\(\w+\) ?)?pG->room_data',
                   lambda m: 'DataAdr(pG->room_data, %d)' % (int(m[1], 16) // 4 if m[1] else int(m[2], 0)), t)
        t = self.calls(t)
        t = re.sub(r'^s32 (R\w+(?:Init|Main)\()', r'void \1', t)
        t = draft0.tidy(t, {})
        t = re.sub(r'\(u32\) (?=pG)', '', t)
        t = re.sub(r'\(int\) (?=\w)|\(s32\) (?=\w)', '', t)
        # a flag word that m2c kept in a variable
        for m in list(re.finditer(r'^\s+(temp_\w+) = (pG->(?:%s)(?:\[\d+\])?);\n' % '|'.join(FLAGS), t, re.M)):
            if len(re.findall(r'\b%s = ' % m[1], t)) == 1:
                t = re.sub(r'\b%s\b' % m[1], m[2], t.replace(m[0], '', 1))
        t = self.loops(self.flags(t))
        t = re.sub(r'\(\((Rnd\(\) % \w+)\) & 0xFF\)', r'(u8)(\1)', t)
        t = re.sub(r'\b(SceSleep|SceExec)\((0x[0-9A-F]+)', lambda m: '%s(%d' % (m[1], int(m[2], 16)), t)
        t = re.sub(r'\b0x([0-9])\b', r'\1', t)
        for m in re.findall(r'^    \S.*?\**(\w+);\n', t.split('\n\n')[0] + '\n', re.M):      # variables that nobody uses any more
            if len(re.findall(r'\b%s\b' % m, t)) == 1:
                t = re.sub(r'^    \S.*?\**%s;\n' % m, '', t, count=1, flags=re.M)
        t = re.sub(r'^    \w+ \**pG->.*;\n', '', t, flags=re.M)
        t = re.sub(r'\{\n\n', '{\n', t)
        t = re.sub(r'\bif (!?\w+\([^()]*\)) \{', r'if (\1) {', t)
        t = re.sub(r'^(\s+)([A-Za-z]\w*) (\*+)(?=\w+(?:\[\w+\])*;)', r'\1\2\3 ', t, flags=re.M)
        t = re.sub(r'\(((?:\(\w+\))?(?:[\w.>-]+|\([^()]*(?:\([^()]*\)[^()]*)?\)) [*/] [\w.>-]+)\) (?=[+-])', r'\1 ', t)
        if void:
            t = re.sub(r'^( +)return (\w[^;]*\([^;]*\));(?=\n\})', r'\1\2;', t, flags=re.M)
        t = re.sub(r'pWork = mem_calloc\([^,]*,', 'pWork = (%s*)mem_calloc(sizeof(%s),' % (self.work, self.work), t).replace('0, true, 0xD, 0x10)', '0, true, 13, 16)')
        t = re.sub(r'\bs32\b', 'int', t).replace('(void)', '()')
        t = re.sub(r'^(\S.*\)) \{$', r'\1\n{', t, flags=re.M)
        return '/* %s, %d bytes%s */\n%s' % (f.ref, f.size, ', NOT RELIABLE: ' + '; '.join(sorted(set(bad))) if bad else '', t)


    # -------------------------------------------------------------- the whole file
    def includes(self):
        """The headers that declare what the drafts call, those with literals of their own first."""
        where, out = {}, {'global.h', 'main_mem.h'}
        for p in sorted(os.listdir(os.path.join(ROOT, 'include'))):
            if p.endswith('.h'):
                cls = ''
                for l in open(os.path.join(ROOT, 'include', p), encoding='utf-8'):
                    m = re.match(r'(?:class|struct) (\w+)', l)
                    if m and not l.rstrip().endswith(';'):
                        cls = m[1]
                    if l.startswith('};'):
                        cls = ''
                    m = re.match(r'(\s*)[\w ]*?[\w*]+[ *]+(~?\w+)\([^;]*\)', l)
                    if m:
                        where.setdefault((cls if m[1] else '', m[2]), p)
                    m = re.match(r'extern (?:const )?\w+[ *]+(\w+)(?:\[|;)', l)
                    if m:
                        where.setdefault(('extern', m[1]), p)
        for n in set(re.findall(r'\b[A-Za-z_]\w+\b', self.all)):
            if ('extern', n) in where:
                out.add(where['extern', n])
        for c, n in self.used:
            h = where.get((c, n))
            if h:
                out.add(h)
        first = self.marks()
        out -= {'new.h', 'flag_rsf.h', 'fade_white.h', 'noname.h', 'fade.h' if 'fade_white.h' in first else ''}
        if self.light:
            out.add('light.h')      # its create functions stand at the end of the code
        return first + sorted(out - set(first))

    def marks(self):
        """The headers with literals of their own, in the order of the file: read from the start of its .rodata."""
        a = im.csv_rows('module_sections') if hasattr(im, 'csv_rows') else None
        rows = a or [l.rstrip('\n').split(',') for l in open(os.path.join(ROOT, 'config', 'module_sections.csv'), encoding='utf-8')]
        at = next(int(r[4], 16) if r[4] else 0 for r in rows if r[0] == self.image and r[1] == self.unit)
        out, i = [], at
        known = ((b'bad_alloc', 0x10, 'new.h'), (b'vector\0\0', 8, 'vector.h'), (b'\xff' * 4 + bytes(4), 8, 'fade_white.h'),
                 (b'HALT %s(%d)\n', 0x30, 'flag_rsf.h'), (bytes(8), 8, 'noname.h'))
        while at:
            b = b''.join(self.img.word(i + k).to_bytes(4, 'little') for k in range(0, 16, 4))
            hit = next((k for k in known if b.startswith(k[0])), None)
            if not hit or hit[2] in out:
                break
            out.append(hit[2])
            i += hit[1]
        return out

    def file(self):
        body, decl, size, self.all = [], [], 1, ''
        for f in self.funcs:
            t = self.draft(f)
            head, _, rest = t.partition('\n')
            n = dm.parse(f.name)
            m = re.match(r'(.*\))\n\{', rest)
            if 'NOT RELIABLE' in head and 'Unable to find stack arg' not in head or not m:
                body.append('%s\nINCLUDE_ASM(%s);\n' % (head, f.name))
                continue
            if not re.match(r'R\w\w\w(Init|Main)$', n.base if n else ''):
                decl.append(('' if n else 'static ') + m[1] + ';')
                rest = ('' if n else 'static ') + rest
            body.append(rest)
        self.all = '\n'.join(body)
        asm = funcasm.render(self.img, self.funcs[0], draft=True)
        m = re.search(r'addiu\s+\$a0, \$zero, (0x[0-9A-F]+)(?:(?!jal).)*?jal\s+mem_calloc', asm, re.S)
        size = int(m[1], 16) if m else 1
        w = '' if size == 1 else '    u8 field_0x00[0x%X];              /* 0x00 */\n' % size
        print(''.join('#include "%s"\n' % h for h in self.includes()) + '\nstruct %s {\n%s};\n\nstatic %s* pWork;\n\n%s\n\n%s' % (
            self.work, w, self.work, '\n'.join(decl), '\n'.join(body)), end='')


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    if hasattr(sys.stdout, 'reconfigure'):
        sys.stdout.reconfigure(encoding='utf8')
    r = Room(a[0])
    if '--file' in a:
        return r.file()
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
