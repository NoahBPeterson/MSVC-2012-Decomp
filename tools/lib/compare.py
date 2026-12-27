"""Compare one compiled function with the original.

exact(...)   every byte is the same, and every address, call and thread-local offset points at the same thing.
layout(...)  the two are the same program up to where the blocks stand: walking both from the entry, every
             instruction met is byte for byte the same (registers, stack slots, constants, order, and what it refers
             to), and every branch leads to the same place on both sides. Only these may differ: the order of the
             blocks, jumps between them, which way round a condition is written to suit that order, the short or long
             form of a branch, whether two identical block ends share one copy, and the padding that aligns a loop.

Names. An object file refers to things by name; the original only has addresses. A reference is right when the name is
known to live at the address the original uses (data/functions.csv, data/globals.csv, or a name that states the address
itself, such as sub_1005ee40, g_102e3010, tls_dccc). Strings, constants and local data without a public name are
compared by contents. A name nobody can place is an error, not a guess. Two kinds of names are the compiler's own: the
word that says which static variables of a function are set up (data/guards.csv has their addresses), and the function
that destroys a global object at the end, which is compared like any other.
"""
import re, struct
from functools import lru_cache

import capstone

from target import TLS_START, address_in_name, guarded

MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
DIR32, SECREL, REL32, SECTION = 6, 11, 20, 10
INVERSE = {0x70 + i: 0x70 + (i ^ 1) for i in range(16)}
NOPS = (b"\x90", b"\x8b\xff", b"\x8d\x49\x00", b"\x8d\x64\x24\x00", b"\x8d\x9b\x00\x00\x00\x00", b"\x8d\xa4\x24\x00\x00\x00\x00")


HEX = str.maketrans("ABCDEFGHIJKLMNOP", "0123456789abcdef")         # the digits of numbers in decorated names


def string_size(name):
    """How many bytes a string constant has: its name says so. None for anything else."""
    m = re.match(r"\?\?_C@_[01](?:(\d)|([A-P]+)@)", name)
    return None if not m else int(m[1]) + 1 if m[1] else int(m[2].translate(HEX), 16)


