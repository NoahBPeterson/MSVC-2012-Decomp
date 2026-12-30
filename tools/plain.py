#!/usr/bin/env python3
"""Link a c2.dll that runs from what the ordinary compiler makes of src/, and try it out.

  python3 tools/plain.py                      build every file and link work/plain/c2.dll
  python3 tools/plain.py --try                compile test programs with the original c2.dll and with ours, and compare
  python3 tools/plain.py --try a.cpp b.cpp    the same with files of your own
  python3 tools/plain.py --try a.cpp --options "/O2 /arch:AVX"     with these options (may be repeated)

tools/whole.py makes the original's bytes, with forced functions and everything at the original's address. This is the other
half: nothing is forced, no file is linked by itself, and the functions find each other by their names. The result has other
bytes, but it has to do the same. It finds what a comparison of bytes cannot: a wrong argument that a c2force line calls
unread, a function with the right bytes and the wrong signature, a start-up function that is no object (docs/whole.md).

Data stands where the original has it; what no source defines yet is taken from the c2.dll on your own disk, and counted.
--try needs the x64 compiler that c2.dll belongs to; it is fetched once, from the same disc image as everything else.
Everything is written to work/plain/, which is never committed.
"""
import argparse, bisect, collections, concurrent.futures as futures, glob, os, re, shutil, struct, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, "lib"), HERE]
import build, check, compare, markers, objfile, target, whole
from objfile import BSS, CODE, DATA, DIR32, RDATA

PLAIN = os.path.join(target.ROOT, "work", "plain")
X64 = os.path.join(PLAIN, "x64")                        # the x64 compiler: once with the original c2.dll, once with ours
OPTIONS = ["/O1", "/O2", "/Od /Zi", "/O2 /fp:fast /arch:AVX /openmp /Qpar", "/Ox /Ob2 /GS /EHa"]
# Names of one object only: tables of exceptions, labels.
OWN = re.compile(r"__(sehtable|ehfuncinfo|unwindtable|catchsym|tryblocktable|ehhandler|catch|unwindfunclet)\$|\$")
ORIGINAL_CODE = (0x100421cc, 0x102e0994)


class World:
    """What every process needs to know of the original; made once in each."""
    one = None

    def __init__(self):
        self.image, (self.marks, _bad) = target.Image(), markers.read()
        self.names, self.slot = compare.Names(self.image), whole.slots(self.image, whole.imports())
        self.starts = sorted(self.image.by_va)
        # equal strings are one string in the original, and it compares some by their address
        self.strings = {n: int(a, 16) for p in whole.load(self.image, self.marks).values()
                        for a, (n, _data, _refs) in p["data"].items() if n.startswith("??_C@")}

    @classmethod
    def get(cls):
        cls.one = cls.one or cls()
        return cls.one

    def symbol(self, a):
        """The name under which our objects know an address of the original, or None when it is inside a function."""
        if a in self.slot:
            return self.slot[a]
        if a in whole.SHARED:
            return whole.SHARED[a]
        if a in self.marks:
            return "fn_%08x" % a
        f = self.image.by_va.get(a)
        if f:
            return f.name                                # of a runtime library
        if whole.BASE <= a < whole.BASE + 0x1000:
            return "___ImageBase"
        i = bisect.bisect_right(self.starts, a) - 1
        f = self.image.by_va[self.starts[i]] if i >= 0 else None
        if f and (a < f.va + f.size or any(x <= a < x + n for x, n in f.cold)) or ORIGINAL_CODE[0] <= a < ORIGINAL_CODE[1]:
            return None
        return "d_%08x" % a


def start_up(image, obj, va):
    """The function that constructs a global object has no name of its own: find it by the constructor it calls."""
    b = image.bytes(va, 16)
    at = b.index(b"\xe9" if b[0] == 0xe9 else b"\xe8") + 1
    to = (va + at + 4 + struct.unpack_from("<i", b, at)[0]) & 0xffffffff
    made = [c for n, c in obj.functions.items() if n.startswith("??__E")]
    return next((c for c in made if any(image.addr.get(s.name) == to for _k, s in c.rel.values())), made[0] if made else None)


