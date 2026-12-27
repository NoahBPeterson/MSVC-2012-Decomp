#!/usr/bin/env python3
"""Link the whole c2.dll and compare it with the original.

  python3 tools/whole.py                   link what is there and say how much of it is ours
  python3 tools/whole.py --collect 4       first build every finished function that is new or changed, 4 at a time
  python3 tools/whole.py --rest            which data no source defines yet, the largest first, and what is defined wrongly
  python3 tools/whole.py --stamp           also give the file the original's build stamps (time, PDB id, tool list)

The link is made as the original was: Microsoft's link.exe reads our objects, the runtime libraries msvcrt.lib,
msvcprt.lib and delayimp.lib (fetched once, from the same disc image as the compiler), and import libraries made from
data/imports.csv. Every finished function goes in as our compiler built it, a forced one with its c2force lines; that
needs c2scope next to this repository (AGENTS.md, Forcing). What our source does not define yet is taken from the c2.dll
on your own disk (work/target), and counted. docs/whole.md says how it works and what is left. Everything is
written to work/whole/, which is never committed.
"""
import argparse, bisect, collections, csv, hashlib, json, os, re, shutil, struct, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, "lib"), HERE]
import build, markers, objfile, target
from objfile import BSS, CODE, DATA, RDATA

WHOLE = os.path.join(target.ROOT, "work", "whole")
PIECES, DEFINED, LIBS, OUT = (os.path.join(WHOLE, x) for x in ("pieces", "data", "libs", "out"))
C2SCOPE = os.environ.get("C2SCOPE") or os.path.join(target.ROOT, "..", "c2scope")
BASE = target.BASE

# Where the original has what. Its code is in five parts; between the first two and behind the second stand functions of
# the runtime libraries, which link.exe takes from the libraries again.
HOT, REST = (0x100421e0, 0x101b4592), (0x101b5ee0, 0x10255762)
START = (0x10255e6c, 0x102977e0)                    # initialisers of global variables; behind them what runs at the end
LIBRARY = [(0x101b4592, 0x101b5ee0), (0x10255762, 0x10255e6c), (0x102977e0, 0x102977ea)]
DNUTILS = (0x101b46cd, 0x101b4dca)                  # dnutils.lib, a library of Microsoft's own that is on no disc
# data of c2: (from, to, object, section, alignment). Section names decide the order, as in the original link.
FILLED = [(0x10001090, 0x100010b0, "a", ".rdata", 16), (0x10001008, 0x1000101c, "b", ".CRT$XCU", 4),
          (0x100010bc, 0x10001160, "dnutils", ".rdata", 4), (0x100011b0, 0x1001b520, "b", ".rdata", 16),
          (0x1001b580, 0x1001c85c, "b", ".rdata$b", 16), (0x1001c8a8, 0x100421cc, "b", ".rdata1", 8),
          (0x102e0994, 0x102e13d4, "b", ".xdata$x", 4), (0x102e3000, 0x102e3010, "a", ".data", 16),
          (0x102e3028, 0x102fa350, "b", ".data", 8), (0x102fa354, 0x1030406c, "b", ".data$a", 4)]
EMPTY = [(0x103045a0, 0x10304a04, "b", ".bss", 8), (0x10304a20, 0x103fbec8, "b", ".bss$a", 16),
         (0x10400004, 0x104129b8, "b", ".tls$", 4)]
RESOURCE = (0x10413060, 0x1041304c)                 # the version resource; where its length stands
# variables of the runtime libraries that our code uses
SHARED = {0x10000000: "___ImageBase", 0x102e3010: "___security_cookie", 0x102e3014: "___security_cookie_complement",
          0x102e3020: "___native_dllmain_reason", 0x102fa350: "___isa_enabled", 0x10304a04: "__tls_index",
          0x10304a08: "___isa_available", 0x10304a0c: "___favor", 0x10400000: "__tls_start", 0x104129b8: "__tls_end",
          0x1001b520: "__load_config_used", 0x1001b568: "__tls_used", 0x100011a8: "___dyn_tls_init_callback"}
EXPORTS = [("DllGetObjHandler", 0x100f8280), ("_AbortCompilerPass@4", 0x101c0c00), ("_CloseTypeServerPDB@0", 0x100f2360),
           ("_InvokeCompilerPass@12", 0x101c0d20), ("_InvokeCompilerPassW@16", 0x100f8bc0)]
# The linker found these only after it had generated the code: helpers the compiler calls by itself.
LATE = ["__CIlog", "__CIsqrt", "__SEH_prolog4_GS", "__alldiv", "__alldvrm", "__allmul", "__allrem", "__allshl", "__allshr",
        "__aulldiv", "__aulldvrm", "__aullrem", "__aullshr", "__ftol2_sse", "__local_unwind4", "_memcmp", "_memset"]
