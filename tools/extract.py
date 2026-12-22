#!/usr/bin/env python3
"""Take the files the decompilation needs out of the disc image. Runs on the host (plain
Python 3, no packages) because the image is large.

    python tools/extract.py                 iso/*.iso -> disc/, config/checksums.sha1, config/modules.csv
    python tools/extract.py --list          every file on the disc and every entry of BIO4DAT.AFS
    python tools/extract.py --all           also the big archives themselves (4.3 GB; not needed)

disc/            the boot ELF, SYSTEM.CNF, MODULES.DAT, IOPRP.IMG
disc/modules/    the loadable code modules (*.rel) of DATA/BIO4DAT.AFS, each distinct one once
"""
import csv
import glob
import hashlib
import os
import struct
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
SEC = 2048


class Iso:
    def __init__(self, path):
        self.f = open(path, "rb")
        pvd = self.at(16 * SEC, SEC)
        assert pvd[1:6] == b"CD001", "not an ISO9660 image"
        self.files = {}
        self._dir(struct.unpack("<I", pvd[158:162])[0], struct.unpack("<I", pvd[166:170])[0], "")

    def at(self, off, n):
        self.f.seek(off)
        return self.f.read(n)

    def _dir(self, lba, size, base):
        d, i, k = self.at(lba * SEC, size), 0, 0
        while i < len(d):
            n = d[i]
            if n == 0:
                i = (i // SEC + 1) * SEC
                continue
            r = d[i:i + n]
            i += n
            k += 1
            if k <= 2:
                continue
            name = r[33:33 + r[32]].decode("latin1").split(";")[0]
            a, s = struct.unpack("<I", r[2:6])[0], struct.unpack("<I", r[10:14])[0]
            if r[25] & 2:
                self._dir(a, s, base + name + "/")
            else:
                self.files[base + name] = (a * SEC, s)


def afs(iso, name):
    """[(entry name, absolute offset, size)] of an AFS archive."""
    off, _ = iso.files[name]
    magic, n = struct.unpack("<4sI", iso.at(off, 8))
    assert magic == b"AFS\0"
    t = struct.unpack("<%dI" % (2 * n + 2), iso.at(off + 8, 8 * n + 8))
    names = iso.at(off + t[2 * n], 48 * n)
    return [(names[48 * i:48 * i + 32].split(b"\0")[0].decode("latin1"), off + t[2 * i], t[2 * i + 1])
            for i in range(n)]


def put(path, data):
    p = os.path.join(ROOT, path)
    os.makedirs(os.path.dirname(p), exist_ok=True)
    with open(p, "wb") as f:
        f.write(data)
    return hashlib.sha1(data).hexdigest()


def main():
    isos = glob.glob(os.path.join(ROOT, "iso", "*.iso"))
    if len(isos) != 1:
        sys.exit("expected exactly one disc image in iso/, found %d" % len(isos))
    iso = Iso(isos[0])
    entries = afs(iso, "DATA/BIO4DAT.AFS")
    if "--list" in sys.argv:
        for n, (o, s) in iso.files.items():
            print("%12d  %s" % (s, n))
        for n, o, s in entries:
            print("%12d  BIO4DAT.AFS/%s" % (s, n))
        return
    sums = []
    for n, (o, s) in iso.files.items():
        if n.startswith("DATA/") and "--all" not in sys.argv:
            continue
        h = put("disc/" + n, iso.at(o, s))
        if n.startswith("SLUS"):
            sums.append((h, n))
    mods, by_hash = {}, {}
    for n, o, s in entries:
        if not n.lower().endswith(".rel") or s == 0:
            continue
        data = iso.at(o, s)
        h = hashlib.sha1(data).hexdigest()
        if h in by_hash:
            mods[by_hash[h]][3].add(n)
            continue
        name = n if n not in mods else n[:-4] + "_%d.rel" % (sum(m.startswith(n[:-4] + "_") for m in mods) + 2)
        by_hash[h] = name
        nsym = struct.unpack("<I", data[16:20])[0] if data[:4] == b"SNR2" else 0
        nrel = struct.unpack("<I", data[8:12])[0] if data[:4] == b"SNR2" else 0
        mods[name] = [s, nsym, nrel, set()]
        put("disc/modules/" + name, data)
        sums.append((h, "modules/" + name))
    os.makedirs(os.path.join(ROOT, "config"), exist_ok=True)
    with open(os.path.join(ROOT, "config/checksums.sha1"), "w", newline="\n") as f:
        f.write("".join("%s  %s\n" % x for x in sums))
    with open(os.path.join(ROOT, "config/modules.csv"), "w", newline="\n") as f:
        w = csv.writer(f, lineterminator="\n")
        w.writerow(["name", "size", "symbols", "relocs", "also_named"])
        for n, m in mods.items():
            w.writerow([n, m[0], m[1], m[2], " ".join(sorted(m[3] - {n}))])
    print("boot ELF + %d distinct modules (%d bytes) -> disc/, %d hashes -> config/checksums.sha1"
          % (len(mods), sum(m[0] for m in mods.values()), len(sums)))


if __name__ == "__main__":
    main()
