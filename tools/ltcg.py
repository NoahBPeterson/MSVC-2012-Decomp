#!/usr/bin/env python3
"""Whole programs, built with the original c2.dll and with ours: the same program byte for byte, and the same output.

  python3 tools/ltcg.py                               # with work/named/c2.dll, which tools/named.py links
  python3 tools/ltcg.py --dll work/plain/c2.dll       # with another one
  python3 tools/ltcg.py --options "/O2 /GL /MT"       # with these options (can be repeated)
  python3 tools/ltcg.py --files a.cpp b.cpp           # each of these files by itself, as a DLL that is not run
  python3 tools/ltcg.py --profile                     # profile-guided builds: /LTCG:PGINSTRUMENT, run, /LTCG:PGOPTIMIZE

The program is tools/try/program: five files that call each other. With /GL the compiler only writes down what it read, and
link.exe /LTCG has c2.dll make the code of all files at once. c2.dll does things there that it does in no other build: it inlines
across files, changes calling conventions, and reads the types of the program.

Run it on Windows when you can. Windows ends a program that writes behind its memory, and wine often does not: that is how
two faults in the link by name stayed unseen. What is only the time, an id or a folder is left out of the comparison.
The first run fetches the x64 linker and libraries from the disc image that setup.py uses.

--profile: c2.dll first adds counters to the program (PGINSTRUMENT), the program runs and writes down what it counted, and c2.dll
then makes the code again with those counts (PGOPTIMIZE): what is run often for speed and in a row, the rest small and out of the
way. This is how the original c2.dll itself was built. The tools for it (pgodb110.dll, pgort.lib and others) are not on the
update's disc image; the first run fetches two packages, about 190 MB, from Microsoft's image of Visual Studio 2012 Premium.
An instrumented program carries stamps of when it was linked and addresses of the compiler's own memory: it is built twice with
the original, and what differs between those two, or is such an address, is left out of the comparison with ours.
"""
import argparse, concurrent.futures as futures, os, re, shutil, struct, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, "lib"), HERE]
import build, plain, target

PROGRAM = os.path.join(HERE, "try", "program")
LIB = os.path.join(plain.X64, "lib")
FROM_CORE = ("msvcrt.lib", "msvcprt.lib", "libcmt.lib", "libcpmt.lib", "oldnames.lib")
OPTIONS = ["/O2 /GL /MD", "/O1 /GL /MD", "/Ox /GL /MD /fp:fast", "/O2 /GL /MD /Gy /arch:AVX", "/O2 /GL /MT /GS-", "/Od /GL /MD",
           "/O2 /GL /MD /Zi", "/O2 /GL /MD /Ob1 /Gw", "/O2 /GL /MD /Qpar", "/O2 /MD"]
ARGUMENTS = "1", "777", "20000"
PROFILE_URL = "https://download.microsoft.com/download/1/3/1/131D8A8C-95D8-41D4-892A-1DF6E3C5DF7D/VS2012_PREM_enu.iso"
PROFILE_OPTIONS = ["/O2 /GL /MD", "/O1 /GL /MD", "/Ox /GL /MD /fp:fast", "/O2 /GL /MD /Gy /arch:AVX", "/O2 /GL /MT /GS-", "/O2 /GL /MD /Ob1 /Gw"]
PGO = os.path.join(plain.PLAIN, "pgo")                  # pgort.lib and pgort110.dll for x64, and the tools link.exe calls
TOOLS = ("pgodb110.dll", "pgomgr.exe", "pgocvt.exe", "pgosweep.exe")
CRASH = re.compile(r"C1001|\bEip +=")


def there(path):
    return path if build.NATIVE else "Z:" + path


def link(compiler, folder, *args):
    return build.run([os.path.join(compiler, "link.exe"), "/nologo", "/MACHINE:X64", "/INCREMENTAL:NO", *args], cwd=folder, timeout=600)


def compile_(compiler, folder, options, paths):
    return build.run([os.path.join(compiler, "cl.exe"), "/nologo", "/c", "/EHsc", *options, "/X",
                      "/I" + there(os.path.join(target.ROOT, "src", "include")),
                      "/I" + there(os.path.join(build.WORK, "vc11", "include")), "/Fdx.pdb", *map(there, paths)], cwd=folder, timeout=600)


