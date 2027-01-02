"""Compile a source file with cl 17.00.61030 (under wine, or natively on Windows) and hand back its functions.

Every file is compiled with BASE. `// build:` lines at the top of the file add to it:

  // build: ltcg        compile with /GL and link the file by itself with /LTCG. c2.dll was built that way: the compiler
                        then sees callers and callees together, drops arguments nobody reads, and calls imported
                        functions directly. Names the file only declares are given empty stand-ins for the link.
  // build: /O2 ...     more compiler options, from the list in OPTIONS

Nothing that comes out is ever run. Objects go to work/obj, keyed by the contents of everything they depend on.
"""
import hashlib, os, posixpath, re, shutil, struct, subprocess, tempfile

import coff
from target import ROOT

WORK = os.path.join(ROOT, "work")
CL, LINK = (os.path.join(WORK, "vc11", "bin", x) for x in ("cl.exe", "link.exe"))
BASE = ["/nologo", "/c", "/O1", "/Oy-", "/Gy", "/Gr", "/GS-", "/MD", "/EHsc", "/arch:IA32", "/W1", "/wd4530",
        "/Isrc\\include", "/Iwork\\vc11\\include", "/X"]
OPTIONS = re.compile(r"/(O[12xdst]|Ob[012]|Oy-?|Oi-?|GS-?|GF-?|GR-?|EHsc|EHs-c-|arch:(IA32|SSE2?)|fp:(precise|strict|fast)|"
                     r"D[A-Za-z_]\w*(=\w*)?|T[CP]|G[rdz]|J|Zp(1|2|4|8|16)|Zc:wchar_t-?)")
TIMEOUT = 180


class BuildError(Exception):
    pass


NATIVE = os.name == "nt"      # on Windows the compiler runs as it is; elsewhere under wine


def env():
    return dict(os.environ, WINEPREFIX=os.path.join(WORK, "wineprefix"), WINEDEBUG="-all",
                WINEDLLOVERRIDES="mscoree,mshtml=")


def run(args, cwd=ROOT, timeout=TIMEOUT):
    # into a file, not a pipe: a helper process wine leaves behind keeps a pipe open for half a minute
    with tempfile.TemporaryFile() as log:
        try:
            r = subprocess.run(([] if NATIVE else ["wine"]) + args, cwd=cwd, env=None if NATIVE else env(),
                               stdin=subprocess.DEVNULL, stdout=log,
                               stderr=subprocess.STDOUT, timeout=timeout)
        except subprocess.TimeoutExpired:
            raise BuildError("no answer from %s within %d seconds" % (os.path.basename(args[0]), timeout))
        log.seek(0)
        return r.returncode, log.read().decode("latin1").replace("\r", "")


def settings(text):
    """(ltcg, options) from the `// build:` lines."""
    ltcg, opts = False, []
    for m in re.finditer(r"^//\s*build:\s*(.*)$", text, re.M):
        for w in m.group(1).split():
            if w == "ltcg":
                ltcg = True
            elif OPTIONS.fullmatch(w):
                opts.append(w)
            else:
                raise BuildError("`// build:` does not take %r (tools/lib/build.py lists what it takes)" % w)
    return ltcg, opts


INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">\n]+)[">]', re.M)
ANY_INCLUDE = re.compile(r"^[^\n]*(?:#|%:|\?\?=)[^\n]*\binclude\b[^\n]*$", re.M)
_tree, _names = {}, {}


def _sources(root):
    """{path in lower case: path} of everything under src/: the compiler does not tell cases apart."""
    if root not in _tree:
        tree = {}
        for d, _s, fs in os.walk(os.path.join(root, "src")):
            r = os.path.relpath(d, root).replace(os.sep, "/")
            for f in fs:
                if not f.endswith(".txt"):
                    tree[(r + "/" + f).lower()] = r + "/" + f
        _tree[root] = tree       # only now that it is whole: other threads read it (gate.py builds with several)
    return _tree[root]


