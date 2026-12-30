#!/usr/bin/env python3
"""Link a c2.dll from src/ under the names the source gives, and try it out.

  python3 tools/named.py                  build every file, link work/named/c2.dll, and say what does not fit
  python3 tools/named.py --copies         also list the copies of finished functions that are still in use
  python3 tools/named.py --try [FILES]    compile with the original c2.dll and with this one, and compare (as tools/plain.py --try)

tools/plain.py joins our functions by their address in the original, and takes the data and the table of start-up functions
from there. Here nothing comes from the original: link.exe gets the objects as the compiler made them, and a name means
what the source says. Only one thing is changed before, because many files of src/ carry a copy of what belongs to another:

* a function that has its marker in another file is taken from there (the copy helps the compiler, and may even be a stand-in
  with another body);
* a function without a marker stays private to each file that defines it, as its types are the ones that file was compiled with;
* a variable or a table exists once, as in the original;
* a start-up function that the original does not have is not run. It is there to make the compiler generate something, with
  stand-ins for classes that may have another size than the real ones.

What the link then shows, and no other check: names that nobody defines, variables that are two in our source and one in the
original, start-up functions that are not in c2's own table, copies that do something else than the function.
Everything is written to work/named/, which is never committed. docs/whole.md has more.
"""
import argparse, bisect, collections, concurrent.futures as futures, glob, json, os, re, shutil, struct, sys, time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, "lib"), HERE]
import build, check, compare, markers, objedit, objfile, plain, tables, target, whole

NAMED = os.path.join(target.ROOT, "work", "named")
DATA = 0x102e3000                                        # where the original's variables start
STARTUP = range(0x1001b584, 0x1001c858, 4)               # its table of start-up functions
IN_TABLE = ".rdata$init"                                 # the section of ours (src/include/startup_table.h)
# DoStartupInits clears the variables between two borders. What it must not clear comes before the first, so the order of these
# files matters; the other files stand in the order in which the original runs their start-up functions.
KEPT = ("src/globals-persistent/", "src/imeta/shim_globals.cpp", "src/imeta/getruntimeinfo.cpp")
BORDERS = {"src/dll/data_start.cpp": 1, "src/dll/data_end.cpp": 3}


def compile_one(path):
    """(path, the object file's bytes, {name: (address, whether it is as in the original)} of its data, what went wrong)"""
    w = plain.World.get()
    try:
        obj = build.build(path, ltcg=False)
    except build.BuildError as e:
        return path, None, {}, "does not build: " + str(e)[-200:]
    data = {}
    for a, found in tables.defined(w.image, [obj], w.names).items():
        a, size = int(a, 16), len(found[1]) // 2
        data[found[0]] = a, not found[3] and not tables.goes_on(w.image, a, size)
    return path, obj.d, data, None


def convention(name):
    """How a function with this name is called."""
    if name.startswith("@"):
        return "fastcall"
    if not name.startswith("?"):
        return "cdecl"
    name = re.sub(r"\?[0-9A-P]\?\?.*?@Z@", "", name)           # a type that is local to a function has that one's whole name in it
    m = re.search(r"@@(?:Y|[ACIKQSUEM][ABCD]?)([AGIE])", name)
    return {"A": "cdecl", "G": "stdcall", "I": "fastcall", "E": "thiscall"}[m[1]] if m else None


