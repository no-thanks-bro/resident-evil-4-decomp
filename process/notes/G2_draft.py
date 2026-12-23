#!/usr/bin/env python3
"""A first C++ draft of a function of an enemy's own file, from its -O1 code, with the names of the headers.

    tools/dk.sh python3 process/notes/G2_draft.py em2d em2d:0x1c08 em2d:0x1e18

The first argument is the module; its class is cEm2d with EM2D_WORK in include/em2d.h, its functions are declared at the top of
src/modules/em2d.cpp in their order. tools/draft0.py does the same for the common enemy from the -O0 code. RNO(em, a, b) in a draft
stands for the four lines that set r_no[0] to r_no[3]; `goto` and flags such as `var_v0 = 9;` in front of a common tail are the
compiler's: write each branch out in full.
"""
import os
import re
import sys

sys.path.insert(0, 'tools')
import abi  # noqa: E402
import demangle as dm  # noqa: E402
import funcasm  # noqa: E402
import image as im  # noqa: E402

ROOT = im.ROOT
SRC = os.path.join(ROOT, 'src', 'modules', 'em10.cpp')
IMAGE, LAST = sys.argv[1], 999
CLS = 'cE' + IMAGE[1:]
WK = 'EM' + IMAGE[2:].upper() + '_WORK'
SRC = os.path.join(ROOT, 'src', 'modules', IMAGE + '.cpp')
PRIM = {'u8': 1, 's8': 1, 'char': 1, 'u16': 2, 's16': 2, 'short': 2, 'u32': 4, 's32': 4, 'int': 4, 'float': 4, 'f32': 4, 'bool': 4,
        'u64': 8, 's64': 8, 'long': 8, 'unsigned': 4}
C = {'int': 's32', 'float': 'f32', 'bool': 's32', 'char': 's8', 'short': 's16', 'long': 's64', 'unsigned': 'u32', 'tagVec': 'Vec'}


# ------------------------------------------------------------------ classes from the headers
import functools


@functools.lru_cache(None)
def read_headers():
    """{class: (base, [(offset, type, name, array)], size, [virtual functions in order])}"""
    out = {}
    d = os.path.join(ROOT, 'include')
    for p in sorted(os.listdir(d)):
        if not p.endswith('.h'):
            continue
        t = open(os.path.join(d, p), encoding='utf-8').read()
        for m in re.finditer(r'^(?:class|struct) (\w+)(?:\s*:\s*public (\w+))?\s*\{(.*?)^\};', t, re.M | re.S):
            name, base, body = m.groups()
            mem, seen = [], set()
            for x in re.finditer(r'^\s+((?:struct |const |unsigned )*\w+\s*\**)\s*(\w+)((?:\[[^\]]*\])*);\s*/\*\s*(0x[0-9A-Fa-f]+)', body, re.M):
                off = int(x[4], 16)
                if off not in seen:
                    seen.add(off)
                    mem.append((off, re.sub(r'const |struct ', '', x[1]).replace(' ', ''), x[2], x[3]))
            size = re.search(r'/\* size (0x[0-9A-Fa-f]+)', body)
            virt = re.findall(r'^\s+virtual [^;{]*?(~?\w+)\(', body, re.M)
            if name not in out or len(mem) > len(out[name][1]):
                out[name] = (base, sorted(mem), int(size[1], 16) if size else 0, virt)
    return out


