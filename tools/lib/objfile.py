"""Write what link.exe reads: object files, libraries of them, import libraries, and a version resource."""
import re, struct

CODE, RDATA, DATA, BSS = 0x60000020, 0x40000040, 0xC0000040, 0xC0000080
DIR32, DIR32NB, SECREL, REL32 = 6, 7, 11, 20
ALIGN = {1: 1, 2: 2, 4: 3, 8: 4, 16: 5, 32: 6, 64: 7}


class Object:
    """An x86 object file. Sections are numbered from 1; a symbol is asked for by name and made when it is new."""

    def __init__(self):
        self.sections, self.symbols, self.index, self.strings = [], [], {}, b""

    def section(self, name, data, flags, align=1, size=0):
        """size: for a section without contents (.bss)."""
        self.sections.append([name, bytearray(data), flags | ALIGN[align] << 20, [], size])
        return len(self.sections)

    def symbol(self, name, section=0, value=0, kind=0, cls=2):
        """The number of the symbol. Without a section it is one that another file defines."""
        if name in self.index:
            i = self.index[name]
            if section:
                self.symbols[i] = (name, value, section, kind, cls, b"")
            return i
        self.index[name] = len(self.symbols)
        self.symbols.append((name, value, section, kind, cls, b""))
        return self.index[name]

    def alias(self, name, other):
        """`name` is another name of `other`. link.exe looks `other` up only when it reads this file."""
        i = self.symbol(name)
        self.symbols[i] = (name, 0, 0, 0, 105, self.symbol(other))      # weak external, IMAGE_WEAK_EXTERN_SEARCH_ALIAS

    def reloc(self, section, offset, symbol, kind):
        self.sections[section - 1][3].append((offset, symbol, kind))

    def comdat(self, section, name):
        """Make the section one that link.exe drops when nothing uses it (/OPT:REF)."""
        s = self.sections[section - 1]
        s[2] |= 0x1000
        self.symbols.append((s[0], 0, section, 0, 3, struct.pack("<IHHIHB3x", len(s[1]), min(len(s[3]), 0xffff), 0, 0, 0, 2)))
        return self.symbol(name, section)

    def _name(self, name):
        name = name.encode("latin1")
        if len(name) <= 8:
            return name.ljust(8, b"\0"), None
        self.strings += name + b"\0"
        return None, 4 + len(self.strings) - len(name) - 1

    def bytes(self):
        number, n = [], 0
        for s in self.symbols:
            number.append(n)
            n += 1 if s[5] == b"" else 2
        pos, heads, body = 20 + 40 * len(self.sections), [], []
        for name, data, flags, rel, size in self.sections:
            short, at = self._name(name)
            raw = 0 if size else pos
            if not size:
                body.append(bytes(data))
                pos += len(data)
            count, where = len(rel), pos if rel else 0
            table = [struct.pack("<IIH", o, number[s], k) for o, s, k in rel]
            if count >= 0xffff:                                       # the real number stands in an entry of its own
                table.insert(0, struct.pack("<IIH", count + 1, 0, 0))
                flags, count = flags | 0x01000000, 0xffff
            body += table
            pos += 10 * len(table)
            heads.append((short or (b"/%d" % at).ljust(8, b"\0")) + struct.pack(
                "<IIIIIIHHI", 0, 0, size or len(data), raw, where, 0, count, 0, flags))
        syms = []
        for name, value, section, kind, cls, aux in self.symbols:
            short, at = self._name(name)
            if isinstance(aux, int):
                aux = struct.pack("<II10x", number[aux], 3)
            syms.append((short or struct.pack("<II", 0, at)) + struct.pack("<IhHBB", value, section, kind, cls, bool(aux)) + aux)
        return (struct.pack("<HHIIIHH", 0x14c, len(self.sections), 0, pos, n, 0, 0) + b"".join(heads) + b"".join(body) +
                b"".join(syms) + struct.pack("<I", 4 + len(self.strings)) + self.strings)