def convert(job):
    """One source file: its object with the functions named fn_ADDRESS, and data by the address in the original.
    Returns (path, bytes, names defined, addresses of data used, what went wrong)."""
    path, functions = job
    w, out, done, used, wrong = World.get(), objfile.Object(), {}, set(), []
    try:
        obj = build.build(path, ltcg=False)
    except build.BuildError as e:
        return path, None, [], used, ["does not build: " + str(e)[-200:]]
    strings = {s.section: s.name for s in obj.symbols.values() if s.section > 0 and s.name.startswith("??_C@")}

    def address(s):
        own = s.section > 0 and s.cls == 3 and target.address_in_name(s.name) is None
        a = None if OWN.match(s.name) else w.names.where(s.name) or w.strings.get(s.name)
        if own and not (s.type == 0x20 and a in w.marks):  # a static variable; but a static function may stand in for a real one
            a = None
        if a is None and s.section > 0 and obj.sections[s.section][0].startswith(".tls"):
            a = target.TLS_START + s.value               # a file's own name for the thread's block
        return a

    def section(i):
        if i in done:
            return done[i]
        name, raw, relocations, flags = obj.sections[i]
        align = 1 << max(0, (flags >> 20 & 15) - 1)
        kind = CODE if flags & 0x20 else DATA if flags & 0x80000000 else RDATA
        name = ".text" if kind == CODE else name if name.startswith((".rdata", ".xdata", ".data")) else ".data"
        done[i] = k = out.section(name, raw, kind, min(align, 64))
        if i in strings:
            out.comdat(k, strings[i])                    # one for all files
        for at, number, how in relocations:
            s = obj.symbols[number]
            a = address(s)
            n = w.symbol(a) if a is not None else None
            if n is None and s.section > 0:
                j = section(s.section)
                n = strings.get(s.section) or "L%d" % j
                if n not in out.index:
                    out.symbol(n, j, 0, 0, 3)
                data = out.sections[k - 1][1]
                struct.pack_into("<I", data, at, struct.unpack_from("<I", data, at)[0] + s.value & 0xffffffff)
            elif n is None:
                n = s.name
            elif n.startswith("d_"):
                used.add(a)
            out.reloc(k, at, out.symbol(n), how)
        return k

    for va in functions:
        try:
            c = check.pick(w.image, obj, w.image.by_va[va]) or start_up(w.image, obj, va)
        except ValueError as e:
            c = wrong.append(repr(e))
        if c is None:
            wrong.append("0x%x is not in its object" % va)
        else:
            out.symbol("fn_%08x" % va, section(c.sym.section), c.sym.value, 0x20)
    return path, out.bytes(), [n for n in out.index if n.startswith("fn_") and out.symbols[out.index[n]][2]], used, wrong


def data_object(w, used, count):
    """The data at the places it has in the original: ours where a source defines it."""
    out, parts = objfile.Object(), []
    defined, unread = whole.load_data(w.marks)
    pieces = whole.load(w.image, w.marks)
    if unread or len(pieces) < sum(m[0] in ("exact", "forced") for m in w.marks.values()):
        print("some data counts as borrowed because its source is new or changed: python3 tools/whole.py --collect 4 reads it again")
    own = whole.our_data(w.image, pieces, defined)
    for lo, hi, _obj, name, align in whole.FILLED:
        data, ours = bytearray(w.image.bytes(lo, hi - lo)), bytearray(hi - lo)
        refs = {r: w.image.dword(r) for r in w.image.relocs(lo, hi - lo)}
        for a, (d, inner) in own.items():
            if lo <= a and a + len(d) <= hi:
                data[a - lo:a - lo + len(d)], ours[a - lo:a - lo + len(d)] = d, b"\1" * len(d)
                refs.update({a + o: t for o, t in inner})
        k = out.section(name, data, DATA if name.startswith(".data") else RDATA, align)
        count["data our source defines"] += sum(ours)
        count["data borrowed"] += sum(1 for x, y in zip(data, ours) if x and not y)
        parts.append((lo, hi, k, refs))
    for lo, hi, _obj, name, align in whole.EMPTY:
        tls = name.startswith(".tls")
        parts.append((lo, hi, out.section(name, bytes(hi - lo) if tls else b"", DATA if tls else BSS, align, hi - lo), {}))
    for lo, _hi, k, refs in parts:
        for r, to in refs.items():
            struct.pack_into("<I", out.sections[k - 1][1], r - lo, 0)
            n = w.symbol(to)
            if n is None:                                # into a function: a table of exceptions; ours bring their own along
                continue
            if n.startswith("d_"):
                used.add(to)
            out.reloc(k, r - lo, out.symbol(n), DIR32)
    lost = []
    for a in sorted(used):
        p = next((p for p in parts if p[0] <= a <= p[1]), None)
        if p:
            out.symbol("d_%08x" % a, p[2], a - p[0])
        else:
            lost.append("0x%x is in no part of the data we know" % a)
    entry = next(a for a, ns in w.image.names.items() if "_DllMain@12" in ns)
    out.alias("_RealDllMain@12", "fn_%08x" % entry)
    out.alias("_DllMain@12", "_PlainDllMain@12")
    out.section(".drectve", b"/INCLUDE:__tls_used /INCLUDE:__load_config_used", 0xa00)
    return out.bytes(), lost