class Types:
    def __init__(self):
        self.h, self.done, self.text, self.fwd = dict(read_headers()), {}, [], set()
        self.h.pop('Vec', None), self.h.pop('tagVec', None)

    def members(self, c):
        b, mem, size, _ = self.h[c]
        return (self.members(b) if b in self.h else []) + mem

    def table(self, c):
        """Names of the virtual functions by their place, 1 = the first."""
        b, _, _, virt = self.h.get(c, (None, [], 0, []))
        t = self.table(b) if b in self.h else []
        for v in virt:
            v = 'dtor' if v[0] == '~' else v
            if v not in t:
                t.append(v)
        return t

    def struct(self, c):
        """Write struct c, return its size (0 = not known)."""
        if c in self.done:
            return self.done[c]
        if c not in self.h:
            return 0
        self.done[c] = 0
        mem, pos, lines = self.members(c), 0, []
        size = self.h[c][2]
        poly = self.table(c)
        if poly:
            self.text.append('struct %s_vt { struct VE entry0; %s };' % (c, ' '.join('struct VE %s;' % v for v in poly)))
            mem = sorted(mem + [(8, 'struct %s_vt*' % c, 'vt', '')])
        for i, (off, ty, n, arr) in enumerate(mem):
            if off < pos:
                continue
            if off > pos:
                lines.append('u8 pad_%x[0x%x];' % (pos, off - pos))
                pos = off
            nxt = next((o for o, *_ in mem[i + 1:] if o > off), size)
            dims = [int(x, 0) if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', x) else 0 for x in re.findall(r'\[([^\]]*)\]', arr)]
            cnt = 1
            for x in dims:
                cnt *= x
            b = ty.rstrip('*')
            if ty.endswith('*'):
                one = 4
                if b in self.h:
                    self.fwd.add(b)
                b = C.get(b, b)
                known = b in self.h or b in ('Vec', 'void') or b in PRIM or b in C.values() or b.startswith('struct')
                t = (b if known else 'void') + ty[len(ty.rstrip('*')):]
            elif b in ('Vec', 'tagVec'):
                one, t = 16, 'Vec'
            elif b in PRIM:
                one, t = PRIM[b], C.get(b, b)
            elif b == 'Mtx':
                one, t = 64, 'Mtx'
            else:
                one = self.struct(b)
                t = b
            if not one or not cnt or nxt and off + one * cnt > nxt:
                continue
            lines.append('%s %s%s;' % (t, n, ''.join('[%d]' % x for x in dims)))
            pos = off + one * cnt
        if size > pos:
            lines.append('u8 pad_%x[0x%x];' % (pos, size - pos))
            pos = size
        self.fwd.add(c)
        self.text.append('struct %s { %s };' % (c, ' '.join(lines)))
        self.done[c] = pos
        return pos

    def out(self):
        while True:
            todo = [c for c in sorted(self.fwd) if c not in self.done]
            if not todo:
                break
            for c in todo:
                self.struct(c)
        return ''.join('typedef struct %s %s;\n' % (c, c) for c in sorted(self.fwd)) + '\n'.join(self.text) + '\n'


# ------------------------------------------------------------------ functions
def declared():
    """[(declaration, name)] of em10.cpp, by the number of the function."""
    t = open(SRC, encoding='utf-8').read()
    decl = {m[2]: m[0] for m in re.finditer(r'^(?:static )?(\w[\w ]*[\w*]) (\w+)\([^()\n]*\);$', t, re.M)}
    names = []
    for m in re.finditer(r'^INCLUDE_ASM\((\w+?)(?:__F\w*)?\);|^(?:static |extern "C" )?\w[\w ]*[\w*] (\w+)\([^()\n]*\)\n\{|^(\w+::~?\w+)\(.*\n\{|^[\w ]+\*? (\w+::\w+)\(.*\n\{', t, re.M):
        names.append(m[1] or m[2] or m[3] or m[4])
    return [(decl.get(n), n) for n in names]


@functools.lru_cache(None)
def returns():
    """{name: return type} of the functions in the headers."""
    r = {}
    for p in os.listdir(os.path.join(ROOT, 'include')):
        if p.endswith('.h'):
            t = open(os.path.join(ROOT, 'include', p), encoding='utf-8').read()
            cls = ''
            for l in t.splitlines():
                m = re.match(r'(?:class|struct) (\w+)', l)
                if m and not l.endswith(';'):
                    cls = m[1]
                if l.startswith('};'):
                    cls = ''
                m = re.match(r'(\s*)(?:virtual |inline |static |extern )*(\w[\w ]*?\s*\**)\s*(\w+)\(', l)
                if m and m[2].split()[0] not in ('return', 'if', 'else', 'while', 'new', 'delete', 'for', 'switch'):
                    r.setdefault((cls if m[1] else '', m[3]), m[2].replace(' ', ''))
    return r


def ctype(t):
    t = t.strip().replace(' ', '')
    b = t.rstrip('*')
    return C.get(b, b) + t[len(b):]