INNER = ["__SEH_prolog4", "__SEH_epilog4", "__except_handler4"]         # those the runtime's own objects ask for first
# what our code asks of the runtime's objects by name; they bring the rest
RUNTIME = ["@__security_check_cookie@4", "___raise_securityfailure", "_atexit", "___dyn_tls_init@12",
           "__DllMainCRTStartup@12", "__alloca_probe_16", "__chkstk"]
# imports that only the runtime libraries use: they ask for them
THEIRS = {"_IsProcessorFeaturePresent@4", "_LoadLibraryExA@12", "_GetSystemTimeAsFileTime@4", "_IsDebuggerPresent@0",
          "___clean_type_info_names_internal", "__except_handler4_common"}
CRT_SLOTS = range(122, 135)                         # the same for MSVCR110.dll, by place in its table
DROPPED = 7250      # relocations of data the original link threw away; link.exe still left room for them in .reloc
LIB_HASHES = {
    "msvcrt.lib": "3ca8b179243f7a4e7f9242e428811822387879a4a9c49c19cfec99296299d2a8",
    "msvcprt.lib": "61a47f84edd45d3ff473c2dc82204cb36a36cf2f6d57ad8ad4350b152c648ddc",
    "delayimp.lib": "54123d4c39c093794375d068bb5c3b7b66ba6d07ff9bd9608f69f1195c647d01"}


def fetch_libraries():
    """The three runtime libraries, from the package on the disc image that setup.py takes the compiler from."""
    if all(os.path.exists(os.path.join(LIBS, f)) for f in LIB_HASHES):
        return
    import setup
    if os.name != "nt" and not shutil.which("msiextract"):
        sys.exit("msiextract is missing: install msitools (apt install msitools, brew install msitools)")
    print("fetching the runtime libraries from", setup.URL, flush=True)
    os.makedirs(LIBS, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=WHOLE) as tmp:
        vs = os.path.join(setup.fetch(setup.Image(None), tmp, ["packages/vc_librarycore86"]), *setup.VS.split("/"))
        for f, want in LIB_HASHES.items():
            if setup.sha256(os.path.join(vs, "VC", "lib", f)) != want:
                sys.exit("%s has not the contents it should have" % f)
            shutil.copyfile(os.path.join(vs, "VC", "lib", f), os.path.join(LIBS, f))


# ---------------------------------------------------------------- the finished functions

def key(image, marks, va):
    """Changes when anything does that decides what the function compiles to."""
    state, note, path = marks[va]
    note = note or "" if state == "forced" else ""
    m = re.search(r"lines (docs/\S+)", note)
    lines = open(os.path.join(target.ROOT, m.group(1))).read() if m else ""
    text = open(os.path.join(target.ROOT, path), encoding="utf-8", errors="replace").read()
    return hashlib.sha256("\0".join([path, text, build.headers_digest(path), state, note, lines]).encode()).hexdigest()[:20]


def load(image, marks):
    """The kept functions that are still what the source says: {address: piece}. A piece holds the bytes, what every address
    in them refers to, and the strings, constants and tables that came with the function."""
    out = {}
    for f in os.listdir(PIECES) if os.path.isdir(PIECES) else []:
        va = int(f[:8], 16)
        try:
            p = json.load(open(os.path.join(PIECES, f)))
        except ValueError:                               # cut short by an interrupted run
            continue
        if va in marks and marks[va][0] in ("exact", "forced") and p["key"] == key(image, marks, va):
            out[va] = p
    return out