def libraries(compiler):
    """The x64 runtime libraries, and a kernel32.lib of the functions they need, so that no Windows SDK has to be there."""
    if os.path.exists(os.path.join(LIB, "kernel32.lib")):
        return
    import setup
    print("fetching the x64 libraries from", setup.URL, flush=True)
    with tempfile.TemporaryDirectory(dir=plain.PLAIN) as tmp:
        new = os.path.join(tmp, "lib")
        os.makedirs(new)
        x = setup.fetch(setup.Image(None), tmp, ["packages/vc_librarycore86"])
        for f in (*FROM_CORE, "vcomp.lib"):
            shutil.copyfile(os.path.join(setup.vs_root(x), "VC", "lib", "amd64", f), os.path.join(new, f))
        shutil.copyfile(os.path.join(setup.vs_root(x), "VC", "redist", "x64", "Microsoft.VC110.OpenMP", "vcomp110.dll"),
                        os.path.join(new, "vcomp110.dll"))
        need = set()
        for runtime in ("/MD", "/MT"):
            compile_(compiler, new, ["/O2", runtime], program())
            _rc, text = link(compiler, new, "/OUT:x.exe", "/SUBSYSTEM:CONSOLE", "/NODEFAULTLIB:kernel32.lib", "/NODEFAULTLIB:uuid.lib", *objects(program()))
            need |= set(re.findall(r"unresolved external symbol (?:__imp_)?(\w+)", text))
        with open(os.path.join(new, "kernel32.def"), "w") as h:
            h.write("LIBRARY KERNEL32.dll\nEXPORTS\n" + "".join("  %s\n" % n for n in sorted(need)))
        rc, text = build.run([os.path.join(compiler, "link.exe"), "/LIB", "/NOLOGO", "/DEF:kernel32.def", "/OUT:kernel32.lib", "/MACHINE:X64"], cwd=new)
        if rc or not need:
            sys.exit("no kernel32.lib: " + text)
        shutil.rmtree(LIB, ignore_errors=True)
        os.makedirs(LIB)
        for f in (*FROM_CORE, "vcomp.lib", "vcomp110.dll", "kernel32.lib"):         # the last one last: it says that all are there
            shutil.move(os.path.join(new, f), os.path.join(LIB, f))


def profile_tools(compilers):
    """The profile tools next to each link.exe. They are the first release's (11.0.50727), and work with the update's linker."""
    if not os.path.exists(os.path.join(PGO, "pgort.lib")):
        import setup
        print("fetching the profile tools from", PROFILE_URL, flush=True)
        with tempfile.TemporaryDirectory(dir=plain.PLAIN) as tmp:
            update, setup.URL = setup.URL, PROFILE_URL
            try:
                x = setup.fetch(setup.Image(None), tmp, ["packages/professionalcore/setup", "packages/vc_libraryextended"])
            finally:
                setup.URL = update
            vc, new = os.path.join(setup.vs_root(x), "VC"), os.path.join(tmp, "pgo")
            os.makedirs(os.path.join(new, "1033"))
            for f in TOOLS:
                at = os.path.join(vc, "bin", "x86_amd64", f)
                shutil.copyfile(at if os.path.exists(at) else os.path.join(vc, "bin", f), os.path.join(new, f))
            shutil.copyfile(os.path.join(vc, "bin", "1033", "pgoui.dll"), os.path.join(new, "1033", "pgoui.dll"))
            shutil.copyfile(os.path.join(vc, "bin", "amd64", "pgort110.dll"), os.path.join(new, "pgort110.dll"))
            shutil.copyfile(os.path.join(vc, "lib", "amd64", "pgort.lib"), os.path.join(new, "pgort.lib"))      # the last one last
            shutil.rmtree(PGO, ignore_errors=True)
            shutil.move(new, PGO)
    for c in compilers:
        for f in (*TOOLS, os.path.join("1033", "pgoui.dll")):
            shutil.copyfile(os.path.join(PGO, f), os.path.join(c, f))