def link(jobs):
    """Build, convert and link. Returns whether nothing was missing."""
    t0, w, by, count = time.time(), World.get(), collections.defaultdict(list), collections.Counter()
    for va, (_state, _note, path) in w.marks.items():
        by[path].append(va)
    with futures.ProcessPoolExecutor(jobs) as pool:
        made = list(pool.map(convert, sorted(by.items()), chunksize=16))
    wrong = ["%s: %s" % (r[0], x) for r in made for x in r[4]]
    made = [r for r in made if r[1]]
    print("%d files, %d functions, %.0f s" % (len(made), sum(len(r[2]) for r in made), time.time() - t0), flush=True)
    data, lost = data_object(w, set().union(*(r[3] for r in made)), count)

    whole.fetch_libraries()
    os.makedirs(PLAIN, exist_ok=True)
    out = tempfile.mkdtemp(dir=PLAIN)
    dlls = whole.imports()
    files = {d.rsplit(".", 1)[0].lower() + ".lib": objfile.import_library(d, [x[1:] for x in sorted(functions)])
             for d, (_when, functions) in dlls.items() if d not in ("MSVCR110.dll", "MSVCP110.dll")}
    libraries = ["msvcprt.lib", *files, "msvcrt.lib", "delayimp.lib"]
    with open(whole.RESOURCE, encoding="utf-8") as h:
        files["c2.res"] = objfile.version_resource(objfile.compile_version(h.read()))
    files.update({"data.obj": data, "src.lib": objfile.library([("%05d.obj" % i, r[1], r[2]) for i, r in enumerate(made)])})
    files.update({f: open(os.path.join(whole.LIBS, f), "rb").read() for f in whole.LIB_HASHES})
    for f, data in files.items():
        with open(os.path.join(out, f), "wb") as h:
            h.write(data)
    shutil.copyfile(os.path.join(HERE, "lib", "crash.c"), os.path.join(out, "crash.c"))
    rc, text = build.run([build.CL, "/nologo", "/c", "/O1", "/GS-", "/Zl", "crash.c"], cwd=out)
    if not rc:
        rc, text = build.run([
            build.LINK, "/nologo", "/DLL", "/OUT:c2.dll", "/MAP:c2.map", "/MACHINE:X86", "/SUBSYSTEM:CONSOLE", "/BASE:0x10000000",
            "/VERSION:10.0", "/LARGEADDRESSAWARE", "/RELEASE", "/INCREMENTAL:NO", "/OPT:REF,NOICF", "/NODEFAULTLIB", "/SAFESEH:NO",
            *("/DELAYLOAD:" + d for d, (when, _f) in dlls.items() if when == "delay"),
            *("/EXPORT:%s=fn_%08x,@%d" % (n, a, i) for i, (n, a) in enumerate(whole.EXPORTS, 1)),
            "data.obj", "binmode.obj", "crash.obj", "c2.res", "src.lib", *libraries, "kernel32.lib"], cwd=out, timeout=900)
    missing = sorted(set(re.findall(r"unresolved external symbol (\S+)", text)))
    for f in ("c2.dll", "c2.map"):
        if not rc and os.path.exists(os.path.join(out, f)):
            os.replace(os.path.join(out, f), os.path.join(PLAIN, f))
    shutil.rmtree(out, ignore_errors=True)
    for x in wrong + lost + ["nothing defines " + n for n in missing]:
        print("  " + x)
    if rc and not missing:
        print(text[-1500:])
    for what, n in count.items():
        print("%9d bytes  %s" % (n, what))
    print("linked %s, %.0f s" % (os.path.join("work", "plain", "c2.dll"), time.time() - t0) if not rc else "the link failed")
    return not rc and not wrong and not lost