def keep(image, marks, va, code):
    """Store a function that came out byte-exact by the project's own check. Returns what is wrong, or None."""
    import compare
    f = image.by_va[va]
    wrong = compare.exact(image, f, code) if code else ["the build has no such function"]
    if wrong:
        return wrong[0]
    spans, size = [(0, f.va, f.size)], f.size            # the function and its cold pieces, one behind the other
    for a, n in f.cold:
        spans.append((size, a, n))
        size += n
    names, refs, data = compare.Names(image), [], {}
    mine = compare.Mine(code, names)

    def place(off):
        return next(a + off - s for s, a, n in spans if s <= off < s + n)

    def ours(sym):                                       # data without a public name, which our source defines itself
        return sym.section > 0 and names.where(sym.name) is None and not code.obj.sections[sym.section][3] & 0x20

    def own(sym, at, depth=0):
        if "%x" % at in data:
            return
        obj = code.obj
        _n, raw, rel, _flags = obj.sections[sym.section]
        ends = [s.value for s in obj.symbols.values() if s.section == sym.section and s.value > sym.value and s.cls in (2, 3, 6)]
        n = (min(ends) if ends else len(raw)) - sym.value
        if sym.name.startswith("__sehtable$") and n > 16:
            n -= (n - 16) % 12
        inner = []
        data["%x" % at] = [sym.name, bytes(raw[sym.value:sym.value + n]).hex(), inner]
        for o, i, _t in rel:
            if sym.value <= o < sym.value + n:
                s, to = obj.symbols[i], image.dword(at + o - sym.value)
                inner.append((o - sym.value, to))
                if ours(s) and depth < 4:
                    own(s, to - struct.unpack_from("<i", raw, o)[0], depth + 1)
    for off, (kind, sym) in sorted(code.rel.items()):
        if off + 4 > size:
            continue
        there, here = struct.unpack("<I", image.bytes(place(off), 4))[0], struct.unpack_from("<i", code.bytes, off)[0]
        if sym.section == -1 or sym.name == "__tls_array":
            refs.append((off, 0, there))                 # a number, no address
            continue
        to = (place(off) + 4 + there) & 0xffffffff if kind == objfile.REL32 else target.TLS_START + there if kind == objfile.SECREL else there
        refs.append((off, kind, to))
        if kind == objfile.DIR32 and ours(sym) and mine.local(kind, sym, here) is None and mine.label(kind, sym, here) is None:
            own(sym, to - here)
    text = bytes(code.bytes)[:size].ljust(size, b"\xcc")
    tmp = os.path.join(PIECES, "%08x.%d" % (va, os.getpid()))
    json.dump(dict(key=key(image, marks, va), bytes=text.hex(), refs=refs, data=data), open(tmp, "w"))
    os.replace(tmp, os.path.join(PIECES, "%08x.json" % va))


def public_data(image, names, objs):
    """The variables and tables with a public name (or an address in the name) that a source file defines, compared with
    the original: {address: [name, bytes, [(offset, address there)], what is wrong or None]}"""
    out = {}
    for obj in objs if isinstance(objs, (list, tuple)) else [objs]:
        symbols = [s for s in obj.symbols.values() if s and s.section > 0 and s.cls in (2, 3, 6)]
        for s in symbols:
            section, raw, rel, flags = obj.sections[s.section]
            if (s.cls == 6 or flags & 0xA0 or section.startswith((".debug", ".drectve", ".xdata", ".CRT")) or
                    s.name.startswith((".", "$", "__real@", "__xmm@", "??_C@"))):          # code, zeros, constants
                continue
            at = names.where(s.name)
            if at is None:
                continue
            n = min([x.value for x in symbols if x.section == s.section and x.value > s.value] + [len(raw)]) - s.value
            data, refs, wrong = bytearray(raw[s.value:s.value + n]), [], None
            there = {r - at for r in image.relocs(at, n)}
            for o, i, _t in rel:
                if s.value <= o < s.value + n:
                    o -= s.value
                    to, add, sym = image.dword(at + o), struct.unpack_from("<i", data, o)[0], obj.symbols[i]
                    e = names.check(obj, sym, add, to) if o in there else "an address where the original has none"
                    wrong = wrong or e and "at +0x%x: %s" % (o, e)
                    data[o:o + 4] = struct.pack("<I", to)
                    refs.append((o, to))
            old = image.bytes(at, n)
            for o in range(n):
                if not wrong and (data[o] != old[o] or o in there and o not in dict(refs)):
                    wrong = "at +0x%x: other contents" % o
            out["%x" % at] = [s.name, bytes(data).hex(), refs, wrong]
    return out


def data_file(path):
    return os.path.join(DEFINED, hashlib.sha256(path.encode()).hexdigest()[:20] + ".json")


def data_key(path):
    text = open(os.path.join(target.ROOT, path), encoding="utf-8", errors="replace").read()
    return hashlib.sha256("\0".join([path, text, build.headers_digest(path)]).encode()).hexdigest()[:20]


def load_data(marks):
    """What public_data() found in the source files as they are now: {address: [name, bytes, refs, what is wrong, path]}, and the
    files it has not been asked about."""
    out, missing = {}, []
    for path in sorted({m[2] for m in marks.values()}):
        try:
            d = json.load(open(data_file(path)))
        except (OSError, ValueError):
            d = {"key": None}
        if d["key"] != data_key(path):
            missing.append(path)
            continue
        for a, x in d["data"].items():
            a = int(a, 16)
            if a not in out or (not x[3], len(x[1])) > (not out[a][3], len(out[a][1])):
                out[a] = x + [path]
    return out, missing