def profiled(job):
    """(what came of it, the instrumented program, what it printed, the optimised program, what that printed)"""
    folder, compiler, options = job
    os.makedirs(folder)
    for f in ("pgort.lib", "pgort110.dll"):
        shutil.copy(os.path.join(PGO, f), folder)
    shutil.copy(os.path.join(LIB, "vcomp110.dll"), folder)
    rc, text = compile_(compiler, folder, options.split(), program())
    if rc:
        return "cl fails", b"", re.findall(r"(?:error|fatal) .*", text)[:3], b"", None
    how = ["/SUBSYSTEM:CONSOLE", "/NODEFAULTLIB:uuid.lib", "/LIBPATH:" + there(LIB), "/LIBPATH:.", *objects(program())]
    made, said = [], []
    for step, out in (("/LTCG:PGINSTRUMENT", "x.exe"), ("/LTCG:PGOPTIMIZE", "y.exe")):
        rc, text = link(compiler, folder, "/OUT:" + out, step, "/PGD:x.pgd", *how)
        if CRASH.search(text) or not os.path.exists(os.path.join(folder, out)):
            return "%s %s" % (step, "CRASHED" if CRASH.search(text) else "fails"), b"", re.findall(r"(?:error|fatal) .*", text)[:3], b"", None
        with open(os.path.join(folder, out), "rb") as h:
            made.append(same_way(h.read()))
        said.append([build.run([os.path.join(folder, out), n], cwd=folder, timeout=300) for n in ARGUMENTS])
        if any(rc or not text for rc, text in said[-1]):
            return "%s does not run" % out, b"", said[-1], b"", None
        if out == "x.exe" and not any(f.endswith(".pgc") for f in os.listdir(folder)):
            return "the instrumented program wrote no counts", b"", None, b"", None
    return "ran", made[0], said[0], made[1], said[1]


def but_stamps(a, b, c):
    """Do a and c differ only in what also changes from one build by the original to the next? That is the 4-byte words in which a and
    b, two such builds, differ, and a table of addresses in the compiler's own memory, which PGINSTRUMENT leaves in the program (the
    program overwrites them when it starts): rows of words that are all higher or all lower by one and the same amount."""
    if not len(a) == len(b) == len(c):
        return False
    loose = {i & ~3 for i in range(len(a)) if a[i] != b[i]}
    left = sorted({i & ~3 for i in range(len(a)) if a[i] != c[i]} - loose)
    word = lambda d, i: struct.unpack_from("<I", d, i)[0]
    moved = {(word(c, i) - word(a, i)) & 0xffffffff for i in left}
    rows = sum(1 for k, i in enumerate(left) if k == 0 or left[k - 1] != i - 4)
    return not left or len(moved) == 1 and len(left) >= 4 * rows


def profile(compilers, options, jobs):
    profile_tools(compilers)
    bad = 0
    with tempfile.TemporaryDirectory(dir=plain.PLAIN) as tmp, futures.ThreadPoolExecutor(jobs) as pool:
        made = list(pool.map(profiled, [(os.path.join(tmp, str(k), w), c, o) for k, o in enumerate(options)
                                        for w, c in (("0", compilers[0]), ("again", compilers[0]), ("1", compilers[1]))]))
    for k, o in enumerate(options):
        theirs, again, ours = made[3 * k:3 * k + 3]
        if theirs[0] != "ran" or ours[0] != "ran":
            what = "%s with both: %s" % (theirs[0], theirs[2]) if theirs[0] == ours[0] else "NOT THE SAME: original %s, ours %s" % (theirs[0], ours[0])
        else:
            wrong = [w for w, good in (("the instrumented program", again[0] == "ran" and but_stamps(theirs[1], again[1], ours[1])),
                                       ("what the instrumented program prints", theirs[2] == ours[2]),
                                       ("the optimised program", theirs[3] == ours[3]),
                                       ("what the optimised program prints", theirs[4] == ours[4])) if not good]
            what = "NOT THE SAME: " + ", ".join(wrong) if wrong else "the same: instrumented %d bytes, optimised %d bytes" % (len(ours[1]), len(ours[3]))
        bad += not what.startswith("the same")
        print("%s, profile-guided: %s" % (o, what))
    print("%d of %d are the same" % (len(options) - bad, len(options)))
    return bad > 0


def program():
    return sorted(os.path.join(PROGRAM, f) for f in os.listdir(PROGRAM) if f.endswith(".cpp"))


def objects(paths):
    return [os.path.splitext(os.path.basename(p))[0] + ".obj" for p in paths]


