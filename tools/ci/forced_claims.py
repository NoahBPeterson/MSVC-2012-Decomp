#!/usr/bin/env python3
"""The forced markers a pull request has to prove: forced_claims.py BASE.json [CHANGED.txt]
BASE.json: main's markers (gate.py --list). CHANGED.txt: the source files the pull request changes (pr_files.py).
One address per line: the markers it adds or changes, and every forced function its changes can reach: those of a changed
source file, of a changed file of lines (docs/forced/), and of those that can include a changed header (build.reach). With
--all every forced marker of the tree. The check proves them with c2scope's tools/prove_layout.py (docs/acceptance.md)."""
import json, os, sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "lib"))
import build, markers


def claims(base=None, changed=()):
    marks = markers.read()[0]
    full = {int(k, 16): v for k, v in json.load(open(base)).items() if k != "data"} if base else {}
    heads = {p.lower() for p in changed if not p.endswith((".cpp", ".c", ".txt"))}
    hit = {}

    def reached(path):                     # None: it may include anything
        if path not in hit:
            r = build.reach(path) if heads else ()
            hit[path] = r is None or not heads.isdisjoint(r)
        return hit[path]

    def lines(note):
        return any(x.split()[1:] and x.split()[0] == "lines" and x.split()[1] in changed for x in note.split(";") if x.strip())
    return [va for va, m in sorted(marks.items()) if m[0] == "forced" and (
        base is None or m[2] in changed or full.get(va) != "forced " + m[1] or lines(m[1]) or reached(m[2]))]


if __name__ == "__main__":
    changed = open(sys.argv[2], encoding="utf-8").read().splitlines() if len(sys.argv) > 2 else ()
    for va in claims(None if sys.argv[1] == "--all" else sys.argv[1], set(changed)):
        print("0x%08x" % va)