def context(img, f, ty, names, ret):
    """The declarations for m2c."""
    t = abi.context(img, f, abi.settled(img, f)[0])
    head, protos = [], []
    for l in t.splitlines():
        m = re.match(r'(.*?)(\w+)\((.*)\);$', l)
        if not m or l.startswith('typedef'):
            if l.startswith('typedef struct'):
                ty.fwd.add(l.split()[2])
            elif l.startswith('typedef'):
                head.append(l)
            continue
        n = m[2]
        if n in names:
            d = re.match(r'(?:static )?(.*?)\b(\w+)\((.*)\);', names[n])
            args = ', '.join(ctype(re.sub(r'\w+$', '', a.strip())) + ' ' + re.search(r'\w+$', a)[0] for a in d[3].split(',') if a.strip())
            protos.append('%s %s(%s);' % (ctype(d[1]), n, args or 'void'))
            continue
        q = dm.parse(next((r[2] for r in img.relocs(f) if isinstance(r[2], str) and re.sub(r'[$.]', '_', r[2]) == n), n))
        a = m[3].replace('tagVec', 'Vec')
        if a.strip() == '...':   # LogErr(...) is no C: m2c would stop
            a = ''
        k = ret.get((q.cls, q.base)) if q and q.base else None
        r = m[1].strip()
        if k and re.match(r'\w+\**$', k) and k not in ('void', 'T', 'T*'):
            b = k.rstrip('*')
            if k.endswith('*') and b in ty.h or b in PRIM:
                r = ctype(k)
                if b in ty.h:
                    ty.fwd.add(b)
        protos.append('%s %s(%s);' % (r, n, a))
    ty.fwd |= {CLS, WK, 'cPlayer', 'GLOBAL_WORK', 'cParts'}
    ty.fwd.discard('tagVec'), ty.fwd.discard('Vec')
    unknown = {x for x in ty.fwd if x not in ty.h}
    ty.fwd -= unknown
    return '\n'.join(head) + '''
typedef struct Vec { f32 x; f32 y; f32 z; f32 w; } Vec;
typedef f32 Mtx[4][4];
struct VE { s16 delta; s16 index; s32 (*call)(); };
''' + ''.join('typedef struct %s %s;\n' % (x, x) for x in sorted(unknown)) + ty.out() + '''
extern GLOBAL_WORK* pG;
extern cPlayer* pPL;
extern cPlayer* pSUB;
''' + '\n'.join(protos) + '\n'


def vector(m):
    """Two 64-bit moves = a Vec copied: the names of the members, when the offsets are inside a known class."""
    a, x, b, y, a2, x2, b2, y2 = m.groups()[1:]
    if (a, b, int(x, 16) + 8, int(y, 16) + 8) != (a2, b2, int(x2, 16), int(y2, 16)):
        return m[0]
    return '%s%s = %s;' % (m[1], *('%s->%s' % (p, MEMBER.get((p, int(o, 16)), 'unk' + o)) for p, o in ((a, x), (b, y))))


def opened(t):
    """`if (x) { nothing } else { ... }`: the source left there with break or return, or m2c turned an || round."""
    ls = t.split('\n')
    i = 0
    while i < len(ls) - 2:
        m = re.match(r'(\s*)(\} else )?if \((.*)\) \{$', ls[i])
        n = m and re.match(r'(\s*)\} else (.*)\{$', ls[i + 2])
        if not n or ls[i + 1].strip() or n[1] != m[1]:
            i += 1
            continue
        parts = re.split(r' && (?=\()', m[3])
        flip = {'!=': '==', '==': '!=', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}
        terms = [re.fullmatch(r'\(([^()]*(?:\([^()]*\))?[^()]*?) (==|!=|<=|>=|<|>) ([^()]*)\)', x) for x in parts]
        if len(parts) > 1 and all(terms) and n[2] == '':
            ls[i] = '%s%sif (%s) {' % (m[1], m[2] or '', ' || '.join('(%s %s %s)' % (x[1], flip[x[2]], x[3]) for x in terms))
            del ls[i + 1:i + 3]
            continue
        inside = any(re.match(r'\s{0,%d}switch ' % max(len(m[1]) - 1, 0), x) for x in ls[:i])
        end = next(k for k in range(i + 3, len(ls)) if ls[k] == m[1] + '}')
        if any(x.strip() not in ('', '}') for x in ls[end + 1:]):
            # code follows the chain: the empty branch only skips the others
            if m[2]:
                i += 2
                continue
            cond = ' || '.join('(%s %s %s)' % (x[1], flip[x[2]], x[3]) for x in terms) if all(terms) else '!(%s)' % m[3]
            ls[i:end + 1] = ['%sif (%s) {' % (m[1], cond), m[1] + '    ' + n[2] + '{'] + \
                ['    ' + x if x.strip() else x for x in ls[i + 3:end]] + [m[1] + '    }', m[1] + '}']
            i += 1
            continue
        ls[i + 1] = m[1] + '    ' + ('break;' if inside else 'return;')
        if m[2]:
            i += 2
            continue
        ls[i + 2] = m[1] + '}'
        if n[2]:
            ls.insert(i + 3, m[1] + n[2] + '{')
        else:
            j = next(k for k in range(i + 3, len(ls)) if ls[k] == m[1] + '}')
            ls[i + 3:j + 1] = [x[4:] if x.startswith('    ') else x for x in ls[i + 3:j]]
        i += 2
    return '\n'.join(ls)