class Program:
    """All objects, and what is changed in each."""
    def __init__(self, made):
        self.w, self.marks = plain.World.get(), plain.World.get().marks
        self.path, self.raw, self.data = [m[0] for m in made], [m[1] for m in made], [m[2] for m in made]
        self.index = {p: i for i, p in enumerate(self.path)}
        self.public = [objedit.public(d) for d in self.raw]
        self.code = [{n for n, s in names.items() if objedit.is_code(d, s)} for d, names in zip(self.raw, self.public)]
        self.drop, self.hide, self.share = ([set() for _ in made] for _ in range(3))
        self.alias, self.notes = {}, []
        self.home = {a: path for a, path in markers.tables()[0].items()}
        self.home.update({a: m[2] for a, m in self.marks.items()})
        self.library = set().union(*(library_names(os.path.join(whole.LIBS, f)) for f in whole.LIB_HASHES if f.endswith(".lib")))

    def real(self, address):
        """(object, name) of the finished function at an address of the original."""
        i = self.index.get(self.marks[address][2]) if address in self.marks else None
        return next(((i, n) for n in sorted(self.code[i]) if self.w.names.where(n) == address), None) if i is not None else None

    def pops(self, i, name):
        """How many bytes of arguments a function takes off the stack; None when it ends in a call or a jump."""
        code = objedit.contents(self.raw[i], self.public[i][name])
        return next((int(x.op_str or "0", 0) for x in compare.MD.disasm(bytes(code), 0) if x.mnemonic == "ret"), None)

    def text(self, i, name):
        """A function's code, and what it refers to."""
        d, section = self.raw[i], self.public[i][name]
        at = {k: (n, s) for k, _o, n, _v, s, _t, _c, _m in objedit.symbols(d)}
        where = self.w.names.where
        return objedit.contents(d, section), [(o, how, where(at[k][0]) or (at[k][0] if at[k][1] <= 0 else None))
                                              for o, k, how in objedit.relocations(d, section)]

    def settle(self):
        who = collections.defaultdict(list)
        for i, names in enumerate(self.public):
            for n in names:
                who[n].append(i)
        for n, files in who.items():
            a, code = self.w.names.where(n), n in self.code[files[0]]
            home = self.index.get(self.home.get(a))
            if code:
                self.function(n, a, files, home)
            elif len(files) > 1 or a and home not in files:
                self.variable(n, a, files, home)
        self.statics()
        self.undefined(set(who))

    def function(self, name, a, files, home):
        if home is not None and home not in files and not name.startswith(("??_G", "??_E")):
            # The original has one function for two names, so this is another name for the finished one. What stands here is
            # often a body that was made up to keep the call.
            real = self.real(a)
            if real and convention(name) == convention(real[1]) and (
                    all(self.text(i, name) == self.text(*real) for i in files) or
                    len({self.pops(*real), *(self.pops(i, name) for i in files)} - {None}) < 2):
                self.alias[name] = real[1]
                for i in files:
                    self.drop[i].add(name)
                return
        if name in self.library and home not in files:   # made here as well, and different from the C runtime's
            keep, files = None, files + [None]
        else:
            keep = home if home in files else None
        if len(files) < 2:
            return
        for i in files if keep is not None else [i for i in files if i is not None and (None in files or i != files[0])]:
            if i != keep:
                (self.drop if keep is not None else self.hide)[i].add(name)

    def variable(self, name, a, files, home):
        if not a:                                        # strings, tables of virtual functions: the linker takes one of them
            if not all(objedit.is_shared(self.raw[i], self.public[i][name]) for i in files):
                for i in files[1:]:
                    self.hide[i].add(name)
            return
        if home not in files:
            starts = "??__E" + name[1:].split("@")[0] + "@"
            good = [i for i in files if any(n.startswith(starts) for n in objedit.static_functions(self.raw[i]))] or \
                [i for i in files if self.data[i].get(name, (0, False))[1]]
            if a < DATA and not good and a not in (STARTUP.start - 4, STARTUP.stop) and any(name in self.data[i] for i in files):
                self.notes.append("0x%08x %s is nowhere as in the original: %s" % (a, name, " ".join(self.path[i] for i in files)))
            home = (good or files)[0]
        for i in files:
            if i != home:
                self.drop[i].add(name)

    def statics(self):
        """Functions and variables that a file keeps to itself although the original has one of them."""
        shared = collections.defaultdict(list)
        for i, d in enumerate(self.raw):
            for n in objedit.static_functions(d):
                a = self.w.names.where(n)
                real = self.real(a) if a in self.marks and self.marks[a][2] != self.path[i] else None
                if real and convention(n) == convention(real[1]):
                    self.drop[i].add(n)
                    if n != real[1]:
                        self.alias[n] = real[1]
            for n in objedit.static_variables(d):
                a = self.w.names.where(n)
                if a and a >= DATA and (target.address_in_name(n) is not None or n.startswith("??_B")):
                    shared[a].append((i, n))
        everywhere = {self.w.names.where(n): n for names, code in zip(self.public, self.code) for n in names if n not in code}
        for a, places in shared.items():
            name = everywhere.get(a)
            if not name and len(places) > 1:
                i, name = places.pop(0)
                self.share[i].add(name)
            for i, n in places if name else ():
                self.drop[i].add(n)
                if n != name:
                    self.alias[n] = name

    def start_up(self):
        """For each object the start-up functions that are run: those in c2's own table, and what the C runtime's list has in the original."""
        w, keep = self.w, [set() for _ in self.raw]
        listed = {w.image.dword(a) for lo, hi in target.STARTUP for a in range(lo, hi, 4)} & set(self.marks)
        for va in listed:
            i = self.index.get(self.marks[va][2])
            obj = build.build(self.marks[va][2], ltcg=False)
            try:
                c = check.pick(w.image, obj, w.image.by_va[va]) or plain.start_up(w.image, obj, va)
            except ValueError:
                continue
            if i is not None and c:
                keep[i].add(c.name)
        for i, d in enumerate(self.raw):
            keep[i].update(n for s, _k, n in objedit.start_up(d)
                           if objedit.section_name(d, s).startswith(IN_TABLE) or w.names.where(n) in listed)
        return keep

    def undefined(self, known):
        """Names nobody defines, for a function that is defined under another."""
        for i, d in enumerate(self.raw):
            for _k, _o, n, value, section, _t, cls, _m in objedit.symbols(d):
                if cls == objedit.PUBLIC and not section and not value and n not in known:
                    known.add(n)
                    real = self.real(self.w.names.where(n))
                    if real:
                        self.alias[n] = real[1]


