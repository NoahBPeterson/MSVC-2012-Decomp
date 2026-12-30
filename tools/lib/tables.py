"""Tables and variables with contents: what a source file defines, compared with the original."""
import functools
import struct

import compare
import markers


def defined(image, objs, names=None):
    """What a build defines under a public name or a name with the address:
    {address: [name, bytes, [(offset, address there)], what is wrong or None]}. The bytes have the original's addresses in the
    places of addresses, each of which has been checked like those in code. With a table that is right come the strings and
    unnamed constants it points at."""
    names = names or compare.Names(image)
    out = {}

    def is_data(obj, s):
        section, _raw, _rel, flags = obj.sections[s.section]
        return not (s.cls == 6 or flags & 0xA0 or section.startswith((".debug", ".drectve", ".xdata", ".CRT")))    # code, zeros

    def one(obj, s, at, depth=0):
        _section, raw, rel, _flags = obj.sections[s.section]
        n = min([x.value for x in symbols if x.section == s.section and x.value > s.value] + [len(raw)]) - s.value
        used = max([o - s.value + 4 for o, _i, _t in rel if s.value <= o < s.value + n] + [1])
        n -= padding(image, raw[s.value:s.value + n], at, used) if s.value + n < len(raw) else 0
        data, refs, wrong, inner = bytearray(raw[s.value:s.value + n]), {}, None, []
        there = {r - at for r in image.relocs(at, n)}
        for o, i, _t in rel:
            if not s.value <= o < s.value + n:
                continue
            o -= s.value
            to, add, sym = image.dword(at + o), struct.unpack_from("<i", data, o)[0], obj.symbols[i]
            e = names.check(obj, sym, add, to) if o in there else "an address where the original has none"
            wrong = wrong or e and "at +0x%x: %s" % (o, e)
            data[o:o + 4] = struct.pack("<I", to)
            refs[o] = to
            if sym.section > 0 and names.where(sym.name) is None and is_data(obj, sym):
                inner.append((sym, to - add))
        old = bytes(image.bytes(at, n))
        for o in range(n):
            if not wrong and (data[o] != old[o] or o in there and o not in refs):
                wrong = "at +0x%x: other contents" % o
        out["%x" % at] = [s.name, bytes(data).hex(), sorted(refs.items()), wrong]
        for sym, to in inner if not wrong and depth < 4 else ():
            if "%x" % to not in out:
                one(obj, sym, to, depth + 1)
    for obj in objs if isinstance(objs, (list, tuple)) else [objs]:
        symbols = [s for s in obj.symbols.values() if s and s.section > 0 and s.cls in (2, 3, 6)]
        for s in symbols:
            if is_data(obj, s) and not s.name.startswith((".", "$", "__real@", "__xmm@", "??_C@", "__imp_")) and not s.name.endswith("$initializer$") \
                    and names.where(s.name) is not None:           # x$initializer$ is the pointer to x's start-up function, not x;
                # __imp_f stands in a file with a stand-in for an imported f, and the linker's import table has the real one
                one(obj, s, names.where(s.name))
    return out


def padding(image, ours, at, used):
    """How many zeros at the end of `ours` are the compiler's and not the table's: it aligns the next variable of the same file to 8
    bytes, and in the original another one can stand right behind. An object file does not say how long a variable is. A last
    entry that is missing is found all the same: goes_on() then sees that the original's table is longer. The first `used` bytes
    are certainly the table's: an address is zero in an object file."""
    n = len(ours)
    there = bytes(image.bytes(at, n))
    end = next((o for o in range(max(n - 7, used), n) if there[o] != ours[o] and not any(ours[o:])), n)
    return n - max(end & ~3, used) if end < n and not any(ours[end & ~3:]) else n - end


@functools.lru_cache(None)
def marked():
    """The addresses with a `data` marker: each is the beginning of a table, though no code may refer to it there."""
    return frozenset(markers.tables()[0])


def judge(image, found, va):
    """(length, what is wrong or None) of the table a `data` marker names."""
    x = found.get("%x" % va)
    if not x:
        return 0, "the file defines nothing with contents whose name says that it is at 0x%08x" % va
    n, end = len(x[1]) // 2, goes_on(image, va, len(x[1]) // 2)
    return n, x[3] or end and "it ends at +0x%x, and the original goes on up to +0x%x, the next place with a name or a reference to it" % (n, end) or None


def goes_on(image, va, n):
    """Where the next known place is, when the original has more than zeros between the end of the table and that."""
    known = {a for a in image.names if a >= va + n} | {t for t in map(image.dword, image.rel) if t >= va + n} | \
        {a for a in marked() if a >= va + n}
    end = min(known, default=va + n)
    return end - va if any(image.bytes(va + n, end - va - n)) else 0