MEMBER = {}
ENUM = [(r'STA_(?:CK|ON|OFF)', 'STATUS_FLAG', 2), (r'SYS_(?:CK|ON|OFF)', 'SYSTEM_FLAG', 2), (r'SPF_(?:CK|ON|OFF)', 'STOP_FLAG', 2),
        (r'DPF_(?:CK|ON|OFF)', 'DISP_FLAG', 2), (r'DBG_(?:CK|ON|OFF)', 'DEBUG_FLAG', 2),
        (r'(?:set|clear|check)Status', 'EM_STATUS', 1), (r'Ctrl12(?:Ck|Set)', 'CTRL12_ID', 1), (r'Ctrl12Cnt(?:Ck|Add)', 'CTRL12_ID_CNT', 1)]


def macros(t):
    """The macros of em10.h, and Rnd() % n without the compiler's check for n == 0."""
    t = re.sub(r'DataAdr\(em->field_0x480, (\d+)\)', r'EmMotion(em, \1)', t)
    t = re.sub(r'\(s32\) (?=[&s])', '', t)
    t = re.sub(r'(field_0xcc|Rnd\(\))(?:\[0\])? & (\w+) & 0xFF\b', r'\1 & \2', t)
    check = re.compile(r'^\s+(temp_\w+) = (.*? % \w+);\n\s+if \(\w+ == 0\) \{\n\s+M2C_BREAK\(0\);\n\s+\}\n', re.M)
    while True:
        m = check.search(t)
        if not m:
            break
        t = t[:m.start()] + re.sub(r'\(%s & 0xFF\)|\b%s\b' % (m[1], m[1]), lambda _: '(%s)' % m[2], t[m.end():], count=1)
    p = r'\(\((\w+(?:->\w+)*)\.x - (\w+(?:->\w+)*)\.x\) \* \(\1\.x - \2\.x\)\)'
    q = r' \+ \(\(\1\.%s - \2\.%s\) \* \(\1\.%s - \2\.%s\)\)'
    y, z = (q % ((c,) * 4) for c in 'yz')
    t = re.sub(p + y + z, r'SQ_DIST(&\1, &\2)', t)
    return re.sub(p + z, r'SQ_DIST_XZ(&\1, &\2)', t)