def library_names(path):
    """What a library defines, from its index."""
    with open(path, "rb") as h:
        d = h.read()
    n, size = struct.unpack_from(">I", d, 68)[0], int(d[56:66])
    return {x.decode("latin1") for x in d[72 + 4 * n:68 + size].split(b"\0")[:n]}


def order(paths, marks, image):
    turn = {}
    for k, a in enumerate(STARTUP):
        f = image.dword(a)
        if f in marks:
            turn.setdefault(marks[f][2], k)
    return sorted(paths, key=lambda p: (0 if p.startswith(KEPT) else BORDERS.get(p, 2), turn.get(p, len(STARTUP)), p))


def link(jobs, copies=False):
    """Build, sort out the copies, and link. Returns whether nothing was missing."""
    t0, w = time.time(), plain.World.get()
    paths = [os.path.relpath(p, target.ROOT).replace("\\", "/")
             for p in glob.glob(os.path.join(target.ROOT, "src", "**", "*.cpp"), recursive=True)]
    whole.fetch_libraries()
    with futures.ProcessPoolExecutor(jobs) as pool:
        made = list(pool.map(compile_one, order(paths, w.marks, w.image), chunksize=16))
    wrong = ["%s %s" % (m[0], m[3]) for m in made if m[3]]
    program = Program([m for m in made if m[1]])
    program.settle()
    print("%d files; %d copies left out, %d private to their file, %d second names, %.0f s" % (
        len(program.path), sum(map(len, program.drop)), sum(map(len, program.hide)), len(program.alias), time.time() - t0), flush=True)

    shutil.rmtree(NAMED, ignore_errors=True)
    os.makedirs(NAMED)
    dlls = whole.imports()
    files = {d.rsplit(".", 1)[0].lower() + ".lib": objfile.import_library(d, [x[1:] for x in sorted(functions)])
             for d, (_when, functions) in dlls.items() if d not in ("MSVCR110.dll", "MSVCP110.dll")}
    libraries = ["msvcprt.lib", *files, "msvcrt.lib", "delayimp.lib", "kernel32.lib"]
    files.update({f: open(os.path.join(whole.LIBS, f), "rb").read() for f in whole.LIB_HASHES})
    with open(whole.RESOURCE, encoding="utf-8") as h:
        files["c2.res"] = objfile.version_resource(objfile.compile_version(h.read()))
    names = ["%05d.obj" % i for i in range(len(program.path))]
    keep = program.start_up()
    objects = [objedit.edit(objedit.without_start_up(d, k), *x)
               for d, k, *x in zip(program.raw, keep, program.drop, program.hide, program.share)]
    print("%d start-up functions left out that the original does not have" %
          sum(not objedit.relocations(d, s)[k][2] for d in objects for s, k, _n in objedit.start_up(d)))
    files.update(zip(names, objects))
    files["c2.rsp"] = "\n".join([
        "/nologo", "/DLL", "/OUT:c2.dll", "/MAP:c2.map", "/MACHINE:X86", "/SUBSYSTEM:CONSOLE", "/BASE:0x10000000",
        "/VERSION:10.0", "/LARGEADDRESSAWARE", "/RELEASE", "/INCREMENTAL:NO", "/OPT:REF,NOICF", "/NODEFAULTLIB", "/SAFESEH:NO",
        *("/DELAYLOAD:" + d for d, (when, _f) in dlls.items() if when == "delay"), *("/EXPORT:%s,@%d" % (n, i) for i, (n, _a) in enumerate(whole.EXPORTS, 1)),
        *("/ALTERNATENAME:%s=%s" % x for x in program.alias.items()), *names, "binmode.obj", "c2.res", *libraries]).encode()
    for f, data in files.items():
        with open(os.path.join(NAMED, f), "wb") as h:
            h.write(data)
    rc, text = build.run([build.LINK, "@c2.rsp"], cwd=NAMED, timeout=900)
    text = re.sub(r"\b(\d{5})\.obj", lambda m: program.path[int(m[1])], text)
    twice = sorted(set(re.findall(r"LNK2005: (.*?) already defined in", text)))
    missing = collections.defaultdict(set)
    for path, name in re.findall(r"(?m)^(\S+) : error LNK20(?:01|19): unresolved external symbol (.*?)(?: referenced in .*)?$", text):
        missing[name].add(path)
    for x in wrong + program.notes + ["defined twice: " + n for n in twice] + \
            ["nobody defines %s: %s" % (n, " ".join(sorted(p)[:3])) for n, p in sorted(missing.items())]:
        print("  " + x)
    if rc and not twice and not missing:
        print(text[-1500:])
    print("%d names defined twice, %d defined by nobody" % (len(twice), len(missing)))
    fits = examine(program, objects, copies)
    print("linked work/named/c2.dll, %.0f s" % (time.time() - t0) if not rc else "the link failed")
    return not rc and not wrong and fits


