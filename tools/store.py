#!/usr/bin/env python3
"""What a result of the build depends on, as hashes: the parts of its key.

    scripts('try', 'cc')    our own scripts: these and every script of tools/ that they import, by content
    container()             the programs of the container, by the list of their versions
    rows(table, image)      the rows of a table in config/ that belong to one image
    digest(...)             one hash of several parts
"""
import ast
import csv
import functools
import hashlib
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
VERSIONS = '/opt/toolchain-versions.txt'                # written when the container's image is made


def read(path):
    with open(path, 'rb') as f:
        return f.read()


def digest(*parts):
    h = hashlib.sha256()
    for p in parts:
        p = p if isinstance(p, bytes) else p.encode('utf-8', 'surrogateescape') if isinstance(p, str) else repr(p).encode()
        h.update(b'%d:' % len(p) + p)
    return h.hexdigest()[:40]


@functools.lru_cache(None)
def closure(*names):
    """The scripts with these names and all of tools/ that they import, anywhere in the text -> [path]."""
    todo, done = list(names), {}
    while todo:
        n = todo.pop()
        p = os.path.join(ROOT, 'tools', n + '.py')
        if n in done or not os.path.isfile(p):
            continue
        done[n] = p
        for x in ast.walk(ast.parse(read(p))):
            if isinstance(x, ast.Import):
                todo += [a.name.split('.')[0] for a in x.names]
            elif isinstance(x, ast.ImportFrom):
                todo.append((x.module or '').split('.')[0])
    return [done[n] for n in sorted(done)]


@functools.lru_cache(None)
def scripts(*names):
    return digest(*[x for p in closure(*names) for x in (os.path.basename(p), read(p))])


@functools.lru_cache(None)
def container():
    return digest(read(VERSIONS))


@functools.lru_cache(None)
def table(name, column='image'):
    """{image: hash of its rows} of config/<name>, with the head of the table."""
    out = {}
    with open(os.path.join(ROOT, 'config', name), newline='', encoding='utf-8') as f:
        r = csv.reader(f)
        head = next(r)
        k = head.index(column)
        for x in r:
            out.setdefault(x[k], [head]).append(x)
    return {i: digest(x) for i, x in out.items()}


def rows(name, image, column='image'):
    return table(name, column).get(image, '')
