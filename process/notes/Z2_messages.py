#!/usr/bin/env python3
"""Prints the texts of the game in one file of the disc: evidence for names (the text of an action is message ACTION_TYPE + 0x16).

    python3 process/notes/Z2_messages.py iso/<image>.iso Core.dat 10       file in BIO4DAT.AFS, part of it; no arguments: the names

A text file holds an offset for each language (1 = English), then the number of texts and their offsets. Codes: 0x01 end, below 0x80
commands, 0x80 space, 0x83 digits, 0xA7 A to Z, 0xC1 a to z.
"""
import glob
import struct
import sys


def u32(d, o):
    return struct.unpack_from("<I", d, o)[0]


def find_afs(f):
    """The place of DATA/BIO4DAT.AFS in the image"""
    f.seek(16 * 2048)
    root = f.read(2048)[156:190]
    dirs = [(u32(root, 2), u32(root, 10))]
    while dirs:
        lba, size = dirs.pop()
        f.seek(lba * 2048)
        d = f.read(size)
        o = 0
        while o < size:
            if d[o] == 0:
                o = (o // 2048 + 1) * 2048
                continue
            name = d[o + 33:o + 33 + d[o + 32]]
            if d[o + 25] & 2 and name not in (b"\0", b"\1"):
                dirs.append((u32(d, o + 2), u32(d, o + 10)))
            elif name.startswith(b"BIO4DAT.AFS"):
                return u32(d, o + 2) * 2048
            o += d[o]


def char(c):
    for first, start, num in ((0xA7, "A", 26), (0xC1, "a", 26), (0x83, "0", 10)):
        if first <= c < first + num:
            return chr(ord(start) + c - first)
    return " " if c == 0x80 else "<%X>" % c


def main():
    with open(sys.argv[1] if len(sys.argv) > 1 else glob.glob("iso/*.iso")[0], "rb") as f:
        afs = find_afs(f)
        f.seek(afs + 4)
        num = u32(f.read(4), 0)
        table = struct.unpack("<%dI" % (2 * num + 2), f.read(8 * num + 8))
        f.seek(afs + table[2 * num])
        names = [f.read(48)[:32].split(b"\0")[0].decode("latin1") for _ in range(num)]
        if len(sys.argv) < 4:
            print("\n".join(names))
            return
        no = names.index(sys.argv[2])
        f.seek(afs + table[2 * no])
        d = f.read(table[2 * no + 1])
    part = u32(d, 4 * int(sys.argv[3]))
    text = part + u32(d, part + 4 * (int(sys.argv[4]) + 1 if len(sys.argv) > 4 else 2))
    for i in range(u32(d, text + 4)):
        o = text + u32(d, text + 8 + 4 * i)
        line = ""
        while o < len(d) and (c := struct.unpack_from("<H", d, o)[0]) != 1:
            line += char(c)
            o += 2
        print("0x%X: %s" % (i, line))


main()
