#!/usr/bin/env python3
"""Bring a pull request's source files into a checkout of main, for the check.

The check runs main's tools (pull_request_target), so a pull request cannot change what checks it. Only files under
src/ with a source or header extension are taken from it, and the lines of forced functions (docs/forced/ADDRESS.txt), which
belong to the source: markers.py says what may stand in them. Documentation (the rest of docs/, and the .md files at the top) is
listed for the maintainer who merges and left out; a pull request with nothing else passes with nothing compiled
(--docs-only-out names a file written then, for the workflow to skip the compile). Anything else (tools/, data/,
.github/, ...) fails the check with a message for a maintainer; with --maintainer (the `maintainer-change` label)
those files are listed and left out too, and the sources are checked as usual.

usage: pr_files.py BASE_REF HEAD_REF [--changed-out FILE] [--docs-only-out FILE] [--maintainer]

What is taken is the three-way merge of the two, not the pull request's own copy: that is what would land on main, and
a branch cut from an older main would otherwise undo later work in the files it touches. Symbolic links are refused.
"""
import argparse, os, re, subprocess, sys

DOCS = re.compile(r"docs/[A-Za-z0-9_./-]+\.(md|txt|png|svg|jpg)|[A-Za-z0-9_-]+\.md")
ALLOWED = re.compile(r"src/[A-Za-z0-9_./-]+\.(cpp|c|h|hpp|inl)|src/[A-Za-z0-9_./-]+/(manifest|forced|nonmatching|partial)\.txt|docs/forced/[0-9a-f]{8}[a-z]?\.txt")


def git(*a, **k):
    return subprocess.run(["git", *a], capture_output=True, text=True, check=True, **k).stdout


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("base")
    ap.add_argument("head")
    ap.add_argument("--changed-out")
    ap.add_argument("--docs-only-out")
    ap.add_argument("--maintainer", action="store_true")
    a = ap.parse_args()
    mb = git("merge-base", a.base, a.head).strip()
    paths = [p for p in git("diff", "--name-only", "--no-renames", "-z", mb, a.head).split("\0") if p]
    fine = [p for p in paths if ALLOWED.fullmatch(p) and ".." not in p]
    docs = [p for p in paths if p not in fine and DOCS.fullmatch(p) and ".." not in p]
    other = [p for p in paths if p not in fine and p not in docs]
    if docs:
        print("Documentation, for the maintainer who merges to read (not compiled):")
        for p in docs:
            print("  " + p)
    if other:
        print("Files outside src/ (only sources and headers there are a contribution):")
        for p in other:
            print("  " + p)
        if not a.maintainer:
            print("A maintainer has to review these: put them into a pull request of their own.")
            return 1
    m = subprocess.run(["git", "merge-tree", "--write-tree", "--name-only", a.base, a.head], capture_output=True, text=True)
    if m.returncode:
        print("This does not merge cleanly into main. Conflicting files:")
        print("\n".join("  " + p for p in m.stdout.splitlines()[1:] if p.strip()))
        return 1
    tree = m.stdout.split()[0]
    if docs and not fine and not other:
        print("Documentation only: nothing to compile")
        if a.docs_only_out:
            open(a.docs_only_out, "w").close()
        if a.changed_out:
            open(a.changed_out, "w").close()
        return 0
    for p in fine:
        entry = git("ls-tree", tree, "--", p).split()
        if not entry:                                   # deleted by the pull request
            if os.path.lexists(p):
                os.remove(p)
            continue
        if entry[0] not in ("100644", "100755"):
            print("%s is not a plain file" % p)
            return 1
        data = subprocess.run(["git", "cat-file", "blob", entry[2]], capture_output=True, check=True).stdout
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "wb") as f:
            f.write(data)
    if a.changed_out:
        with open(a.changed_out, "w") as f:
            f.write("".join(p + "\n" for p in fine))
    print("%d source files taken from the pull request" % len(fine))
    return 0


if __name__ == "__main__":
    sys.exit(main())
