#!/usr/bin/env python3
"""Write build.ninja and everything it needs. Then `ninja` rebuilds the game's files in build/out/.

    tools/dk.sh python3 configure.py && tools/dk.sh ninja

One object per source file of the game (config/units.csv, in link order):
  src/<unit>.cpp or .c when it exists, compiled by tools/cc.py (config/compiler.json);
  else its assembly in asm/, which tools/split.py makes from the disc.
The linker script gives every unit its original address in every section, so that a unit of the
wrong size shows up at its own place and does not move the others.
"""
import json
import os
import sys

ROOT = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import image as im  # noqa: E402
import split  # noqa: E402

AS = 'mips-ps2-decompals-as -EL -march=r5900 -mabi=eabi -G0 -no-pad-sections -I include -I .'
LD = 'mips-ps2-decompals-ld -EL'
NAME = 'SLUS_211.34'
RULES = '''# written by configure.py
builddir = build
ninja_required_version = 1.10

rule configure
  command = python3 configure.py
  generator = 1
  description = configure
rule as
  command = %s $in -o $out
  description = as $out
rule cc
  command = python3 tools/cc.py $in -o $out --dep $out.d
  depfile = $out.d
  deps = gcc
  description = cc $in
rule ld
  command = %s -T $script -Map $map -o $out
  description = ld $out
rule raw
  command = mips-ps2-decompals-objcopy -O binary $in $out
  description = $out
''' % (AS, LD)


def write(path, text, always=False):
    """Only when it changed, so that ninja does not rebuild for nothing."""
    p = os.path.join(ROOT, path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    if not always and os.path.exists(p):
        with open(p, encoding='utf-8') as f:
            if f.read() == text:
                return
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)


def source(unit):
    for ext in ('.cpp', '.c', '.s'):
        if os.path.exists(os.path.join(ROOT, 'src', unit + ext)):
            return 'src/' + unit + ext
    return None


def linker_script(m, table, objs):
    """ELF file = header, sections, then the parts that are not loaded. The output is taken out raw."""
    w = ['/* written by configure.py */', 'OUTPUT_ARCH(mips:5900)', 'ENTRY(ENTRYPOINT)',
         'INCLUDE asm/undefined_funcs.txt', 'INCLUDE asm/undefined_syms.txt', '_gp = 0x%X;' % m.gp]
    for x in m.symbols:                             # a second name for one address
        if x.kind in ('global', 'weak') and m.section(x.addr) and m.sym_at(x.addr) != x.name:
            w.append('%s = %s;' % (x.name, m.sym_at(x.addr)))
    w += ['SECTIONS', '{',
          '  .elf_header 0 : AT(0) { build/asm/elf_header.o(.data) }']
    for s in sorted(m.sections, key=lambda s: m.sections[s]):
        a, e = m.sections[s]
        nobits = s in ('.bss', '.sbss')
        w.append('  %s 0x%X %s: AT(0x%X)' % (s, a, '(NOLOAD) ' if nobits else '', a - m.bias))
        w.append('  {')
        if s == '.sndata':
            w.append('    build/asm/sndata.o(.sndata)')
        for u, d in table:
            if s in d and d[s][0] < d[s][1]:
                w.append('    . = 0x%X; %s(%s%s)' % (d[s][0] - a, objs[u], s, ' COMMON' if s == '.bss' else ''))
        w.append('    . = MAX(., 0x%X);' % (e - a))
        w.append('  }%s' % ('' if nobits else ' = 0'))
    for off, n in split.raw_segments(m.data):
        w.append('  .raw_%s 0x%X : AT(0x%X) { build/asm/%s.o(.data) }' % (n, 0x10000000 + off, off, n))
    w += ['  /DISCARD/ : { *(*) }', '}']
    return '\n'.join(w) + '\n'


def main():
    split.split()
    m, table = im.load('main'), split.units()
    n = [RULES]
    objs, manifest = {}, []
    for u, d in table:
        src = source(u)
        if src:
            objs[u] = 'build/src/%s.o' % u
            n.append('build %s: cc %s | tools/cc.py config/compiler.json' % (objs[u], src))
            manifest.append({'src': src, 'images': ['main']})
        else:
            objs[u] = 'build/asm/%s.o' % u
            n.append('build %s: as %s | include/macro.inc' % (
                objs[u], ' '.join(split.FILE[s] % u for s in split.SECTIONS if s in d and d[s][0] < d[s][1])))
    raw = [x for _, x in split.raw_segments(m.data)] + ['elf_header']
    for x in raw:
        write('build/asm/%s.s' % x, '.section .data\n.incbin "asm/bin/%s.bin"\n' % x)
        n.append('build build/asm/%s.o: as build/asm/%s.s | asm/bin/%s.bin' % (x, x, x))
    n.append('build build/asm/sndata.o: as asm/sndata.s | include/macro.inc')
    write('build/%s.ld' % NAME, linker_script(m, table, objs))
    every = list(objs.values()) + ['build/asm/%s.o' % x for x in raw] + ['build/asm/sndata.o']
    n.append('build build/%s.elf: ld | $\n  %s $\n  build/%s.ld asm/undefined_funcs.txt asm/undefined_syms.txt\n'
             '  script = build/%s.ld\n  map = build/%s.map' % (NAME, ' $\n  '.join(every), NAME, NAME, NAME))
    n.append('build build/out/%s: raw build/%s.elf' % (NAME, NAME))
    n.append('build build.ninja: configure | configure.py tools/split.py tools/image.py config/units.csv config/sections.csv')
    n.append('default build/out/%s' % NAME)
    write('build.ninja', '\n'.join(n) + '\n', always=True)       # its time must be newer than its inputs
    write('build/manifest.json', json.dumps({'units': manifest}, indent=1) + '\n')
    print('configure: %d units, %d of them from src/' % (len(table), len(manifest)))


if __name__ == '__main__':
    main()