def tidy(t, names):
    if '{' not in t:
        return t
    """m2c's C as our source would say it."""
    for a, b in names.items():
        t = re.sub(r'\b%s\b' % a, re.search(r'(\w+)\(', b)[1], t)
    head = re.search(r'\((\w+\** ?(\w+))', t)
    for arg in re.findall(r'\b(\w+)[,)]', t[:t.index('{')]):
        m = re.search(r'^\s+(sp\w+|temp_\w+) = %s;\n' % arg, t, re.M)
        if m:
            t = t.replace(m[0], '', 1)
            t = re.sub(r'^\s+\S.* \**%s;\n' % m[1], '', t, count=1, flags=re.M)
            t = re.sub(r'\b%s\b' % m[1], arg, t)
    m = re.search(r'^(\s+)(sp\w+|temp_\w+) = &em->wk;\n', t, re.M)
    if m:
        t = t.replace(m[0], '', 1)
        t = re.sub(r'^\s+\S.* \**%s;\n' % m[2], '    %s* wk = &em->wk;' % WK + '\n', t, count=1, flags=re.M)
        t = re.sub(r'\b%s\b' % m[2], 'wk', t)
    # virtual calls
    for m in list(re.finditer(r'^\s+(\w+) = (.*)->vt;\n', t, re.M)):
        v, o = m.groups()
        call = re.compile(r'\b%s->(\w+)\.call\(%s->\w+\.delta \+ (?:\(\w+ \*\) ?)?%s(?:, )?' % (v, v, re.escape(o)))
        t, k = call.subn(lambda c: '%s->%s(' % (o, c[1]), t)
        if k:
            t = t.replace(m[0], '', 1)
            t = re.sub(r'^\s+\S.* \**%s;\n' % v, '', t, count=1, flags=re.M)
    t = re.sub(r'\(s32 \(\*\)\([^()]*\)\) ', '', t)
    t = re.sub(r'(\S+) = \1 \+ 1;', r'\1++;', t)
    t = re.sub(r'(\S+) = \1 - 1;', r'\1--;', t)
    t = re.sub(r'(\S+) = \1 ([-+|*/&]) (?=[^;]*;)', r'\1 \2= ', t)
    t = re.sub(r'&= ~?0xFFFF([0-9A-F]{4});', lambda x: '&= ~0x%X;' % (~int(x[1], 16) & 0xFFFF), t)
    t = re.sub(r'\b(0x[0-9A-F]+|\d+)U\b', r'\1', t)
    for call, enum, w in ENUM:
        t = re.sub(r'(\b%s\((?:[^(),]*, )?)(0x[0-9A-F]+|\d+)(?=[,)])' % call, lambda x: '%s%s_%0*X' % (x[1], enum, w, int(x[2], 0)), t)
    t = t.replace('f32 ', 'float ').replace(' != NULL', '').replace(' *em) {', '* em)\n{')
    t = re.sub(r'&= 0x(F[0-9A-F]{7});', lambda x: '&= ~0x%X;' % (~int(x[1], 16) & 0xFFFFFFFF), t)
    t = re.sub(r'&= 0x(F[0-9A-F]{3});', lambda x: '&= ~0x%X;' % (~int(x[1], 16) & 0xFFFF), t)
    t = re.sub(r'\(\((\S+) \^ (\w+)\) & \2\)', r'(!(\1 & \2))', t)
    t = re.sub(r'(\w+->field_0x480)->unk([0-9A-F]+) \+ \1', lambda x: 'DataAdr(%s, %d)' % (x[1], int(x[2], 16) // 4), t)
    t = t.replace('->unk7EB9', '->stage').replace('->unk7EB8', '->room')
    v = r'(\w+)->unk([0-9A-F]+) = \(s64\) (\w+)->unk([0-9A-F]+);'
    t = re.sub(r'^(\s+)' + v + r'\n\s+' + v, vector, t, flags=re.M)
    t = re.sub(r'^(\s+)(?:u8|s32) (temp_\w+);\n((?:.*\n)*?)\s+\2 = (.*);\n(\s+switch \()\2\)', r'\n\3\5\4)', t, flags=re.M)
    t = t.replace(' /* irregular */', '').replace('        /* fallthrough */\n', '')
    t = re.sub(r'\{ +\n', '{\n', t)
    t = re.sub(r'\b(\w+)::(\w+)\((?:\(\w+ ?\*\) ?)?&([\w\[\]>.-]+)(?:, )?', r'\3.\2(', t)
    t = re.sub(r'\b[a-z]\w*::(\w+)\((?:\(\w+ ?\*\) ?)?([\w\[\]>.-]+)(?:, )?', r'\2->\1(', t)
    t = re.sub(r'(\S+) = \(s8\) \((?:u8\) )?\1 \+ 1\);', r'\1++;', t)
    t = re.sub(r'\(([\w>.\-\[\]]+) & (0x[0-9A-F]+|\d+)\) != 0', r'\1 & \2', t)
    t = re.sub(r'\((?:tagVec|Vec|cModel|cEm|cCoord) \*\) ?(?=[&\w])', '', t)
    t = re.sub(r'(?<=[\w.])f\b(?=[;,) ])', 'f', t)
    return macros(re.sub(r'\n{3,}', '\n\n', opened(t)))



def post(t):
    t=re.sub(r'\+= 1;','++;',t); t=re.sub(r'-= 1;','--;',t)
    # motion data
    for m in list(re.finditer(r'^\s+(\w+) = (\w+)->field_0x480;\n',t,re.M)):
        v,o=m.groups()
        t2=re.sub(r'\(?(?:\([\w ]+\*?\) ?)*\b%s->unk([0-9A-F]+) \+ (?:\([\w ]+\) ?)?%s\b\)?'%(v,v),lambda x:'EmMotion(%s, %d)'%(o,int(x[1],16)//4),t)
        t2=re.sub(r'\(?(?:\([\w ]+\*?\) ?)*\b%s->unk0 \+ (?:\([\w ]+\) ?)?%s\b\)?'%(v,v),'EmMotion(%s, 0)'%o,t2)
        t2=re.sub(r'\*%s \+ (?:\([\w ]+\) ?)?%s\b'%(v,v),'EmMotion(%s, 0)'%o,t2)
        if t2!=t:
            t=t2.replace(m[0],'',1)
            t=re.sub(r'^\s+[\w ]+\*?%s;\n'%v,'',t,count=1,flags=re.M)
    t=t.replace('6.2831855f','PI2') if 0 else t
    t=re.sub(r'\(\(\(s64\) \(\((.*?) != 0\) << 0x20\) >> 0x20\) != 0\)',r'\1(BOOL)',t)
    t=re.sub(r'(\s+)(\w+)->r_no\[0\] = (\w+);\s+\2->r_no\[1\] = (\w+);\s+\2->r_no\[2\] = 0;\s+\2->r_no\[3\] = 0;',r'\1RNO(\2, \3, \4);',t)
    if 'em->wk.' in t:
        t=t.replace('em->wk.','wk->')
        t=re.sub(r'\)\n\{\n',')\n{\n    %s* wk = &em->wk;\n'%WK,t,count=1)
    t=t.replace('0xFFFFFFFF','-1')
    return t
def draft(spec, decl):
    img = im.load(IMAGE)
    fs = [f for f in img.funcs if f.addr >= 0x100][:LAST]
    names = {f.name: d for f, (d, n) in zip(fs, decl) if d}
    if ':' in spec:
        f = im.find(spec)
    else:
        i = int(spec) if spec.isdigit() else next((i for i, (_, n) in enumerate(decl) if n == spec), None)
        if i is None:
            sys.exit('draft0.py: no function ' + spec)
        f = fs[i]
    ty = Types()
    for v, c in (('em', CLS), ('wk', WK), ('pPL', 'cPlayer'), ('pSUB', 'cPlayer'), ('pG', 'GLOBAL_WORK')):
        MEMBER.update({(v, off): n for off, _, n, _ in ty.members(c)})
    ctx = context(img, f, ty, names, returns())
    old, abi.context = abi.context, lambda *a: ctx
    try:
        text, bad = funcasm.draft_end(img, f, funcasm.draft_start(img, f, 'void'))
    finally:
        abi.context = old
    if '--context' in sys.argv:
        print(ctx)
    return '/* %s, %d bytes%s */\n%s' % (f.ref, f.size, ', NOT RELIABLE: ' + '; '.join(sorted(set(bad))) if bad else '', post(tidy(text, names)))


def main(a):
    if not a or a[0] in ('-h', '--help'):
        print(__doc__)
        return
    d = declared()
    if a[0] == '--all':
        for x in open('scratch/%s.list' % IMAGE).read().split():
            p = 'scratch/d/%s.txt' % x.replace(':0x', '.')
            if os.path.exists(p):
                continue
            try:
                s = draft(x, d)
            except (Exception, SystemExit) as e:
                s = 'FAIL %r' % e
            open(p, 'w', encoding='utf-8').write(s + '\n')
        return
    for x in a:
        if not x.startswith('--'):
            print(draft(x, d))


if __name__ == '__main__':
    main(sys.argv[2:])
