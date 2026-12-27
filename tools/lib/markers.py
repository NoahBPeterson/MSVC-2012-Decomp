"""The markers in src/: one comment line per function says where it lives in c2.dll and how far it is.

  // @ 0x101d6c70 exact                       byte for byte the original
  // @ 0x10160c40 layout                      the same up to where the blocks stand (docs/acceptance.md)
  // @ 0x1004cd00 forced 0,3,1,4,2            byte-exact once c2 is made to place the blocks in this order
  // @ 0x10153c20 forced 0,3,1,5,7,2/4,6; reg * ecx
                                              ... and to make these other choices (c2force lines without the function)
  // @ 0x100421e0 open regalloc: two values swapped in the second loop
  // @ 0x1006d150 open 86% frame: ...          86% of the original's instructions are in ours (order, registers and
                                              offsets left out: tools/check.py closeness); check.py --record writes it

  // @ 0x10012788 data                        a table or variable with its contents; the whole definition stands below

A file may start with `// build: ...` lines that choose how it is compiled (tools/lib/build.py).
"""
import functools
import os, re

from target import ROOT

LINE = re.compile(r"^\s*//\s*@\s*0x([0-9a-fA-F]{8})\s+(exact|forced|layout|open)\b[ \t]*(.*?)\s*$", re.M)
TABLE = re.compile(r"^\s*//\s*@\s*0x([0-9a-fA-F]{8})\s+data\b[ \t]*(.*?)\s*$", re.M)
ANY = re.compile(r"^\s*//\s*@\s*(.*)$", re.M)
# a forced marker's block order; after a slash, the cold blocks; `2~`: block 2 tests its condition the other way round;
# `2^`: the conditional jump that is all of the block after 2 comes before the one that ends block 2
ORDER = re.compile(r"0[~^]?(,\d+[~^]?)*(/\d+[~^]?(,\d+[~^]?)*)?")
# c2force kinds a forced marker may name besides the block order: choices c2 itself makes among equivalent code, a
# guessed profile (counts), and the calling convention the whole-program link gives a callee (conv). Not fpreg (x87
# precision). docs/acceptance.md
KINDS = ("reg", "slot", "spill", "unspill", "swap", "order", "hold", "prio", "corder", "cwidth", "csplit", "cjoin", "sswap",
         "scratch", "speed", "inline", "tailmerge", "codemotion", "blockmove", "headmerge", "ftail", "crossjump",
         "copyprop", "cse", "counts", "conv", "lines", "recalc", "recalcload")
# whole lines that count, where other lines of the same kind do not: the stack kept 8-aligned (4 unused bytes, or
# `and esp, -8`), and every callee-saved register saved at the entry
WHOLE = ("frame align pad", "frame align pad+callee", "frame align pad-callee", "frame align pad+untrained", "frame align on",
         "shrinkwrap off")


# `lines docs/forced/X.txt`: c2force lines too many for the marker, in a file under docs/forced/ (one `KIND FUNC ARGS`
# per line, the function named; blank lines and `#` comments skipped). Its kinds are held to the same list.
LINES_DIR = "docs/forced/"


def lines_ok(path):
    """Whether a `lines` file exists under docs/forced/ and holds only kinds a forced marker may name."""
    if not path.startswith(LINES_DIR) or ".." in path.split("/"):
        return False
    try:
        rows = open(os.path.join(ROOT, path)).read().splitlines()
    except OSError:
        return False
    for x in rows:
        w = x.split()
        if not w or w[0].startswith("#"):
            continue
        # without the function name (the second word), for every kind but conv, which names its callee there
        part = x.strip() if w[0] == "conv" else " ".join([w[0]] + w[2:])
        if w[0] == "lines" or (w[0] not in KINDS and part not in WHOLE):
            return False
    return True


def forced_parts(note):
    """(block order or "", [other lines, `KIND ARGS`]) of a forced marker, or None when it is not one."""
    parts = [x.strip() for x in note.split(";")]
    order = parts[0] if parts and ORDER.fullmatch(parts[0]) else ""
    rest = parts[1:] if order else parts
    if not (order or rest) or any(not x or (x.split()[0] not in KINDS and x not in WHOLE) for x in rest):
        return None
    if any(x.split()[0] == "lines" and (len(x.split()) != 2 or not lines_ok(x.split()[1])) for x in rest):
        return None
    return order, rest