def collect(part, parts, forced):
    """Build the finished functions that are new or changed: one of several processes."""
    image, (marks, _bad) = target.Image(), markers.read()
    os.makedirs(PIECES, exist_ok=True)
    have, by, bad, n, t0 = load(image, marks), collections.defaultdict(list), [], 0, time.time()
    for va, (state, _note, path) in sorted(marks.items()):
        if state == ("forced" if forced else "exact") and va not in have:
            by[path].append(va)
    import check
    todo = sorted(by.items())[part::parts]

    def done(va, make):
        try:
            wrong = keep(image, marks, va, make())
        except Exception as e:
            wrong = repr(e)[:120]
        if wrong:
            bad.append("0x%x: %s" % (va, str(wrong)[:150]))
    if not forced:
        import compare
        os.makedirs(DEFINED, exist_ok=True)
        names = compare.Names(image)
        for path in load_data(marks)[1][part::parts]:
            json.dump({"key": data_key(path), "path": path, "data": public_data(image, names, build.build(path))}, open(data_file(path), "w"))
        for path, vas in todo:
            objs = build.build(path)
            for va in vas:
                done(va, lambda: check.pick(image, objs, image.by_va[va]))
                n += 1
    else:                                                # as their proofs build them (c2scope, tools/prove_layout.py)
        sys.path.insert(0, os.path.join(C2SCOPE, "tools"))
        import prove_layout
        prove_layout.load(target.ROOT)
        jobs = [(va, path) for path, vas in todo for va in vas]
        for i in range(0, len(jobs), 32):
            tmp, want = tempfile.mkdtemp(dir=WHOLE), []
            for va, path in jobs[i:i + 32]:
                name = check.pick(image, build.build(path), image.by_va[va]).name
                order, lines = markers.forced_parts(marks[va][1])
                want.append((path, (["layout %s %s" % (name, order)] if order else []) +
                             prove_layout.given_lines(target.ROOT, name, lines), os.path.join(tmp, "%x" % va)))
            for (va, _p), (log, objs) in zip(jobs[i:i + 32], prove_layout.compile_many(target.ROOT, want, procs=1, batch=32, timeout=300)):
                done(va, lambda: check.pick(image, objs, image.by_va[va]) if objs else sys.stderr.write(log[-200:]) and None)
                n += 1
            shutil.rmtree(tmp, ignore_errors=True)
            print("  process %d: %d of %d, %.0f s" % (part + 1, n, len(jobs), time.time() - t0), flush=True)
    for x in bad:
        print("  not kept", x)
    return bool(bad)


def collect_all(jobs):
    os.makedirs(WHOLE, exist_ok=True)
    me = os.path.abspath(__file__)
    for kind, cmd in (("exact", [sys.executable]), ("forced", ["uv", "run", "--project", C2SCOPE, "python"])):
        if kind == "forced" and not os.path.exists(os.path.join(C2SCOPE, "tools", "prove_layout.py")):
            print("no c2scope next to this repository: new and changed forced functions are not built (AGENTS.md, Forcing)")
            break
        print("building the %s functions that are new or changed" % kind, flush=True)
        ps = [subprocess.Popen(cmd + [me, "--part", kind, str(i), str(jobs)], cwd=target.ROOT) for i in range(jobs)]
        if any([p.wait() for p in ps]):
            print("some functions could not be kept (above)")


# ---------------------------------------------------------------- the link

class Part:
    """A piece of the original's address range that we put into one of our objects."""

    def __init__(self, lo, hi, obj, section, refs):
        self.lo, self.hi, self.obj, self.section, self.refs = lo, hi, obj, section, refs


def imports():
    """data/imports.csv: {DLL: (loaded when, [(slot, symbol, name, hint)] in the order our code asks for them)}"""
    out = {}
    with open(os.path.join(target.ROOT, "data", "imports.csv"), newline="") as f:
        for r in csv.DictReader(f):
            out.setdefault(r["dll"], (r["loaded"], []))[1].append((int(r["slot"]), r["symbol"], r["name"], int(r["hint"])))
    return out


def slots(image, dlls):
    """{address of an import's slot in the original: its symbol}"""
    at = {}
    first = {n: a for a, ns in image.names.items() for n in ns if n.startswith("__imp_") and not n.startswith("__imp_load")}
    for _when, funcs in dlls.values():
        base = min(first["__imp_" + s] - 4 * i for i, s, _n, _h in funcs if "__imp_" + s in first)
        at.update({base + 4 * i: "__imp_" + s for i, s, _n, _h in funcs})
    return at


