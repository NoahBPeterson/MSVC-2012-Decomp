"""The functions in an object file written by cl."""
import struct


class Symbol:
    __slots__ = ("name", "value", "section", "type", "cls", "va")


class Object:
    def __init__(self, path):
        d = self.d = open(path, "rb").read()
        machine, ns, _t, ps, nsym, oh, _c = struct.unpack_from("<HHIIIHH", d, 0)
        if machine != 0x14C:
            raise ValueError("%s: not an x86 object file" % path)
        st = ps + 18 * nsym

        def text(raw):
            if raw[:4] == b"\0\0\0\0":
                o = st + struct.unpack_from("<I", raw, 4)[0]
                return d[o:d.index(b"\0", o)].decode("latin1")
            return raw.rstrip(b"\0").decode("latin1")
        self.sections = [None]
        for i in range(ns):
            o = 20 + oh + 40 * i
            _vs, _va, n, ptr, rp, _lp, nr, _nl, ch = struct.unpack_from("<IIIIIIHHI", d, o + 8)
            first = 0
            if ch & 0x01000000 and nr == 0xFFFF:             # more than 65,535 relocations
                nr, first = struct.unpack_from("<I", d, rp)[0], 1
            rel = [struct.unpack_from("<IIH", d, rp + 10 * k) for k in range(first, nr)]
            self.sections.append((d[o:o + 8].rstrip(b"\0").decode("latin1"), d[ptr:ptr + n] if ptr else b"\0" * n, rel, ch))
        self.symbols, i = {}, 0
        while i < nsym:
            o = ps + 18 * i
            s = Symbol()
            s.name = text(d[o:o + 8])
            s.value, s.section, s.type, s.cls, aux = struct.unpack_from("<IhHBB", d, o + 8)
            self.symbols[i] = s
            i += 1 + aux
        self.functions = {}
        for s in self.symbols.values():
            if s.section > 0 and s.type == 0x20 and s.name not in self.functions:
                self.functions[s.name] = Code(self, s)


class Code:
    """One function: its bytes, and its relocations as {offset: (type, Symbol)}."""
    def __init__(self, obj, sym):
        self.obj, self.sym, self.name = obj, sym, sym.name
        _n, raw, rel, _c = obj.sections[sym.section]
        later = [s.value for s in obj.symbols.values() if s.section == sym.section and s.type == 0x20 and s.value > sym.value]
        end = min(later) if later else len(raw)
        self.bytes = raw[sym.value:end]
        if later:
            self.bytes = self.bytes.rstrip(b"\xcc\x90")
        self.rel = {o - sym.value: (t, obj.symbols[i]) for o, i, t in rel if sym.value <= o < end}
        # (section, its first byte, offset in self.bytes, length): the function, then its cold section (.text$zy:
        # the blocks a profile, or c2force's `layout` after a `/`, sends away), appended where the code jumps to it
        self.pieces = [(sym.section, sym.value, 0, len(self.bytes))]
        used = [s for _t, s in self.rel.values()]
        # a __try's filter and handler are reached through its scope table only
        used += [obj.symbols[k] for s in used if s.section > 0 and s.name.startswith("__sehtable$")
                 for _o, k, _t in obj.sections[s.section][2]]
        for i in sorted({s.section for s in used if s.section > 0 and s.section != sym.section
                         and obj.sections[s.section][0] == ".text$zy"}):
            _n, raw2, rel2, _c = obj.sections[i]
            base = len(self.bytes)
            self.rel.update({base + o: (t, obj.symbols[k]) for o, k, t in rel2})
            self.bytes += raw2
            self.pieces.append((i, 0, base, len(raw2)))