class Names:
    """Decides whether what the object refers to is what the original has at an address."""
    def __init__(self, image, own=None):
        self.im, self.own, self.notes = image, own or {}, []
        self.label = None         # says whether a label of the function compared is the original's address: set by exact, layout

    def where(self, name):
        a = address_in_name(name)
        if a is None:
            a = self.own.get(name)
        if a is None:
            a = self.im.addr.get(name)
        if a is None:
            a = self.im.guards.get(guarded(name))
        return a

    def check(self, obj, sym, addend, target, depth=0):
        """None when the reference is right, else what is wrong with it."""
        wrong = self.reference(obj, sym, addend, target, depth)
        return None if wrong and not depth and self.in_front(obj, sym, addend, target) else wrong

    def in_front(self, obj, sym, addend, target):
        """`table[opcode - 1357]` uses an address in front of the table. An object file says which table is meant; a linked file
        has the address alone, and what happens to stand there is something else. It is right when a table with a public name
        comes after it, as far away as in the original."""
        va = getattr(sym, "va", None)
        if va is None or target in self.im.by_va or addend < 16 and not sym.name.endswith("_here"):
            return False       # an object file; a call; or 16 bytes from a name on, the room it has in the linked file: that is meant
        return any(self.where(name) == target + d for name, d in obj.following(va + addend))

    def reference(self, obj, sym, addend, target, depth):
        im = self.im
        known = self.where(sym.name)
        if known is not None:
            if known + addend == target:
                return None
            if addend == 0 and sym.name in im.names.get(target, ()):
                return None
            return "refers to %s, the original to %s" % (self.say(sym.name, addend), self.at(target))
        if sym.section > 0:
            name, raw, rel, flags = obj.sections[sym.section]
            if sym.name.startswith("??__F") and addend == 0 and not depth and self.at_exit(obj, sym, target):
                return None
            if flags & 0x20:
                own = self.label(sym, addend, target) if depth and self.label else None
                if own is not None:              # a scope table names the filter and handler inside its function
                    return own or None
                return "%s is a function of yours that has no counterpart: the original calls %s" % (sym.name, self.at(target))
            start = sym.value
            # contents: up to the next symbol of the same section
            ends = [s.value for s in obj.symbols.values() if s.section == sym.section and s.value > start and s.cls in (2, 3, 6)]
            n = (min(ends) if ends else len(raw)) - start
            if sym.name.startswith("__sehtable$") and n > 16:
                n -= (n - 16) % 12                   # four numbers and records of three; what is left over is padding
            n = min(n, string_size(sym.name) or n)   # a linked file has padding behind it
            if addend < 0 or addend > n:
                return "offset %d lies outside %s" % (addend, sym.name)
            lo = target - addend
            if name.startswith((".bss", ".tls")) or flags & 0x80:
                return "%s has no contents to compare: name it by its address, g_%08x" % (sym.name, lo)
            here = {o - start: (t, obj.symbols[i]) for o, i, t in rel if start <= o < start + n}
            if flags & 0x80000000 and not here:
                return "%s can be written to, so its contents prove nothing: name it by its address, g_%08x" % (sym.name, lo)
            mine, theirs = bytearray(raw[start:start + n]), bytearray(im.bytes(lo, n))
            for o, (t, s) in here.items():
                if t != DIR32 or lo + o not in im.rel:
                    return "the contents of %s differ" % sym.name
                a = struct.unpack_from("<i", mine, o)[0]
                if depth > 3:
                    return "%s: data nested too deeply to compare" % sym.name
                e = self.check(obj, s, a, im.dword(lo + o), depth + 1)
                if e:
                    return "in %s: %s" % (sym.name, e)
                mine[o:o + 4] = theirs[o:o + 4] = b"\0" * 4
            if mine != theirs or any(lo + i in im.rel for i in range(n) if i not in here):
                return "the contents of %s differ from what the original has at %08x" % (sym.name, lo)
            return None
        return "nobody knows where %s is (the original uses %s): use the public name, or a name with the address" % (
            sym.name, self.at(target))

    def at_exit(self, obj, sym, target):
        """`dynamic atexit destructor for 'x'`, which the start-up function of x registers: it has no public name. It is right
        when the original registers a function without a name that is the same as ours."""
        f, code = self.im.by_va.get(target), obj.functions.get(sym.name)
        return bool(f and code and not f.names and not exact(self.im, f, code))

    def say(self, name, addend):
        return name + ("%+d" % addend if addend else "")

    def at(self, va):
        n = self.im.names.get(va)
        if n:
            return n[0]
        f = self.im.by_va.get(va)
        return f.name if f else ("tls_%x" % (va - TLS_START) if 0 <= va - TLS_START < 0x129B9 else "g_%08x" % va)


class Mine:
    """The compiled side."""
    def __init__(self, code, names):
        self.c, self.b, self.names = code, code.bytes, names
        self.start, self.same = 0, code.sym

    def inside(self, a):
        return 0 <= a < len(self.b)

    def insn(self, a):
        return _decode(self.b[a:a + 16], a)

    def rels(self, a, n):
        return {o - a: self.c.rel[o] for o in range(a, a + n) if o in self.c.rel}

    def local(self, t, sym, addend):
        """Offset inside this function (its cold section counted after it) when the reference is to one of its own
        labels, else None."""
        if sym is self.same:                   # linked.py counts the cold piece after the main one, also in its jumps
            return addend if 0 <= addend < len(self.b) else None
        whole = [(self.same.section, self.same.value, 0, len(self.b))]
        for sec, first, base, n in getattr(self.c, "pieces", whole) if sym.section > 0 else ():
            off = base + sym.value - first + addend
            if sym.section == sec and base <= off < base + n:      # a linked build has both pieces in one section
                return off
        return None

    def label(self, t, sym, addend):
        """Offset of the function's own label that a reference is counted from, when its addend leads outside: the byte
        table of `switch (x)` with cases from 0x1504 on is addressed as table - 0x1504, with x as the index."""
        if sym is self.same or sym.section <= 0 or self.local(t, sym, addend) is not None:
            return None
        return self.local(t, sym, 0)


class Theirs:
    """The original: the function and its cold pieces."""
    def __init__(self, image, f):
        self.im, self.f = image, f
        self.spans = [(f.va, f.va + f.size)] + [(a, a + n) for a, n in f.cold]
        self.start = f.va

    def inside(self, a):
        return any(lo <= a < hi for lo, hi in self.spans)

    def insn(self, a):
        return _decode(self.im.bytes(a, 16), a)

    def rels(self, a, n):
        return {o: True for o in range(n) if a + o in self.im.rel}