# ---------------------------------------------------------------- does it fit the original?

def examine(program, objects, copies):
    """Compare what is where with the original. Returns whether everything fits."""
    w, wrong = program.w, []
    image, marks = w.image, w.marks
    syms = [{i: (n, v, s, t, c) for i, _o, n, v, s, t, c, _m in objedit.symbols(d)} for d in objects]
    public = {}
    for i, table in enumerate(syms):
        for k, (n, _v, s, _t, c) in table.items():
            if c == objedit.PUBLIC and s > 0:
                public.setdefault(n, (i, k))

    def address(i, k):
        n, _v, s, t, c = syms[i][k]
        if plain.OWN.match(n):
            return None
        a = w.names.where(n)
        own = s > 0 and c == objedit.STATIC and target.address_in_name(n) is None
        return a if not own or t == objedit.FUNCTION and a in marks else None

    def means(i, k):
        n, v, s, _t, _c = syms[i][k]
        return (i, k) if s > 0 else public.get(program.alias.get(n, n)) if not s else None

    # everything that is reached from what is no COMDAT and from the finished functions
    found, stand_in, seen, todo = collections.defaultdict(dict), collections.defaultdict(set), set(), []
    for i, d in enumerate(objects):
        for s in range(1, struct.unpack_from("<H", d, 2)[0] + 1):
            flags = struct.unpack_from("<I", d, objedit.header(d, s) + 36)[0]
            if not flags & 0x1800:
                todo.append((i, s))
        todo += [(i, s) for k, (_n, _v, s, _t, c) in syms[i].items() if c == objedit.PUBLIC and s > 0 and address(i, k) in marks]
    while todo:
        x = todo.pop()
        if x in seen:
            continue
        seen.add(x)
        for _at, k, _how in objedit.relocations(objects[x[0]], x[1]):
            to = means(x[0], k)
            if to is None:
                continue
            i, j = to
            n, v, s, _t, _c = syms[i][j]
            todo.append((i, s))
            a = address(x[0], k) or address(i, j)
            if a in marks:
                if marks[a][2] != program.path[i]:
                    stand_in[a].add((program.path[i], n))
            elif a and not objedit.is_code(objects[i], s):
                found[a][i, s, v] = n

    # variables: one definition for each address, none inside another, and the original's first value
    starts = collections.defaultdict(list)
    for i, table in enumerate(syms):
        for n, v, s, _t, _c in table.values():
            if s > 0 and not objedit.LABEL.match(n):
                starts[i, s].append(v)
    relocated, spans = sorted(image.rel), []
    for a, places in sorted(found.items()):
        if a >= DATA and len(places) > 1:
            wrong.append("0x%08x is %d variables: %s" % (a, len(places), ", ".join("%s in %s" % (n, program.path[i])
                                                                                  for (i, _s, _v), n in places.items())))
        for (i, s, v), n in places.items():
            body = objedit.contents(objects[i], s)
            end = min([x for x in starts[i, s] if x > v] + [len(body)])
            spans.append((a, a + end - v, n, program.path[i]))
            mine = {at - v for at, _k, _how in objedit.relocations(objects[i], s) if v <= at < end}
            try:
                theirs = image.bytes(a, end - v)
            except Exception:
                continue
            k = bisect.bisect_left(relocated, a)
            gone = set()
            while k < len(relocated) and relocated[k] < a + end - v:
                gone.add(relocated[k] - a)
                k += 1
            skip = {x + y for x in mine | gone for y in range(4)}
            off = next((x for x in range(min(len(theirs), end - v) - 7) if x not in skip and theirs[x] != body[v + x]), None)
            if off is not None and ("??__E" + n[1:].split("@")[0] + "@") not in "".join(objedit.static_functions(objects[i])):
                wrong.append("0x%08x %s in %s starts with another value, from byte %d on" % (a, n, program.path[i], off))
    last = None
    for x in sorted(x for x in spans if x[0] >= DATA):
        if last and last[0] < x[0] and x[0] <= last[1] - 8:                # nearer to the end it may be padding
            wrong.append("0x%08x %s (%s) lies inside 0x%08x %s (%s)" % (x[0], x[2], x[3], last[0], last[2], last[3]))
        if not last or x[1] > last[1]:
            last = x

    # start-up functions: in c2's table, and after those whose variables they read
    turn, k = {}, 0
    for i, d in enumerate(objects):
        for s in range(1, struct.unpack_from("<H", d, 2)[0] + 1):
            name = objedit.section_name(d, s)
            if name.startswith((IN_TABLE, ".CRT$XC")):
                for _at, j, _how in objedit.relocations(d, s):
                    to = means(i, j) or (i, j)
                    turn[program.path[to[0]], syms[to[0]][to[1]][0]] = k, name
                    k += 1
    table = sum(name.startswith(IN_TABLE) for _k, name in turn.values())
    if table != sum(image.dword(a) != 0 for a in STARTUP):
        wrong.append("c2's own table has %d start-up functions, the original's %d" % (table, sum(image.dword(a) != 0 for a in STARTUP)))
    placed = {}
    for a in STARTUP:
        va = image.dword(a)
        if va not in marks:
            continue
        path = marks[va][2]
        obj = build.build(path, ltcg=False)
        try:
            c = check.pick(image, obj, image.by_va[va]) or plain.start_up(image, obj, va)
        except ValueError:
            c = None
        at = turn.get((path, c.name)) if c else None
        if not at:
            wrong.append("0x%08x, a start-up function, is not in the link (%s)" % (va, path))
        elif not at[1].startswith(IN_TABLE):
            wrong.append("0x%08x, the start-up function of %s, is not in c2's own table: %s has to include startup_table.h" % (
                va, c.name.replace("??__E", ""), path))
        else:
            placed[va] = at[0]
    for reader, writer, a in dependencies(image, list(placed)):
        if placed[writer] > placed[reader]:
            wrong.append("0x%08x reads 0x%08x, which 0x%08x sets later: change their order (%s, %s)" % (
                reader, a, writer, marks[reader][2], marks[writer][2]))

    for x in wrong:
        print("  " + x)
    print("%d variables and tables, %d start-up functions; %d things do not fit; %d finished functions also have a copy in use" % (
        len(found), len(placed), len(wrong), len(stand_in)))
    for a, places in sorted(stand_in.items()) if copies else ():
        print("  0x%08x %s:" % (a, marks[a][2]))
        for path, n in sorted(places):
            print("    %s %s" % (path, n[:120]))
    return not wrong


def dependencies(image, functions):
    """(reader, writer, address) for each start-up function that reads what another one sets."""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    reads, sets = [], {}
    for f in functions:
        for i in md.disasm(image.bytes(f, image.by_va[f].size), f):
            for k, o in enumerate(i.operands):
                if o.type == capstone.x86.X86_OP_MEM and not o.mem.base and not o.mem.index and o.mem.disp >= DATA:
                    if not k and i.mnemonic.startswith("mov"):
                        sets.setdefault(o.mem.disp, f)
                    else:
                        reads.append((f, o.mem.disp))
    return [(f, sets[a], a) for f, a in reads if sets.get(a, f) != f]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--try", dest="attempt", nargs="*", metavar="FILE", help="compile these with both and compare")
    ap.add_argument("--options", action="append", help="options for --try")
    ap.add_argument("--copies", action="store_true", help="list the copies of finished functions that are in use")
    ap.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) // 2))
    a = ap.parse_args()
    if a.attempt is not None:
        return not plain.attempt(a.attempt, a.options or plain.OPTIONS, a.jobs, os.path.join(NAMED, "c2.dll"))
    return not link(a.jobs, a.copies)


if __name__ == "__main__":
    sys.exit(main())