def same_way(d):
    """A program without its times and ids."""
    d = bytearray(d)
    pe = struct.unpack_from("<I", d, 0x3c)[0]
    time = bytes(d[pe + 8:pe + 12])
    d[pe + 0x58:pe + 0x5c] = bytes(4)                                                # the checksum
    return re.sub(rb"RSDS.{20}", b"RSDS", bytes(d).replace(time, bytes(4)), flags=re.S)


def one(job):
    """(what came of it, the program, what it printed)"""
    folder, compiler, options, paths, alone = job
    os.makedirs(folder)
    options = options.split()
    if alone:
        with open(paths[0], encoding="utf-8", errors="replace") as h:
            options += [o for o in build.settings(h.read())[1] if o.startswith("/Zc:")]            # what its text needs
    rc, text = compile_(compiler, folder, options, paths)
    if rc:
        return "cl %s" % ("CRASHED" if CRASH.search(text) or rc < 0 or rc > 0xffff else "refuses it"), b"", re.findall(r"(?:error|fatal) .*", text)[:3]
    ltcg = ["/LTCG"] if "/GL" in options else []
    debug = ["/DEBUG", "/PDBALTPATH:x.pdb"] if "/Zi" in options else []
    out = os.path.join(folder, "x.dll" if alone else "x.exe")
    how = ["/DLL", "/NOENTRY", "/FORCE", "/OPT:NOREF", "/NODEFAULTLIB"] if alone else \
        ["/SUBSYSTEM:CONSOLE", "/NODEFAULTLIB:uuid.lib", "/LIBPATH:" + there(LIB)]
    rc, text = link(compiler, folder, "/OUT:" + os.path.basename(out), *ltcg, *debug, *how, *objects(paths))
    if CRASH.search(text) or not os.path.exists(out):
        return "link " + ("CRASHED" if CRASH.search(text) else "fails"), b"", re.findall(r"(?:error|fatal) .*", text)[:3]
    with open(out, "rb") as h:
        made = same_way(h.read())
    if alone:
        return "linked", made, None
    shutil.copy(os.path.join(LIB, "vcomp110.dll"), folder)
    said = [build.run([out, n], cwd=folder, timeout=120) for n in ARGUMENTS]
    return "does not run" if any(rc or not text for rc, text in said) else "ran", made, said


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--dll", default=os.path.join(target.ROOT, "work", "named", "c2.dll"))
    ap.add_argument("--options", action="append")
    ap.add_argument("--files", nargs="+", default=[])
    ap.add_argument("--profile", action="store_true", help="profile-guided builds of the program")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    a = ap.parse_args()
    if not os.path.exists(a.dll):
        sys.exit("there is no %s: python3 tools/named.py links it" % a.dll)
    compilers = plain.x64(a.dll)
    libraries(compilers[0])
    if a.profile:
        return profile(compilers, a.options or PROFILE_OPTIONS, a.jobs)
    groups = [[os.path.abspath(f)] for f in a.files] or [program()]
    builds = [(g, o) for g in groups for o in a.options or OPTIONS]
    bad = 0
    with tempfile.TemporaryDirectory(dir=plain.PLAIN) as tmp, futures.ThreadPoolExecutor(a.jobs) as pool:
        made = list(pool.map(one, [(os.path.join(tmp, str(k), str(w)), c, o, g, bool(a.files))
                                   for k, (g, o) in enumerate(builds) for w, c in enumerate(compilers)]))
    for k, (g, o) in enumerate(builds):
        theirs, ours = made[2 * k], made[2 * k + 1]
        good = theirs == ours and theirs[0] in ("ran", "linked")
        bad += not good
        what = "the same, %d bytes" % len(ours[1]) if good else "NOT THE SAME: original %s, ours %s" % (theirs[0], ours[0]) if theirs[0] != ours[0] \
            else "%s with both: %s" % (theirs[0], theirs[2]) if theirs[0] not in ("ran", "linked") else \
            "NOT THE SAME: %s" % ("another program" if theirs[1] != ours[1] else "it prints something else")
        print("%s%s: %s" % (os.path.relpath(g[0]) + " " if a.files else "", o, what))
    print("%d of %d are the same" % (len(builds) - bad, len(builds)))
    return bad > 0


if __name__ == "__main__":
    sys.exit(main())