@lru_cache(maxsize=200000)
def _decode(b, a):
    for i in MD.disasm(b, a, 1):
        return i.address, i.size, bytes(i.bytes), i.mnemonic, i.op_str
    return None


def _ref(m, names, o, off_ins_end, mine4, target4, t, sym):
    """Check one relocated dword at function offset o; target4 is the original's dword (address or displacement)."""
    a = struct.unpack("<i", mine4)[0]
    if t == SECREL:
        return names.check(m.c.obj, sym, a, TLS_START + struct.unpack("<I", target4)[0])
    return names.check(m.c.obj, sym, a, struct.unpack("<I", target4)[0])


def exact(image, f, code, own=None):
    """List of problems; empty when the function is byte-exact."""
    names = Names(image, own)
    m, b, o = Mine(code, names), code.bytes, bytearray(image.bytes(f.va, f.size))
    pieces = getattr(code, "pieces", [(0, 0, 0, len(b))])
    main = pieces[0][3]
    if getattr(code, "trimmed", False) and len(pieces) == 1 and 0 < f.size - len(b) < 16 and set(o[len(b):]) == {0xCC}:
        b += b"\xcc" * (f.size - len(b))     # the int3 after a call that never returns looks like padding in a linked image
        main = len(b)
    if main != f.size:
        return ["%d bytes, the original has %d" % (main, f.size)]
    if len(pieces) - 1 != len(f.cold):
        return ["%d cold piece(s), the original has %d (%d bytes)" % (len(pieces) - 1, len(f.cold), sum(n for _a, n in f.cold))]
    spans = [(0, f.va, f.size)]               # (offset in b, address in the original, length)
    for (_s, _v, base, n), (ca, cn) in zip(pieces[1:], f.cold):
        if n != cn:
            return ["a cold piece of %d bytes, the original's has %d" % (n, cn)]
        spans.append((base, ca, cn))
        o += image.bytes(ca, cn)

    def va(off):
        return next(a + off - s for s, a, n in spans if s <= off < s + n)

    def label(sym, addend, target):
        loc = m.local(DIR32, sym, addend)
        return None if loc is None else "" if va(loc) == target else "%s is at %08x, the original refers to %08x" % (sym.name, va(loc), target)
    names.label = label
    size = len(o)
    out, b = [], bytearray(b)
    theirs = {s + x - a for s, a, n in spans for x in image.relocs(a, n)}
    for off, (t, sym) in sorted(code.rel.items()):
        if off + 4 > size:
            continue
        e, t4 = None, bytes(o[off:off + 4])
        if t == REL32:
            target = (va(off) + 4 + struct.unpack("<i", t4)[0]) & 0xFFFFFFFF
            a = struct.unpack_from("<i", b, off)[0]
            loc = m.local(t, sym, a)
            e = (None if va(loc) == target else "jumps elsewhere") if loc is not None else names.check(code.obj, sym, a, target)
        elif t == SECREL:
            e = _ref(m, names, off, 0, bytes(b[off:off + 4]), t4, t, sym)
        elif t == DIR32:
            a, target = struct.unpack_from("<i", b, off)[0], struct.unpack("<I", t4)[0]
            loc = m.local(t, sym, a)
            if sym.section == -1 or sym.name == "__tls_array":       # an absolute symbol: fs:[2Ch]
                e = None if target == 0x2C + a else "refers to %s" % sym.name
            elif off not in theirs:
                e = "refers to %s where the original has a plain number" % sym.name
            elif loc is not None:
                e = None if va(loc) == target else "refers to another place in the function"
            elif m.label(t, sym, a) is not None:
                e = None if va(m.label(t, sym, a)) + a == target else "counts from another place in the function"
            else:
                e = names.check(code.obj, sym, a, target)
            theirs.discard(off)
        else:
            e = "relocation type %d is not handled" % t
        if e:
            out.append("+%x: %s" % (off, e))
        b[off:off + 4] = o[off:off + 4] = b"\0" * 4
    for off in sorted(theirs):
        out.append("+%x: the original has an address here (%s), the source a number" % (off, names.at(image.dword(va(off)))))
    if b != o:
        i = next(i for i in range(size) if b[i] != o[i])
        out.insert(0, "%d bytes differ, the first at +%x" % (sum(x != y for x, y in zip(b, o)), i))
        return out
    # a call the source resolves by itself (no relocation) must not be one that leaves the original function;
    # bytes that a relocation covers from their first one on are a jump table, not a call
    for s, a, n in spans:
        for i in MD.disasm(image.bytes(a, n), a):
            if i.bytes[0] in (0xE8, 0xE9) and i.size == 5 and not any(x <= int(i.op_str, 16) < x + k for _s, x, k in spans) \
                    and not any(x in code.rel for x in range(i.address - a + s - 3, i.address - a + s + 5)):
                out.append("+%x: a call without a name" % (i.address - a + s))
    return out


