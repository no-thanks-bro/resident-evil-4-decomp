"""Flags of the rooms that are still numbers. R4_flags.py r3 | R4_flags.py r317 -c [lines around]"""
import glob
import re
import sys

USE = re.compile(r'\b(RSF|RMF)_(?:ON|OFF|CK|REV)\(((?:[^()]|\([^()]*\))*)\)')
OTHER = re.compile(r'SceSetItemEvent\(|SceSetEventCancel\(|room_flag\b|\bflag_no\b|SceExecEvent\(')
HEAD = re.compile(r'^[A-Za-z_][^;]*\(.*\)(?: const)?(?: \{.*)?$')

pattern = sys.argv[1]
context = '-c' in sys.argv
around = int(sys.argv[-1]) if sys.argv[-1].isdigit() else 5

for path in sorted(glob.glob(f'src/modules/{pattern}*.cpp')):
    lines = open(path, encoding='utf-8').read().split('\n')
    left, named, spots = set(), 0, set()
    for i, line in enumerate(lines):
        for m in USE.finditer(line):
            arg = m[2].split(',')[-1].strip()
            if re.fullmatch(r'0x[0-9A-Fa-f]+|\d+', arg):
                left.add((m[1], int(arg, 0)))
            else:
                named += 1
            spots.add(i)
        if OTHER.search(line):
            spots.add(i)
    if not spots:
        continue
    print(f"== {path}: named {named}, numbers: {' '.join(f'{k}{n}' for k, n in sorted(left))}")
    if not context:
        continue
    show = {j for i in spots for j in range(max(0, i - around), min(len(lines), i + around + 1))}
    head, printed, last = None, None, -2
    for i, line in enumerate(lines):
        if HEAD.match(line) and i + 1 < len(lines) and (lines[i + 1] == '{' or '{' in line):
            head = i
        if i in show and line.strip():
            if head is not None and head != printed:
                if head not in show or head < i:
                    print(f'{head + 1}: {lines[head]}')
                printed = head
            elif i > last + 1:
                print('  ..')
            if i != head:
                print(f'{i + 1}:{line}')
            last = i
