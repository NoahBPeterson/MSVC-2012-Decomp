"""The program being decompiled: work/target/c2.dll and the tables in data/ that describe it."""
import bisect, csv, os, re, struct

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
DLL = os.path.join(ROOT, "work", "target", "c2.dll")
FUNCTIONS = os.path.join(ROOT, "data", "functions.csv")
GLOBALS = os.path.join(ROOT, "data", "globals.csv")
GUARDS = os.path.join(ROOT, "data", "guards.csv")
BASE, TLS_START = 0x10000000, 0x10400000
STARTUP = [(0x10001008, 0x1000101c), (0x1001b580, 0x1001c858)]     # addresses of the initialisers of global variables


class Function:
    __slots__ = ("va", "size", "cold", "trained", "object", "names", "older")

    def __init__(self, r):
        self.va, self.size = int(r["va"], 16), int(r["size"])
        self.cold = [(int(a, 16), int(n)) for a, n in (c.split(":") for c in r["cold"].split())]
        self.trained = r["trained"] == "y"
        self.object = r["object"]
        self.names = r["names"].split()
        self.older = r["older"].split()

    @property
    def name(self):
        return self.names[0] if self.names else "sub_%08x" % self.va

    @property
    def total(self):
        return self.size + sum(n for _a, n in self.cold)

    @property
    def library(self):
        """Compiled C++ library templates (std::vector and so on): the source is in the compiler's own headers."""
        return any("@std@@" in n or "@stdext@@" in n for n in self.names[:1])


def functions():
    with open(FUNCTIONS, newline="") as f:
        return [Function(r) for r in csv.DictReader(f)]


def base_name(n):
    """`?Foo@@YIHPAUtagFUNC@@@Z`, `@Foo@4`, `_Foo` -> `Foo`."""
    if n.startswith("?"):
        return n[1:].split("@")[0] if not n.startswith("??") else n
    return re.sub(r"@\d+$", "", n).lstrip("@_")


ADDRESS_NAME = re.compile(r"(?<![0-9A-Za-z])_?(sub|g|tls)_([0-9a-f]{1,8})(?![0-9A-Za-z_])")


def address_in_name(sym):
    """A name that states its address: sub_1005ee40 (a function without a public name), g_102e3000 (a global),
    tls_dccc (a thread-local variable, by its offset in the thread's block)."""
    m = ADDRESS_NAME.search(sym)
    if not m:
        return None
    v = int(m.group(2), 16)
    return TLS_START + v if m.group(1) == "tls" else v


GUARD = re.compile(r"\?\$S\d+@\?(?:\d|[A-P]+@)\?(\?.+)@4IA|\?\?_B\?(?:\d|[A-P]+@)\?(\?.+)@51")


def guarded(sym):
    """The function whose static variables a word of the compiler's stands for, `?$S1@?1??f@@YIHXZ@4IA` or, in an inline
    function, `??_B?1??f@@YIHXZ@51`: a bit for each variable that is set up already."""
    m = GUARD.fullmatch(sym)
    return m and (m[1] or m[2])


class Image:
    def __init__(self, path=DLL):
        import pefile
        if not os.path.isfile(path):
            raise SystemExit("work/target/c2.dll is missing: run `python3 tools/setup.py` first")
        pe = pefile.PE(path, fast_load=True)
        pe.parse_data_directories([pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]])
        self.mem = pe.get_memory_mapped_image()
        self.rel = {BASE + e.rva for b in pe.DIRECTORY_ENTRY_BASERELOC for e in b.entries if e.type == 3}
        self.sections = [(BASE + s.VirtualAddress, BASE + s.VirtualAddress + s.Misc_VirtualSize,
                          s.Name.rstrip(b"\0").decode()) for s in pe.sections]
        self._rs = sorted(self.rel)
        self.functions = functions()
        self.by_va = {f.va: f for f in self.functions}
        self.addr, self.names = {}, {}                   # name -> address, address -> names
        for f in self.functions:
            for n in f.names:
                self.addr[n] = f.va
                self.names.setdefault(f.va, []).append(n)
        with open(GLOBALS, newline="") as g:
            for r in csv.DictReader(g):
                va = int(r["va"], 16)
                self.addr[r["name"]] = va
                self.names.setdefault(va, []).append(r["name"])
        with open(GUARDS, newline="") as g:              # function -> the word that says which of its static variables are set up
            self.guards = {r["function"]: int(r["va"], 16) for r in csv.DictReader(g)}
        self.start_ups = {self.dword(a) for lo, hi in STARTUP for a in range(lo, hi, 4)}

    def bytes(self, va, n):
        return self.mem[va - BASE:va - BASE + n]

    def dword(self, va):
        return struct.unpack("<I", self.bytes(va, 4))[0]

    def relocs(self, va, n):
        """Addresses in [va, va+n) where a relocated address starts."""
        i = bisect.bisect_left(self._rs, va)
        out = []
        while i < len(self._rs) and self._rs[i] < va + n:
            out.append(self._rs[i]); i += 1
        return out

    def find(self, what):
        """A function by address (0x1018b490), full name, or plain name (an error when several share it)."""
        if re.fullmatch(r"(0x)?[0-9a-fA-F]{8}", what):
            f = self.by_va.get(int(what, 16))
            if not f:
                raise SystemExit("no function starts at %s" % what)
            return f
        if what in self.addr and self.addr[what] in self.by_va:
            return self.by_va[self.addr[what]]
        hit = {f.va: f for f in self.functions for n in f.names if base_name(n) == what}
        if len(hit) == 1:
            return next(iter(hit.values()))
        raise SystemExit("%s: %s" % (what, "no such function" if not hit else
                                     "several functions: " + ", ".join("0x%08x" % v for v in sorted(hit)[:12])))