def _shipped():
    """{name: path} of the compiler's own headers. src/include is searched before them, also for what they include."""
    if "" not in _names:
        d = os.path.join(WORK, "vc11", "include")
        _names[""] = {os.path.relpath(os.path.join(b, f), d).replace(os.sep, "/").lower(): os.path.join(b, f)
                      for b, _s, fs in os.walk(d) for f in fs}
    return _names[""]


def _included(root, path):
    """The names a file includes, or None when a line includes something this cannot read (a macro, say)."""
    k = (root, path)
    if k not in _names:
        raw = re.sub(r"\\\r?\n", "", open(os.path.join(root, path), encoding="utf-8", errors="replace").read())
        got = set()
        for text in (raw, re.sub(r"/\*.*?\*/", " ", raw, flags=re.S)):       # as written, and without comments
            got.update(m.group(1) for m in INCLUDE.finditer(text))
            text = re.sub(r"//[^\n]*", "", text)
            if any(not INCLUDE.match(m.group(0)) for m in ANY_INCLUDE.finditer(text)):
                got = None
                break
        _names[k] = got
    return _names[k]


def reach(path, root=ROOT):
    """Every place under src/ (lower case) where the compiler may look for what `path` includes, directly or through
    another header, whether a file stands there or not: a header that is added or removed there matters as well. None
    when that cannot be told: then it may be any header."""
    tree, shipped = _sources(root), _shipped()
    dirs, names, seen, todo, places = {"src/include"}, set(), set(), [path], set()
    while todo:
        for p in todo:
            seen.add(p.lower())
            if not os.path.isabs(p):
                dirs.add(posixpath.dirname(p).lower())
            got = _included(root, p)
            if got is None and os.path.isabs(p):         # a header of the compiler with a macro for a name: any of them
                got = set(shipped)
            if got is None:
                return None
            names |= {n.replace("\\", "/").lower() for n in got}
        places = {posixpath.normpath(d + "/" + n) for d in dirs for n in names}      # an over-estimate: every folder on the way
        todo = [f for f in [tree[q] for q in sorted(places) if q in tree] + [shipped[n] for n in sorted(names) if n in shipped]
                if f.lower() not in seen]
    return places


def headers_digest(path, root=ROOT):
    """Changes when something that `path` can include does."""
    tree, places = _sources(root), reach(path, root)
    if places is None:
        places = [q for q in tree if not q.endswith((".cpp", ".c"))]
    h = hashlib.sha256(open(__file__, "rb").read())
    for q in sorted(places):
        if q in tree:
            h.update(tree[q].encode()); h.update(open(os.path.join(root, tree[q]), "rb").read())
    return h.hexdigest()


def win(p):
    return p.replace("/", "\\")


def preprocess(path):
    """The file as the compiler sees it after macros and includes."""
    text = open(os.path.join(ROOT, path), encoding="utf-8", errors="replace").read()
    _l, opts = settings(text)
    rc, out = run([CL] + [o for o in BASE if o != "/c"] + opts + ["/E", win(path)])
    if rc:
        raise BuildError(out)
    return out


def build(path, ltcg=None, extra=()):
    """The compiled functions of src/... as an object with `.functions` {symbol: code}. Raises BuildError."""
    full = os.path.join(ROOT, path)
    text = open(full, encoding="utf-8", errors="replace").read()
    want, opts = settings(text)
    ltcg = want if ltcg is None else ltcg
    opts = opts + list(extra)
    key = hashlib.sha256("\0".join([path, text, headers_digest(path), repr(opts), repr(ltcg and STUBS)]).encode()).hexdigest()[:24]
    d = os.path.join(WORK, "obj", key)
    obj = os.path.join(d, "a.obj")
    if not os.path.exists(os.path.join(d, "ok")):
        # in a folder of its own: another process may be building the same file for another of its functions
        os.makedirs(os.path.join(WORK, "obj"), exist_ok=True)
        own = tempfile.mkdtemp(prefix=key + ".", dir=os.path.join(WORK, "obj"))
        try:
            rc, out = run([CL] + BASE + opts + (["/GL"] if ltcg else []) +
                          ["/Fowork\\obj\\%s\\a.obj" % os.path.basename(own), win(path)])
            if rc or not os.path.exists(os.path.join(own, "a.obj")):
                raise BuildError(out.strip() or "cl failed without a message")
            if ltcg:
                _link(own)
            open(os.path.join(own, "ok"), "w").close()
            try:
                os.rename(own, d)
            except OSError:                              # the other one was first: its result is the same
                if not os.path.exists(os.path.join(d, "ok")):
                    raise
        finally:
            shutil.rmtree(own, ignore_errors=True)
    if ltcg:
        import linked
        return linked.Image(os.path.join(d, "a.dll"), os.path.join(d, "a.map"))
    return coff.Object(obj)