def library(members):
    """An archive. members: [(file name, contents, [names it defines])]"""
    def part(name, data):
        return (name.ljust(16).encode() + b"0".ljust(12) + b" " * 12 + b"0".ljust(8) + str(len(data)).ljust(10).encode() +
                b"`\n" + data + b"\n" * (len(data) & 1))

    def even(n):
        return n + (n & 1)
    long, at = b"", {}
    for name, _d, _s in members:
        if len(name) > 15 and name not in at:
            at[name] = len(long)
            long += name.encode() + b"\0"
    names = [(x.encode("latin1") + b"\0", i) for i, (_n, _d, syms) in enumerate(members) for x in syms]
    text = sum(len(x) for x, _i in names)
    pos = (8 + 60 + even(4 + 4 * len(names) + text) + 60 + even(8 + 4 * len(members) + 2 * len(names) + text) +
           (60 + even(len(long)) if long else 0))
    offsets = []
    for _n, data, _s in members:
        offsets.append(pos)
        pos += 60 + even(len(data))
    order = sorted(names)
    first = (struct.pack(">I", len(names)) + b"".join(struct.pack(">I", offsets[i]) for _x, i in names) +
             b"".join(x for x, _i in names))
    second = (struct.pack("<%dI" % (len(members) + 2), len(members), *offsets, len(order)) +
              b"".join(struct.pack("<H", i + 1) for _x, i in order) + b"".join(x for x, _i in order))
    return (b"!<arch>\n" + part("/", first) + part("/", second) + (part("//", long) if long else b"") +
            b"".join(part("/%d" % at[n] if n in at else n + "/", d) for n, d, _s in members))


def members(data):
    """(file name, offset of its contents, length) of every file in an archive."""
    pos, long = 8, b""
    while pos + 60 <= len(data):
        name, size = data[pos:pos + 16].decode("latin1").rstrip(), int(data[pos + 48:pos + 58])
        if name == "//":
            long = bytes(data[pos + 60:pos + 60 + size])
        elif name != "/":
            yield (long[int(name[1:]):].split(b"\0")[0].decode() if name[0] == "/" else name.rstrip("/")), pos + 60, size
        pos += 60 + size + (size & 1)


def realigned(data, want):
    """A copy of a library with other alignments. want: {(object file, section): alignment}"""
    data, left = bytearray(data), set(want)
    for name, at, _size in members(data):
        name = name.replace("\\", "/").split("/")[-1].lower()
        for obj, sec in want:
            if obj != name or data[at:at + 2] != b"\x4c\x01":
                continue
            for i in range(struct.unpack_from("<H", data, at + 2)[0]):
                h = at + 20 + 40 * i
                if data[h:h + 8].rstrip(b"\0").decode() == sec:
                    flags = struct.unpack_from("<I", data, h + 36)[0]
                    struct.pack_into("<I", data, h + 36, flags & ~0x00f00000 | ALIGN[want[obj, sec]] << 20)
                    left.discard((obj, sec))
    if left:
        raise ValueError("not in the library: %s" % sorted(left))
    return bytes(data)


def import_library(dll, functions):
    """functions: [(symbol, name the DLL exports, hint)]; an all-digit name is an ordinal."""
    stem, out = dll.rsplit(".", 1)[0], []
    o = Object()                                        # the DLL's entry in the import table
    a = o.section(".idata$2", bytes(20), DATA, 4)
    b = o.section(".idata$6", dll.encode() + b"\0" * (2 - len(dll) % 2), DATA, 2)
    o.symbol("__IMPORT_DESCRIPTOR_" + stem, a)
    o.symbol(".idata$2", a, cls=0x68)
    name, names, slots = o.symbol(".idata$6", b, cls=3), o.symbol(".idata$4", cls=0x68), o.symbol(".idata$5", cls=0x68)
    o.symbol("__NULL_IMPORT_DESCRIPTOR")
    o.symbol("\x7f" + stem + "_NULL_THUNK_DATA")
    for off, sym in ((12, name), (0, names), (16, slots)):
        o.reloc(a, off, sym, DIR32NB)
    out.append((dll, o.bytes(), ["__IMPORT_DESCRIPTOR_" + stem]))
    o = Object()                                        # the empty entry at the table's end
    o.symbol("__NULL_IMPORT_DESCRIPTOR", o.section(".idata$3", bytes(20), DATA, 4))
    out.append((dll, o.bytes(), ["__NULL_IMPORT_DESCRIPTOR"]))
    o = Object()                                        # the zero behind the DLL's names and slots
    a = o.section(".idata$5", bytes(4), DATA, 4)
    o.section(".idata$4", bytes(4), DATA, 4)
    o.symbol("\x7f" + stem + "_NULL_THUNK_DATA", a)
    out.append((dll, o.bytes(), ["\x7f" + stem + "_NULL_THUNK_DATA"]))
    for symbol, name, hint in functions:
        if name.isdigit():
            hint, kind = int(name), 0
        else:                                           # the name is the symbol, or that without its first character, or undecorated
            kind = 1 if name == symbol else 2 if name == symbol[1:] else 3
        text = symbol.encode("latin1") + b"\0" + dll.encode() + b"\0"
        out.append((dll, struct.pack("<HHHHIIHH", 0, 0xffff, 0, 0x14c, 0, len(text), hint, kind << 2) + text, ["__imp_" + symbol, symbol]))
    return library(out)