def _skip(side, a):
    """Past padding and jumps that stay inside the function."""
    seen = set()
    while side.inside(a) and a not in seen:
        seen.add(a)
        i = side.insn(a)
        if i is None:
            return a
        if i[2] in NOPS:
            a += i[1]
        elif i[2][0] in (0xE9, 0xEB) and not side.rels(a, i[1]) and side.inside(int(i[4], 16)):
            a = int(i[4], 16)
        elif i[2][0] == 0xE9 and isinstance(side, Mine) and 1 in side.rels(a, 5):
            t, sym = side.rels(a, 5)[1]
            loc = side.local(t, sym, struct.unpack("<i", i[2][1:5])[0])
            if loc is None:
                return a
            a = loc
        else:
            return a
    return a


def _jcc(b):
    if 0x70 <= b[0] <= 0x7F:
        return b[0]
    if b[0] == 0x0F and 0x80 <= b[1] <= 0x8F:
        return b[1] - 0x10
    return 0x100 | b[0] if b[0] in (0xE0, 0xE1, 0xE2, 0xE3) else None


def _table(side, a, own):
    """A jump table's targets inside the function, starting at address a; None for an empty entry (four zero bytes: a
    case that cannot occur)."""
    out, empty = [], 0
    while side.inside(a):
        mine = isinstance(side, Mine)
        if a not in (side.c.rel if mine else side.im.rel) and (side.b[a:a + 4] if mine else side.im.bytes(a, 4)) == bytes(4):
            empty += 1                         # it counts only when a target follows
            a += 4
            continue
        if mine:
            r = side.c.rel.get(a)
            if not r or r[0] != DIR32:
                break
            t = side.local(r[0], r[1], struct.unpack_from("<i", side.b, a)[0])
        else:
            if a not in side.im.rel:
                break
            t = side.im.dword(a)
        if t is None or not side.inside(t):
            break
        out += [None] * empty + [t]
        a, empty = a + 4, 0
    return out