# ---------------------------------------------------------------- trying it out

def x64(dll):
    """The two compilers to compare: folders with the x64 cl.exe, one with the original c2.dll and one with this one."""
    first, ours = os.path.join(X64, "orig"), os.path.join(X64, "ours")
    if not os.path.exists(os.path.join(first, "link.exe")):
        import setup
        if os.name != "nt" and not shutil.which("msiextract"):
            sys.exit("msiextract is missing: install msitools (apt install msitools, brew install msitools)")
        print("fetching the x64 compiler from", setup.URL, flush=True)
        os.makedirs(PLAIN, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=PLAIN) as tmp:
            x = setup.fetch(setup.Image(None), tmp, ["packages/vc_compilercore86", "packages/vc_compilercore86res/enu"])
            b = os.path.join(setup.vs_root(x), "VC", "bin")
            new = os.path.join(tmp, "orig")
            os.makedirs(os.path.join(new, "1033"))
            for f in ("cl.exe", "c1.dll", "c1xx.dll", "c2.dll", "link.exe"):
                shutil.copyfile(os.path.join(b, "x86_amd64", f), os.path.join(new, f))
            shutil.copyfile(os.path.join(b, "1033", "clui.dll"), os.path.join(new, "1033", "clui.dll"))
            for f in ("msvcr110.dll", "msvcp110.dll", "mspdb110.dll", "mspdbcore.dll", "mspdbsrv.exe", "msobj110.dll", "cvtres.exe"):
                shutil.copyfile(os.path.join(build.WORK, "vc11", "bin", f), os.path.join(new, f))
            if setup.sha256(os.path.join(new, "c2.dll")) != setup.sha256(target.DLL):
                sys.exit("the package's c2.dll is not the one this project decompiles")
            os.makedirs(X64, exist_ok=True)
            shutil.rmtree(first, ignore_errors=True)
            shutil.move(new, first)
    shutil.rmtree(ours, ignore_errors=True)
    shutil.copytree(first, ours)
    shutil.copyfile(dll, os.path.join(ours, "c2.dll"))
    return first, ours


def same_way(data):
    """An object file or a message without what differs between two runs of the same compiler: times, ids, folders."""
    data = re.sub(rb"x64([\\/]+)(orig|ours)", rb"x64\1same", data)
    data = re.sub(rb"(try[\\/]\d+)[abc](?=[\\/])", rb"\1", data)
    return re.sub(rb"(\x04\0\0\0..\x15\x15).{16}", rb"\1", data, flags=re.S)           # the id of a PDB file


def run_compiler(compiler, path, options, folder):
    """(exit code, messages); the listing, the object and the PDB file go to the folder"""
    os.makedirs(folder)
    drive = "" if build.NATIVE else "Z:"
    with open(path, encoding="utf-8", errors="replace") as h:
        options = [*options, *(o for o in build.settings(h.read())[1] if o.startswith("/Zc:"))]     # what its text needs
    return build.run([os.path.join(compiler, "cl.exe"), "/nologo", "/c", "/EHsc", *options, "/X", "/Isrc\\include",
                      "/Iwork\\vc11\\include", "/FAc", "/Fa" + drive + os.path.join(folder, "x.cod"),
                      "/Fo" + drive + os.path.join(folder, "x.obj"), "/Fd" + drive + os.path.join(folder, "x.pdb"),
                      drive + os.path.abspath(path)], timeout=300)


def compile_with(compiler, path, options, folder):
    """(exit code, listing, object, messages, the messages as they came)"""
    rc, text = run_compiler(compiler, path, options, folder)

    def read(name):
        p = os.path.join(folder, name)
        return open(p, "rb").read() if os.path.exists(p) else b""
    obj = read("x.obj")
    listing = re.sub(rb"(?m)^; (Listing|File) .*$", b"", read("x.cod"))
    # the compiler works on several functions at a time: the order of its remarks is not always the same
    lines = sorted(same_way(text.encode("latin1")).split(b"\n"))
    return rc, listing, same_way(obj[:4] + bytes(4) + obj[8:]), lines, text