STUBS = 6                            # part of the cache key: change it with what _stub() writes


ROOM = {"?Intrin_attrs@@3QBUtagINTR_INFO@@B": 0x12150}        # tables whose later entries are used by address, and their size


def _stub(path, names):
    """An object that defines each name as 16 bytes of its own, so that a link with missing pieces still says which
    name every reference meant. An array (`extern T name[]`) or a structure gets 4,096 bytes behind all the others, so that
    its later entries or members are not taken for the next name (ROOM: more). A thread-local variable `tls_1a0` stands at that offset
    of a section of its own: the code holds the offset from the start of the section, whatever other names the file has.
    So does tlsContext, the structure that all of them are members of."""
    threads = {n: int(m.group(1), 16) for n in names for m in [re.match(r"\?tls_([0-9a-f]{1,8})@@3", n)] if m}
    threads.update({n: 8 for n in names if n == "?tlsContext@@3UCContext@@A"})       # where the original has it
    plain = [n for n in names if n not in threads]
    large = [n for n in plain if re.match(r"\?\w+@@3(?:[PQ][AB]|[UV]\w)", n)]
    place = {n: 16 * i for i, n in enumerate(plain)}
    size = 16 * len(plain)
    for n in large:
        place[n], size = size, size + max(4096, -(-ROOM.get(n, 0) // 16) * 16)
    data = (b"\xc3" + b"\xcc" * 15) * (size // 16 or 1)
    strings, syms = b"", b""
    for n in names:
        syms += struct.pack("<IIIhHBB", 0, 4 + len(strings), threads.get(n, place.get(n)), 2 if n in threads else 1, 0x20, 2, 0)
        strings += n.encode("latin1") + b"\0"
    head = struct.pack("<HHIIIHH", 0x14C, 2, 0, 100 + len(data), len(names), 0, 0)
    sec = b".stub\0\0\0" + struct.pack("<IIIIIIHHI", 0, 0, len(data), 100, 0, 0, 0, 0, 0x60500020)
    sec += b".tstub\0\0" + struct.pack("<IIIIIIHHI", 0, 0, max(threads.values(), default=0) + 16, 0, 0, 0, 0, 0, 0xC0500080)
    with open(path, "wb") as f:
        f.write(head + sec + data + syms + struct.pack("<I", 4 + len(strings)) + strings)


def _link(d):
    names = []
    for _try in range(6):
        _stub(os.path.join(d, "stub.obj"), names or ["_nothing"])
        rc, out = run([LINK, "/nologo", "/LTCG", "/DLL", "/NOENTRY", "/NODEFAULTLIB", "/FORCE:MULTIPLE",
                       "/OPT:NOREF,NOICF", "/BASE:0x20000000", "/INCREMENTAL:NO", "/MAP:a.map", "/OUT:a.dll", "a.obj",
                       "stub.obj"], cwd=d)
        new = set(re.findall(r'unresolved external symbol (?:"[^"]*" \()?([^\s()]+)\)?', out)) - set(names)
        if not new:
            break
        names = sorted(set(names) | new)
    if not os.path.exists(os.path.join(d, "a.dll")) or not os.path.exists(os.path.join(d, "a.map")):
        raise BuildError("the link failed:\n" + out.strip())