def ask(image, dlls, objs):
    """Name what our code uses of the libraries, in the order in which the original link found it: that order is the order
    of the import table and of the library code."""
    seq = []
    for f in sorted((f for f in image.functions if ".lib:" in f.object and LIBRARY[0][0] <= f.va < LIBRARY[0][1]), key=lambda f: f.va):
        ns = [n for n in image.names.get(f.va, []) if not n.startswith(("__imp_", "__tailMerge", "\x7f"))]
        if ns and not any(n.startswith("__imp_load_") for n in image.names[f.va]) and not DNUTILS[0] <= f.va < DNUTILS[1]:
            seq.append(ns[0])
    cut = seq.index("__purecall") + 1
    seq = seq[:cut] + [n for n in seq[cut:] if n in RUNTIME]
    kept, a = set(seq), objs["a"]
    for dll, (_when, funcs) in dlls.items():
        for slot, sym, _n, _h in funcs:
            if sym in LATE or sym in THEIRS or dll == "MSVCR110.dll" and slot in CRT_SLOTS:
                continue
            if sym in seq:                                # it is called through a stub in the code; library objects in front of it
                for n in seq[:seq.index(sym) + 1]:
                    a.symbol(n)
                del seq[:seq.index(sym) + 1]
            else:
                a.symbol("__imp_" + sym)
    for n in seq:
        a.symbol(n)
    a.section(".drectve", " ".join("/INCLUDE:" + s[0] for s in a.symbols if s[0] in kept or s[0].startswith("__imp_")).encode("latin1"), 0xa00)
    objs["b"].section(".drectve", " ".join("/INCLUDE:" + n for n in LATE).encode(), 0xa00)


def our_data(pieces, defined):
    """{address: (bytes, [(offset, address there)])}: what came with the functions, and what has a public name and is right"""
    own = {int(a, 16): (bytes.fromhex(d), refs) for p in pieces.values() for a, (_n, d, refs) in p["data"].items()}
    own.update({a: (bytes.fromhex(d), refs) for a, (_n, d, refs, wrong, _p) in defined.items() if not wrong})
    return own