def named(text):
    """The report of crash.c with names."""
    image, at = target.Image(), []
    with open(os.path.join(PLAIN, "c2.map"), errors="replace") as h:
        for line in h:
            m = re.match(r"\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s", line)
            if m:
                at.append((int(m[2], 16) - whole.BASE, m[1]))
    at.sort()

    def name(m):
        a = int(m[1], 16)
        i = bisect.bisect_right(at, (a, "\xff")) - 1
        n = at[i][1] if i >= 0 else "?"
        f = re.match(r"fn_([0-9a-f]{8})$", n)
        return "%s+0x%x" % ("0x%s %s" % (f[1], image.by_va[int(f[1], 16)].name) if f else n, a - at[i][0])
    lines = [x for x in text.split("\n") if x.startswith(("CRASH", "STACK"))]
    return "\n".join("    " + re.sub(r"(?<= )([0-9a-f]{8})(?=,|$)", name, x, count=1) for x in lines[:14])


def compare_one(job):
    """(what differs or None, functions compiled; None when both refuse the program)"""
    number, path, options, compilers, folder = job
    r = [compile_with(c, path, options, os.path.join(folder, "try", "%d%s" % (number, k))) for c, k in zip(compilers, "ab")]
    (rc, listing, obj, text, _raw), (rc2, listing2, obj2, text2, raw) = r
    if rc != rc2 or "CRASH" in raw:
        return "ours ends with %d, the original with %d\n%s" % (rc2, rc, named(raw)), 0
    if rc:
        return None if text == text2 else "other messages for a program with errors", None
    split = lambda t: {m[1]: m[0] for m in re.finditer(rb"(?ms)^(\S+)\s+PROC.*?^\1\s+ENDP", t)}
    a, b = split(listing), split(listing2)
    if listing != listing2:
        other = [n.decode("latin1") for n in a if a[n] != b.get(n)]
        return "%d of %d functions differ: %s" % (len(other), len(a), ", ".join(other[:3])), len(a)
    if text == text2 and obj == obj2:
        return None, len(a)
    again = compile_with(compilers[0], path, options, os.path.join(folder, "try", "%dc" % number))    # a name as long as the others
    if (obj != again[2]) >= (obj != obj2) and (text != again[3]) >= (text != text2):
        return None, len(a)                              # so does the original from one run to the next
    return "the same code, but another %s" % ("object file" if obj != obj2 else "message"), len(a)


def attempt(paths, options, jobs, dll=os.path.join(PLAIN, "c2.dll")):
    """Compile with both and compare. Returns whether all agree. tools/named.py uses it for its own c2.dll."""
    if not os.path.exists(dll):
        sys.exit("link it first: python3 " + os.path.relpath(sys.argv[0]))
    if not paths:                                        # five programs written for this, and eight of our own large files
        paths = sorted(glob.glob(os.path.join(HERE, "try", "*.c*"))) + \
            sorted(glob.glob(os.path.join(target.ROOT, "src", "**", "*.cpp"), recursive=True), key=os.path.getsize)[-160::20]
    compilers = x64(dll)
    with tempfile.TemporaryDirectory(dir=PLAIN) as folder:
        work = [(i, p, o.split(), compilers, folder) for i, (p, o) in enumerate((p, o) for p in paths for o in options)]
        bad = functions = refused = 0
        with futures.ThreadPoolExecutor(jobs) as pool:
            for (_n, path, given, _c, _f), (wrong, n) in zip(work, pool.map(compare_one, work)):
                functions, refused = functions + (n or 0), refused + (n is None)
                if wrong:
                    bad += 1
                    print("%s %s: %s" % (os.path.relpath(path, target.ROOT), " ".join(given), wrong), flush=True)
    print("%d of %d builds are the same, %d functions" % (len(work) - bad, len(work), functions) +
          (" (%d builds of these both compilers refuse: errors in the program or options)" % refused if refused else ""))
    return not bad


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--try", dest="attempt", nargs="*", metavar="FILE", help="compile these with both and compare")
    ap.add_argument("--options", action="append", help="options for --try")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    a = ap.parse_args()
    if a.attempt is not None:
        return not attempt(a.attempt, a.options or OPTIONS, a.jobs)
    return not link(a.jobs)


if __name__ == "__main__":
    sys.exit(main())
