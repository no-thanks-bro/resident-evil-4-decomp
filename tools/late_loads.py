#!/usr/bin/env python3
"""The compiler of the game's C++: a copy of SN's build 1.36 with one rule switched off.

    python3 tools/late_loads.py        makes the copy when it is not there (configure.py and cc.py do it too)

Build 1.36 is the closest compiler that can be had, but it is not the one of the game. It has a rule
(fixed_scalar_and_varying_struct_p in GCC's alias.c) which says that a store to a member through a
pointer cannot change a plain variable. It therefore loads such a variable before the store, or keeps the
value it has. The game's code loads the variable after the store in every place found so far. The copy has the first
three bytes of this function replaced by "return 0"; nothing else is changed.

The original, tools/compilers/ee-gcc2.95.3-136/, is only read. The copy is build/compilers/late_loads/cc1plus.exe,
outside of git like the original. Both are checked by their sha1, the copy at every use.
"""
import hashlib
import os
import sys
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FROM = "tools/compilers/ee-gcc2.95.3-136/lib/gcc-lib/ee/2.95.3/cc1plus.exe"
COPY = "build/compilers/late_loads/cc1plus.exe"         # the profile in config/compiler.json names it
SHA1_FROM = "2e7192cd633a2a04f2a78fe84e4ac0fdbd6867ad"
SHA1_COPY = "f9b789b583984794204bfd9e968a1abc8a4a8d00"
START = bytes.fromhex("538b5c240c55568b7424108b6b08578b46048b7e08f6c480")     # of the function: push ebx; mov ebx, [esp+12]; ...
RETURN_0 = bytes.fromhex("31c0c3")                                            # xor eax, eax; ret


def changed(data):
    """The contents of the original -> those of the copy. Raises ValueError."""
    if hashlib.sha1(data).hexdigest() != SHA1_FROM:
        raise ValueError("%s is not build 1.36 (sha1)" % FROM)
    if data.count(START) != 1:
        raise ValueError("the function is not there exactly once")
    i = data.index(START)
    data = data[:i] + RETURN_0 + data[i + len(RETURN_0):]
    if hashlib.sha1(data).hexdigest() != SHA1_COPY:
        raise ValueError("the copy is not as expected (sha1)")
    return data


def read(path):
    try:
        with open(path, "rb") as f:
            return f.read()
    except OSError:
        return b""


def make(root=ROOT):
    """The copy, made anew when it is missing or damaged -> its path in the repo. Raises ValueError."""
    dst = os.path.join(root, COPY)
    if hashlib.sha1(read(dst)).hexdigest() != SHA1_COPY:
        data = changed(read(os.path.join(root, FROM)))
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        fd, tmp = tempfile.mkstemp(dir=os.path.dirname(dst))        # several may do this at the same time
        with os.fdopen(fd, "wb") as f:
            f.write(data)
        os.chmod(tmp, 0o755)
        os.replace(tmp, dst)
    return COPY


if __name__ == "__main__":
    try:
        print(make())
    except ValueError as e:
        sys.exit("late_loads.py: %s" % e)