def link(image, pieces, defined, out):
    """Write our objects, link them, and return how many bytes of what came from where."""
    count, dlls = collections.Counter(), imports()
    objs = {k: objfile.Object() for k in ("a", "b", "dnutils")}
    for o in objs.values():
        o.symbol("@feat.00", -1, 1, 0, 3)                 # no exception handlers but those in .sxdata (/SAFESEH)
    slot = slots(image, dlls)
    ask(image, dlls, objs)
    parts = []

    def put(obj, name, lo, hi, flags, align, data=None, refs=None):
        if refs is None:                                  # the original's own bytes: its table says where addresses are
            refs = [(r - lo, objfile.DIR32, image.dword(r)) for r in image.relocs(lo, hi - lo)]
        n = objs[obj].section(name, image.bytes(lo, hi - lo) if data is None else data, flags, align)
        parts.append(Part(lo, hi, obj, n, refs))
    # code, in the original's order. The linker pads functions to 16 bytes, and by itself moves on what has an address
    # across the border of a page.
    code = []
    for f in image.functions:
        off = 0
        for i, (a, n) in enumerate([(f.va, f.size)] + f.cold):
            code.append((a, a + n, f, off, i > 0))
            off += n
    code.sort(key=lambda x: x[:2])
    cold, end = min(x[0] for x in code if x[4]), 0
    for lo, hi, f, off, _cold in code:
        p, lib = pieces.get(f.va), ".lib:" in f.object
        if hi <= end:                                     # the same code under a second name
            continue
        if lo < end:                                      # two functions that share an end
            lo, p = end, None
        gap, end = lo - end, hi
        if lib and not DNUTILS[0] <= lo < DNUTILS[1]:
            continue
        count["code, ours" if p else "code, dnutils.lib, borrowed" if lib else "code, borrowed"] += hi - lo
        obj, name = (("dnutils", ".text") if lib else ("a", ".text") if lo < HOT[1] else ("b", ".text") if lo < REST[1] else
                     ("b", ".text$yc") if lo < START[1] else ("b", ".text$yd") if lo < cold else ("b", ".text$zz"))
        n = hi - lo
        put(obj, name, lo, hi, CODE, 16 if lo % 16 == 0 and (gap or lo in (HOT[0], REST[0])) else 1,
            bytes.fromhex(p["bytes"])[off:off + n] if p else None,
            [(o - off, k, t) for o, k, t in p["refs"] if off <= o < off + n] if p else None)
    # data: borrowed, with what our source defines laid over it
    own = our_data(pieces, defined)
    for lo, hi, obj, name, align in FILLED:
        data, ours = bytearray(image.bytes(lo, hi - lo)), bytearray(hi - lo)
        refs = {r: image.dword(r) for r in image.relocs(lo, hi - lo)}
        for a, (d, inner) in own.items():
            if lo <= a and a + len(d) <= hi:
                data[a - lo:a - lo + len(d)], ours[a - lo:a - lo + len(d)] = d, b"\1" * len(d)
                refs.update({a + o: t for o, t in inner})
        put(obj, name, lo, hi, DATA if name.startswith(".data") else RDATA, align, data, [(r - lo, objfile.DIR32, t) for r, t in sorted(refs.items())])
        count["data, ours"] += sum(ours)
        count["data, borrowed"] += sum(1 for x, y in zip(data, ours) if x and not y)
        count["data, zeros nobody defines yet"] += sum(1 for x, y in zip(data, ours) if not x and not y)
    for lo, hi, obj, name, align in EMPTY:
        if name.startswith(".tls"):
            put(obj, name, lo, hi, DATA, align, bytes(hi - lo), [])
        else:
            parts.append(Part(lo, hi, obj, objs[obj].section(name, b"", BSS, align, hi - lo), []))
    # names: the public one when it is unique, or the address
    parts.sort(key=lambda p: (p.lo, p.hi))
    starts, functions = [p.lo for p in parts], sorted(image.by_va)
    often = collections.Counter(f.name for f in image.functions)

    def name(p):
        f = image.by_va.get(p.lo)
        return f.name if f and often[f.name] == 1 and p.obj != "dnutils" and f.name != "_DllMain@12" else "at_%08x" % p.lo
    for p in parts:
        objs[p.obj].symbol(name(p), p.section, 0, 0x20 if objs[p.obj].sections[p.section - 1][0].startswith(".text") else 0)

    def late(obj, n):                                     # our first object asks for it by another name, which only the second knows
        if obj != "a":
            return objs[obj].symbol(n)
        objs["b"].alias("late$" + n, n)
        return objs["a"].symbol("late$" + n)

    def symbol(obj, to):
        """(number of a symbol in the object, what to add) for an address of the original."""
        if to in slot:
            return objs[obj].symbol(slot[to]), 0
        if to in SHARED:
            return late(obj, SHARED[to]) if to == 0x10304a04 else objs[obj].symbol(SHARED[to]), 0
        i = bisect.bisect_right(starts, to) - 1
        if i >= 0 and (to < parts[i].hi or to == parts[i].hi and starts[i + 1:i + 2] != [to]):
            return objs[obj].symbol(name(parts[i])), to - parts[i].lo
        f = image.by_va[functions[bisect.bisect_right(functions, to) - 1]]
        if f.va <= to < f.va + f.size:                    # code of a runtime library
            helper = LIBRARY[1][0] <= to < LIBRARY[1][1] or f.name in INNER
            return late(obj, f.name) if helper else objs[obj].symbol(f.name), to - f.va
        if BASE <= to < BASE + 0x1000:
            return objs[obj].symbol("___ImageBase"), to - BASE
        raise SystemExit("0x%x is in no part of the program we know" % to)
    for p in parts:
        data = objs[p.obj].sections[p.section - 1][1]
        for off, kind, to in p.refs:
            if kind == 0:
                struct.pack_into("<I", data, off, to)
                continue
            n, add = symbol(p.obj, to)
            struct.pack_into("<I", data, off, add & 0xffffffff)
            objs[p.obj].reloc(p.section, off, n, kind)
    main = next(a for a, ns in image.names.items() if "_DllMain@12" in ns)
    for n, va in [("our_DllMain", main)] + [("export_%d" % i, va) for i, (_n, va) in enumerate(EXPORTS, 1)]:
        p = parts[bisect.bisect_right(starts, va) - 1]
        objs[p.obj].symbol(n, p.section, va - p.lo, 0x20)
    objs["a"].alias("_DllMain@12", "our_DllMain")          # ours, not the empty one in msvcrt.lib
    b = objs["b"]
    n = b.section(".rdata", bytes(4 * DROPPED), RDATA, 4)
    dropped = b.comdat(n, "dropped")
    for i in range(DROPPED):
        b.reloc(n, 4 * i, dropped, objfile.DIR32)
    count["version resource, borrowed"] = image.dword(RESOURCE[1])

    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out)
    libs = {d.rsplit(".", 1)[0].lower() + ".lib": objfile.import_library(d, [x[1:] for x in sorted(funcs)])
            for d, (_w, funcs) in dlls.items() if d not in ("MSVCR110.dll", "MSVCP110.dll")}
    libs["kernel32_again.lib"] = libs["kernel32.lib"]      # searched twice
    # The library on the disc is a later build than the one the original was linked with: the code is the same, the
    # alignment of these two sections is not.
    libs["msvcrt.lib"] = objfile.realigned(open(os.path.join(LIBS, "msvcrt.lib"), "rb").read(),
                                           {("natstart.obj", ".data"): 16, ("cpu_disp.obj", ".text"): 16})
    for lib, obj in (("b.lib", "b"), ("dnutils.lib", "dnutils")):
        libs[lib] = objfile.library([(obj + ".obj", objs[obj].bytes(), [s[0] for s in objs[obj].symbols if s[4] == 105 or s[2] > 0 and s[4] == 2])])
    for f in ("msvcprt.lib", "delayimp.lib"):
        shutil.copyfile(os.path.join(LIBS, f), os.path.join(out, f))
    files = dict(libs, **{"a.obj": objs["a"].bytes(), "c2.res": objfile.version_resource(bytes(image.bytes(RESOURCE[0], image.dword(RESOURCE[1]))))})
    for f, data in files.items():
        with open(os.path.join(out, f), "wb") as h:
            h.write(data)
    cmd = [build.LINK, "/nologo", "/DLL", "/OUT:c2.dll", "/MAP:c2.map", "/MACHINE:X86", "/SUBSYSTEM:CONSOLE", "/BASE:0x10000000", "/VERSION:10.0",
           "/LARGEADDRESSAWARE", "/RELEASE", "/DEBUG", "/PDB:c2.pdb", "/PDBALTPATH:c2.x86_amd64.pdb", "/INCREMENTAL:NO", "/OPT:REF,NOICF",
           "/NOOPTIDATA", "/NODEFAULTLIB", "/MERGE:.rdata=.text", "/MERGE:.rdata1=.text", "/SECTION:.idata,R"]
    cmd += ["/DELAYLOAD:" + d for d, (when, _f) in dlls.items() if when == "delay"]
    cmd += ["/EXPORT:%s=export_%d,@%d" % (n, i, i) for i, (n, _va) in enumerate(EXPORTS, 1)]
    cmd += ["a.obj", "c2.res", "advapi32.lib", "kernel32.lib", "mspdb110.lib", "msvcprt.lib", "ole32.lib", "dnutils.lib", "msobj110.lib",
            "oleaut32.lib", "mscoree.lib", "pgodb110.lib", "shlwapi.lib", "msvcrt.lib", "kernel32_again.lib", "delayimp.lib", "b.lib"]
    rc, text = build.run(cmd, cwd=out, timeout=600)
    if rc or not os.path.exists(os.path.join(out, "c2.dll")):
        sys.exit("link.exe failed:\n" + text[:3000])
    return count