def compile_version(text):
    """The version resource that a VERSIONINFO statement of an .rc file describes, as rc.exe makes it."""
    text = re.sub(r"(?m)//.*$|^#.*$", "", text)
    tokens = re.findall(r'"((?:[^"]|"")*)"|(\w+)', text)
    tokens = [('"', s.replace('""', '"')) if not w else ("", w) for s, w in tokens]
    at = [w for _q, w in tokens].index("VERSIONINFO") + 1

    def node(key, value, text, children):
        """A length, the length of the value (in letters when it is text), whether it is text, a name, the value, what is below"""
        b = bytearray(struct.pack("<HHH", 0, len(value) // 2 if text else len(value), text) + (key + "\0").encode("utf-16le"))
        for part in [value] + children:
            if part:
                b += b"\0" * (-len(b) % 4) + part
        struct.pack_into("<H", b, 0, len(b))
        return bytes(b)

    def numbers():
        nonlocal at
        out = []
        while re.match(r"\d", tokens[at][1]) and not tokens[at][0]:
            out.append(int(tokens[at][1], 0))
            at += 1
        return out

    def block():
        nonlocal at
        if tokens[at] != ("", "BEGIN"):
            raise ValueError("BEGIN expected, not %s" % tokens[at][1])
        at, out = at + 1, []
        while tokens[at] != ("", "END"):
            word, name = tokens[at][1], tokens[at + 1][1]
            at += 2
            if word == "BLOCK":
                out.append(node(name, b"", 1, block()))
            elif word == "VALUE" and tokens[at][0]:
                out.append(node(name, (tokens[at][1] + "\0").encode("utf-16le"), 1, []))
                at += 1
            elif word == "VALUE":
                out.append(node(name, b"".join(struct.pack("<H", n) for n in numbers()), 0, []))
            else:
                raise ValueError("BLOCK or VALUE expected, not %s" % word)
        at += 1
        return out

    head = {}
    while tokens[at] != ("", "BEGIN"):
        word = tokens[at][1]
        at += 1
        head[word] = numbers()
    a, b, c, d = head["FILEVERSION"]
    e, f, g, h = head["PRODUCTVERSION"]
    fixed = struct.pack("<13I", 0xFEEF04BD, 0x10000, a << 16 | b, c << 16 | d, e << 16 | f, g << 16 | h, head["FILEFLAGSMASK"][0],
                        head["FILEFLAGS"][0], head["FILEOS"][0], head["FILETYPE"][0], head["FILESUBTYPE"][0], 0, 0)
    return node("VS_VERSION_INFO", fixed, 0, block())


def version_resource(data):
    """A .res file with one version resource (type 16, name 1, US English), as rc.exe writes it."""
    def head(size, kind, name, flags, language):
        return struct.pack("<IIHHHHIHHII", size, 32, 0xffff, kind, 0xffff, name, 0, flags, language, 0, 0)
    return head(0, 0, 0, 0, 0) + head(len(data), 16, 1, 0x30, 0x409) + data + bytes(-len(data) % 4)