SOURCES = (".cpp", ".c")
PERCENT = re.compile(r"^(\d{1,3})%(?:\s+|$)")


def percent(note):
    """The closeness an open marker records (`open 36% frame: ...`), or None."""
    m = PERCENT.match(note or "")
    return int(m.group(1)) if m else None


def without_percent(note):
    return PERCENT.sub("", note or "", count=1)


def source_files(root=ROOT):
    out = []
    for d, _s, fs in os.walk(os.path.join(root, "src")):
        out += [os.path.relpath(os.path.join(d, f), root).replace(os.sep, "/") for f in fs if f.endswith(SOURCES)]
    return sorted(out)


def parse(text):
    """[(va, state, note)] of one file, and the marker lines that make no sense."""
    good = [(int(m.group(1), 16), m.group(2), m.group(3)) for m in LINE.finditer(text)]
    bad = [m.group(0).strip() for m in ANY.finditer(text) if not LINE.match(m.group(0)) and not TABLE.match(m.group(0))]
    bad += ["// @ 0x%08x forced: give the block order and the other forced lines, as tools/prove_layout.py of c2scope "
            "writes them (kinds: %s)" % (va, ", ".join(KINDS + WHOLE))
            for va, state, note in good if state == "forced" and forced_parts(note) is None]
    return good, bad


def read(root=ROOT):
    """{va: (state, note, file)} for the whole tree, and a list of problems. One function, one marker: when two files
    mark one, that is a problem — a better match overwrites the older attempt in place, it never stands beside it."""
    out, problems = {}, []
    for p in source_files(root):
        good, bad = parse(open(os.path.join(root, p), encoding="utf-8", errors="replace").read())
        problems += ["%s: cannot read this marker: %s" % (p, b) for b in bad]
        for va, state, note in good:
            if va in out:
                problems.append("%s: 0x%08x is already in %s, as %s (one function, one marker: overwrite the old "
                                "attempt in place, or delete one of the two)" % (p, va, out[va][2], out[va][0]))
                continue
            out[va] = (state, note, p)
            if state == "forced" and va in trained() and untrained_pad(note):
                problems.append("%s: 0x%08x: `frame align pad+untrained` is only for a function that the profile never saw "
                                "run (`n` under `trained` in data/functions.csv)" % (p, va))
    return out, problems


def tables(root=ROOT):
    """{va: file} of the `data` markers, and a list of problems."""
    out, problems = {}, []
    for p in source_files(root):
        for m in TABLE.finditer(open(os.path.join(root, p), encoding="utf-8", errors="replace").read()):
            va = int(m.group(1), 16)
            if va in out:
                problems.append("%s: 0x%08x is already in %s" % (p, va, out[va]))
            out.setdefault(va, p)
    return out, problems


def untrained_pad(note):
    """Whether a forced marker, or the file its `lines` names, has `frame align pad+untrained`."""
    parts = [x.strip() for x in note.split(";")]
    files = [x.split()[1] for x in parts if x.startswith("lines ") and lines_ok(x.split()[1])]
    text = "\n".join(parts + [open(os.path.join(ROOT, f)).read() for f in files])
    return re.search(r"^frame (?:\S+ )?align pad\+untrained$", text, re.M) is not None


@functools.lru_cache(None)
def trained():
    import target
    return frozenset(f.va for f in target.functions() if f.trained)


def set_state(path, va, state, note=""):
    s = open(path, encoding="utf-8").read()
    new = re.sub(r"(?mi)^(\s*//\s*@\s*)0x%08x\s+(?:exact|forced|layout|open)\b.*$" % va,
                 lambda m: "%s0x%08x %s%s" % (m.group(1), va, state, " " + note if note else ""), s)
    if new != s:
        open(path, "w", encoding="utf-8", newline="").write(new)