# ---------------------------------------------------------------- the comparison

# what no source decides: when the original was linked, the id of its PDB file, and a record of the linker's version
STAMPS = [(0x10001054, 4, "time in the debug directory"), (0x10001070, 0x18, "second entry of the debug directory"),
          (0x1001c85c, 0x44, "id of the PDB file, record of the linker"), (0x102e23d4, 4, "time in the export table")]


def compare_with(image, dll):
    """Print every difference from the original. Returns whether there is none but the build stamps."""
    import pefile
    theirs, ours = pefile.PE(target.DLL, fast_load=True), pefile.PE(dll, fast_load=True)
    mem, good = ours.get_memory_mapped_image(), True
    a, b = ([(s.Name.rstrip(b"\0").decode(), s.VirtualAddress, s.Misc_VirtualSize, s.SizeOfRawData, s.Characteristics) for s in pe.sections]
            for pe in (theirs, ours))
    stamp = {x for lo, n, _w in STAMPS for x in range(lo, lo + n)}
    for x, y in zip(a, b):
        lo, n = BASE + x[1], x[2]
        old, new = theirs.get_memory_mapped_image()[x[1]:x[1] + n], mem[x[1]:x[1] + n]
        diff = [lo + i for i in range(len(old)) if old[i] != new[i:i + 1][0]] if old != new and len(new) == len(old) else [] if old == new else None
        if x != y or diff is None:
            good = False
            print("%-7s not in place or not the same size: %s, the original %s" % (x[0], y[1:], x[1:]))
            continue
        rest = [d for d in diff if d not in stamp]
        good &= not rest
        print("%-7s %8d bytes, %s%s" % (x[0], n, "%d differ, first 0x%x" % (len(rest), rest[0]) if rest else "all the same",
                                        ", but for %d of the build stamps" % (len(diff) - len(rest)) if len(diff) > len(rest) else ""))
    if len(a) != len(b):
        good = False
        print("%d sections, the original %d" % (len(b), len(a)))
    for h, skip in (("FILE_HEADER", {"TimeDateStamp"}), ("OPTIONAL_HEADER", {"CheckSum"})):
        for f in (x[0] for x in getattr(theirs, h).__keys__):
            x, y = getattr(getattr(theirs, h), f), getattr(getattr(ours, h), f)
            if x != y and f not in skip:
                good = False
                print("header: %s is 0x%x, in the original 0x%x" % (f, y, x))
    for x, y in zip(theirs.OPTIONAL_HEADER.DATA_DIRECTORY, ours.OPTIONAL_HEADER.DATA_DIRECTORY):
        if (x.VirtualAddress, x.Size) != (y.VirtualAddress, y.Size) and not x.name.endswith("SECURITY"):
            good = False
            print("header: %s at 0x%x, 0x%x bytes; in the original at 0x%x, 0x%x" % (x.name, y.VirtualAddress, y.Size, x.VirtualAddress, x.Size))
    return good


