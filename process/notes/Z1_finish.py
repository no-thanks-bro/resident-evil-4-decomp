#!/usr/bin/env python3
"""The last step of the project: takes everything about the way of working out of the repository. Run once in the root of
the checkout (process/notes/Z1_finish.md says when and how). It edits and removes files and commits nothing. An
assertion names a place that has changed meanwhile: `git reset --hard`, correct this file, run it again."""
import os
import re
import subprocess

GONE = """process CLAUDE.md STATE.md .claude
          tools/land.sh tools/lane.sh tools/push.sh tools/check_personal.sh tools/agent_cost.py
          tools/draft0.py tools/draft_room.py tools/newunit.py tools/motion_table.py tools/headers.py""".split()
assert os.path.isdir('process') and os.path.isfile('configure.py'), 'run it in the root of the checkout'


def sub(p, pairs):
    t = open(p, encoding='utf-8', newline='').read()
    for a, b in pairs:
        assert t.count(a) == 1, (p, a, t.count(a))
        t = t.replace(a, b)
    open(p, 'w', encoding='utf-8', newline='').write(t)


def cut(p, a, b):          # from a up to b, b stays
    t = open(p, encoding='utf-8', newline='').read()
    i = t.index(a); j = t.index(b, i)
    open(p, 'w', encoding='utf-8', newline='').write(t[:i] + t[j:])


# card.py: without the part about saved versions
sub('tools/card.py', [
 ("  parked    head comment of a saved version, and what the leads file says about the function or its unit\n", ""),
 ("PARTS = 'parked near", "PARTS = 'near"),
 ("import glob\n", ""),
 ("    if 'parked' in parts:\n        p = parked(f, names, unit)\n        if p:\n            part('saved work', p)\n", ""),
 ("one C++ unit with finished functions, a saved version, a lead.", "one C++ unit with finished functions."),
 ("        'process/parked/em_wep/move__6cEmWep.cpp': '/* best 71, class regs.\\n   next: the loop counter as short */\\nvoid cEmWep::move() {}\\n',\n", ""),
 ("        'process/leads.md': '# Leads\\n- em_wep: the flags are a bit field\\n- other: nothing\\n',\n", ""),
 ("'include/em_wep.h:9', 'lead: - em_wep: the flags')", "'include/em_wep.h:9')"),
 ("'still assembly, src/em_wep.cpp:13', 'saved version: process/parked/em_wep/move__6cEmWep.cpp', 'next: the loop counter',\n", "'still assembly, src/em_wep.cpp:13',\n"),
])
cut('tools/card.py', "def parked(f, names, unit):", "def near(")

# members.py: the same
sub('tools/members.py', [
 ("Parked functions (process/parked/) are compiled in the place of their INCLUDE_ASM line.\n", ""),
 ('PARKED = "process/parked/"\n', ""),
 (', (PARKED, ("cpp",))):', "):"),
 ('            if not p.startswith(PARKED) or "{" in t:\n                self.scan(p, t)\n', "            self.scan(p, t)\n"),
 ("    parked = parked_places(texts)\n", ""),
 (" or extra.get(k[0]) in where}", "}"),
 ("            if not p.startswith(PARKED):\n                put(p, tagged(p, left))\n", "            put(p, tagged(p, left))\n"),
 ("            here = extra_src(p, parked)\n", ""),
 ("    heads = {p: set(re.findall(r'#include\\s+\"([^\"]+)\"', t)) for p, t in texts.items()}\n", ""),
 ("if k[0] == here and k[1]", "if k[0] == p and k[1]"),
 ("k = types.owner(c, name, here) or types.owner(c.split(\"::\")[-1], name, here)", "k = types.owner(c, name, p) or types.owner(c.split(\"::\")[-1], name, p)"),
])
cut('tools/members.py', "def parked_places(texts):", "def resolve(")
cut('tools/members.py', "    extra = {}                     # a source with a parked", "    nobody, logs = set(), {}")
cut('tools/members.py', "        for name, p in extra.items():", "        new = 0\n")
cut('tools/members.py', "def extra_src(p, parked):", re.search(r"def extra_src.*?\n\n\n(.{12})", open('tools/members.py', encoding='utf-8', newline='').read(), re.S)[1])

sub('tools/image.py', [("(see decode_local and process/notes/setup_tools_analysis.md)", "(see decode_local)")])
sub('tools/try.py', [("STALLED: change the approach or park (best", "STALLED: change the approach (best")])
sub('tools/selftest.py', [("^STALLED: change the approach or park \"", "^STALLED: change the approach \"")])

# check_rules.py: no rule about words of the working process, and nothing "lands"
sub('tools/check_rules.py', [
 ("(tools/verify.sh runs this; protected file)", "(tools/verify.sh runs this)"),
 ("FAIL (nothing lands):", "FAIL:"),
 ("  - words of the working process (agent, batch, lane, parked, queue, scores in %): the code\n    must read as if only the game existed, so that no clean-up is needed at the end;\n", ""),
 ("                    if PROCESS.search(c):\n                        bad.append(\"%s:%d: a word of the working process in a comment\" % (rel, i))\n", ""),
])
cut('tools/check_rules.py', "PROCESS = re.compile(", "RAW = re.compile(")

# dk.sh: a worktree lies anywhere and gives its container its own name
sub('tools/dk.sh', [
 ('ID="lane-$(basename "$ROOT")"', 'ID="$(basename "$ROOT")"'),
 ('case "$cwd/" in "$ROOT"/*) [ "${cwd#"$ROOT"/.lanes}" = "$cwd" ] && WD="/work${cwd#"$ROOT"}" ;; esac', 'case "$cwd/" in "$ROOT"/*) WD="/work${cwd#"$ROOT"}" ;; esac'),
])
t = open('.gitignore', encoding='utf-8', newline='').read()
for l in ("/.lanes/\n", ".claude/settings.local.json\n", ".claude/worktrees/\n"):
    assert t.count(l) == 1, l; t = t.replace(l, "")
t = t.replace("# Further working copies and scratch space\n", "# Scratch space\n")
open('.gitignore', 'w', encoding='utf-8', newline='').write(t)
sub('.gitattributes', [("process/leads.md  merge=union\nprocess/idioms.md merge=union\n", "")])
t = open('docs/tools.md', encoding='utf-8', newline='').read()
i = t.index("\n## First versions from the assembly")
open('docs/tools.md', 'w', encoding='utf-8', newline='').write(t[:i])
sub('README.md', [("copy of the original code. Work in progress.", "copy of the original code.")])
subprocess.run(['git', 'rm', '-rq', *GONE], check=True)
subprocess.run(['git', 'reset', '-q'], check=True)            # not staged: land.sh does it, path by path