def layout(image, f, code, own=None, limit=20000):
    """List of problems (the first one met); empty when the two differ only in where the blocks stand."""
    names = Names(image, own)
    m, t = Mine(code, names), Theirs(image, f)
    todo, done = [(m.start, t.start)], set()

    def label(sym, addend, target):
        loc = m.local(DIR32, sym, addend)
        if loc is None or not t.inside(target):
            return None
        todo.append((loc, target))          # what the table names is walked like any other code
        return ""
    names.label = label
    while todo:
        a, b = todo.pop()
        a, b = _skip(m, a), _skip(t, b)
        if (a, b) in done:
            continue
        done.add((a, b))
        if len(done) > limit:
            return ["too many block pairs"]
        here = "+%x / %08x: " % (a, b)
        if not m.inside(a) or not t.inside(b):
            return [here + "one side runs out of the function"]
        x, y = m.insn(a), t.insn(b)
        if x is None or y is None:
            return [here + "not an instruction"]
        xb, yb = x[2], y[2]
        cx, cy = _jcc(xb), _jcc(yb)
        if cx is not None or cy is not None:
            if cx is None or cy is None:
                return [here + "%s / %s" % (x[3] + " " + x[4], y[3] + " " + y[4])]
            tx = int(x[4], 16)
            if m.rels(a, x[1]):                # to its own cold section: a relocation to a label there
                (_o, (rt, rs)), = m.rels(a, x[1]).items()
                tx = m.local(rt, rs, struct.unpack("<i", xb[-4:])[0]) if rt == REL32 else None
            if tx is None or not t.inside(int(y[4], 16)):
                return [here + "a conditional jump out of the function"]
            fx, ty, fy = a + x[1], int(y[4], 16), b + y[1]
            if cx == cy:
                todo += [(tx, ty), (fx, fy)]
            elif INVERSE.get(cx) == cy:
                todo += [(tx, fy), (fx, ty)]
            else:
                return [here + "%s / %s" % (x[3], y[3])]
            continue
        if xb[0] == yb[0] == 0xE8 and not m.rels(a, x[1]):
            tx, ty = int(x[4], 16), int(y[4], 16)                  # the block of a __finally, called from the main path
            if 0 < tx < len(m.b) and t.inside(ty) and ty != f.va:
                todo += [(tx, ty), (a + x[1], b + y[1])]
                continue
        if len(xb) != len(yb):
            return [here + "%s %s / %s %s" % (x[3], x[4], y[3], y[4])]
        rx, ry = m.rels(a, x[1]), t.rels(b, y[1])
        bx, by = bytearray(xb), bytearray(yb)
        table = None
        for off, (kind, sym) in rx.items():
            mine, theirs = xb[off:off + 4], yb[off:off + 4]
            add = struct.unpack("<i", mine)[0]
            if kind == REL32:
                if xb[:off] != yb[:off]:
                    return [here + "%s / %s" % (x[3], y[3])]
                dest = (b + off + 4 + struct.unpack("<i", theirs)[0]) & 0xFFFFFFFF
                e = None if (m.local(kind, sym, add) == 0 and dest == f.va) else names.check(code.obj, sym, add, dest)
            elif kind == SECREL:
                e = _ref(m, names, off, 0, mine, theirs, kind, sym)
            elif kind == DIR32 and (sym.section == -1 or sym.name == "__tls_array"):
                e = None if struct.unpack("<I", theirs)[0] == 0x2C + add else "refers to %s" % sym.name
            elif kind == DIR32:
                if not ry.pop(off, None):
                    return [here + "refers to %s where the original has a plain number" % sym.name]
                dest, loc = struct.unpack("<I", theirs)[0], m.local(kind, sym, add)
                if loc is not None:
                    table, e = (loc, dest), None
                elif m.label(kind, sym, add) is not None and xb[:2] == b"\x0f\xb6":
                    table, e = (m.label(kind, sym, add), dest - add), None
                else:
                    e = names.check(code.obj, sym, add, dest)
            else:
                e = "relocation type %d is not handled" % kind
            if e:
                return [here + e]
            bx[off:off + 4] = by[off:off + 4] = b"\0" * 4
        if ry:
            return [here + "the original has an address here, the source a number"]
        if bx != by:
            return [here + "%s %s / %s %s" % (x[3], x[4], y[3], y[4])]
        if xb[0] == 0xE8 and not rx and int(y[4], 16) != f.va:
            return [here + "a call without a name"]
        if xb[0] == 0xE9 and not rx:
            return [here + "a jump out of the function"]
        if table:
            if xb[0] == 0xFF and (xb[1] & 0x38) == 0x20:           # jmp [reg*4+table]
                p, q = _table(m, table[0], code), _table(t, table[1], code)
                if not p or len(p) != len(q):
                    return [here + "the jump tables have %d and %d entries" % (len(p), len(q))]
                if [x is None for x in p] != [x is None for x in q]:
                    return [here + "the jump tables have their empty entries in other places"]
                todo += [(x, y) for x, y in zip(p, q) if x is not None]
                continue
            if xb[:2] == b"\x0f\xb6":                              # movzx reg, byte [reg+table]: the case numbers
                n = 0
                stop = min([o for o in m.c.rel if o >= table[0]] + [len(m.b)])
                n = stop - table[0]
                if n <= 0 or m.b[table[0]:stop].rstrip(b"\xcc\x90") != \
                        bytes(image.bytes(table[1], n))[:len(m.b[table[0]:stop].rstrip(b"\xcc\x90"))]:
                    return [here + "the case tables differ"]
            else:
                return [here + "an address inside the function"]
        if xb[0] in (0xC2, 0xC3, 0xCC) or xb[0] == 0xE9 or (xb[0] == 0xFF and (xb[1] & 0x38) == 0x20):
            continue
        na, nb = a + x[1], b + y[1]
        if xb[0] == 0xE8 or (xb[0] == 0xFF and (xb[1] & 0x38) == 0x10):     # a call that never returns ends a side
            ea = not m.inside(na) or m.b[na] == 0xCC
            eb = not t.inside(nb) or image.bytes(nb, 1) == b"\xcc"
            if ea and eb:
                continue
        todo.append((na, nb))
    return []