def stamped(dll, out):
    """Our file with the original's build stamps: the page of headers (time, list of tools) and STAMPS. Prints whether it is
    then the original, which Microsoft signed afterwards: the signature behind the last section, its place in the header and
    the checksum over it are left out."""
    import pefile
    old, new = open(target.DLL, "rb").read(), bytearray(open(dll, "rb").read())
    pe = pefile.PE(target.DLL, fast_load=True)
    head = pe.OPTIONAL_HEADER.SizeOfHeaders
    new[:head] = old[:head]
    for lo, n, _what in STAMPS:
        at = pe.get_offset_from_rva(lo - BASE)
        new[at:at + n] = old[at:at + n]
    signature = pe.OPTIONAL_HEADER.DATA_DIRECTORY[4]
    end, field, total = signature.VirtualAddress, signature.get_file_offset(), pe.OPTIONAL_HEADER.get_file_offset() + 64
    unsigned = bytearray(old[:end])
    for f in (new, unsigned):
        f[field:field + 8], f[total:total + 4] = bytes(8), bytes(4)
    print("with the stamps: %s" % ("every byte of the file is the original's, up to the signature (%d bytes)" % end if new == unsigned else
                                   "%d of %d bytes differ" % (sum(x != y for x, y in zip(new, unsigned)) + abs(len(new) - len(unsigned)), end)))
    open(out, "wb").write(new)


def rest(image, pieces, defined):
    """The data that no function's build brought along: [(address, size, kind, name)], the largest first."""
    own = sorted((a, len(d)) for a, (d, _r) in our_data(pieces, defined).items())
    marks, out = sorted({a for a in image.names} | {image.dword(r) for r in image.rel}), []
    for lo, hi, obj, section, _align in FILLED:
        at = lo
        for a, n in [x for x in own if lo <= x[0] < hi] + [(hi, 0)]:
            cuts = [at] + marks[bisect.bisect_right(marks, at):bisect.bisect_left(marks, a)] + [a]
            for x, y in zip(cuts, cuts[1:]):
                d = bytes(image.bytes(x, y - x)) if y > x else b""
                if not any(d):
                    continue
                n8, n16 = d.rstrip(b"\0"), d[::2].rstrip(b"\0")
                text = all(32 <= c < 127 or c in (9, 10, 13) for c in n8)
                wide = len(n16) > 1 and not any(d[1::2]) and all(32 <= c < 127 or c in (9, 10, 13) for c in n16)
                kind = ("addresses" if image.relocs(x, y - x) else "string" if text and n8 != d else "wide string" if wide else "numbers")
                out.append((x, y - x, kind, image.names.get(x, [""])[0]))
            at = max(at, a + n)
    return sorted(out, key=lambda x: -x[1])


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--collect", type=int, metavar="JOBS", help="first build the finished functions that are new or changed")
    ap.add_argument("--rest", action="store_true", help="list the data no source defines yet")
    ap.add_argument("--stamp", action="store_true", help="also write c2.stamped.dll and compare the whole file")
    ap.add_argument("--part", nargs=3, help=argparse.SUPPRESS)
    a = ap.parse_args()
    if a.part:
        return collect(int(a.part[1]), int(a.part[2]), a.part[0] == "forced")
    if a.collect:
        collect_all(a.collect)
    image, (marks, _bad) = target.Image(), markers.read()
    pieces = load(image, marks)
    done = sum(m[0] in ("exact", "forced") for m in marks.values())
    if len(pieces) < done:
        print("%d finished functions are not built yet, or changed since: --collect 4 builds them" % (done - len(pieces)))
    defined, unread = load_data(marks)
    if unread:
        print("the data that %d source files define is not known yet: --collect 4" % len(unread))
    if a.rest:
        left = rest(image, pieces, defined)
        for x, n, kind, name in left:
            if "string" not in kind:
                print("0x%x %6d  %-9s %s" % (x, n, kind, name))
        print("defined in our source, but not as the original has it:")
        for at, (name, _d, _r, wrong, path) in sorted(defined.items()):
            if wrong:
                print("0x%x %s in %s\n    %s" % (at, name, path, wrong))
        for k in ("string", "wide string"):
            print("%d %ss, %d bytes: most come with the tables that point at them" % (
                sum(x[2] == k for x in left), k, sum(x[1] for x in left if x[2] == k)))
        return 0
    fetch_libraries()
    count = link(image, pieces, defined, OUT)
    print("%d functions of ours are in it" % len(pieces))
    for what, n in sorted(count.items(), key=lambda x: -x[1]):
        print("%9d bytes  %s" % (n, what))
    wrong = sum(1 for x in defined.values() if x[3])
    if wrong:
        print("%d tables our source defines are not the original's, and were borrowed: --rest lists them" % wrong)
    dll = os.path.join(OUT, "c2.dll")
    good = compare_with(image, dll)
    print("the same program as the original" if good else "NOT the same program as the original")
    if a.stamp:
        stamped(dll, os.path.join(OUT, "c2.stamped.dll"))
    return not good


if __name__ == "__main__":
    sys.exit(main())
