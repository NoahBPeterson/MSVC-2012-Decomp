#!/usr/bin/env python3
"""Whole programs, built with the original c2.dll and with ours: the same program byte for byte, and the same output.

  python3 tools/ltcg.py                               # with work/named/c2.dll, which tools/named.py links
  python3 tools/ltcg.py --dll work/plain/c2.dll       # with another one
  python3 tools/ltcg.py --options "/O2 /GL /MT"       # with these options (can be repeated)
  python3 tools/ltcg.py --files a.cpp b.cpp           # each of these files by itself, as a DLL that is not run

The program is tools/try/program: five files that call each other. With /GL the compiler only writes down what it read, and
link.exe /LTCG has c2.dll make the code of all files at once. c2.dll does things there that it does in no other build: it inlines
across files, changes calling conventions, and reads the types of the program.

Run it on Windows when you can. Windows ends a program that writes behind its memory, and wine often does not: that is how
two faults in the link by name stayed unseen. What is only the time, an id or a folder is left out of the comparison.
The first run fetches the x64 linker and libraries from the disc image that setup.py uses.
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
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    a = ap.parse_args()
    if not os.path.exists(a.dll):
        sys.exit("there is no %s: python3 tools/named.py links it" % a.dll)
    compilers = plain.x64(a.dll)
    libraries(compilers[0])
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
