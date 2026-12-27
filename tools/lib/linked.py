"""The functions in an image linked with /LTCG, presented like the ones in an object file (coff.Object), so the same
comparison works on both. Names come from the linker's map file; the image's relocations say where addresses are."""
import bisect, re, struct

import capstone

from coff import Symbol

MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)


class Image:
    def __init__(self, dll, mapfile):
        import pefile
        pe = pefile.PE(dll, fast_load=True)
        pe.parse_data_directories([pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_BASERELOC"]])
        self.base = pe.OPTIONAL_HEADER.ImageBase
        self.mem = pe.get_memory_mapped_image()
        self.rel = sorted(self.base + e.rva for b in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []) for e in b.entries if e.type == 3)
        self.sections, self._bounds = [None], []
        for i, s in enumerate(pe.sections, 1):
            lo = self.base + s.VirtualAddress
            n = max(s.Misc_VirtualSize, 1)
            self.sections.append((s.Name.rstrip(b"\0").decode(), self.mem[lo - self.base:lo - self.base + n], [], s.Characteristics))
            self._bounds.append((lo, lo + n, i))
        self.tls = next((lo for lo, _hi, i in self._bounds if self.sections[i][0] == ".tls"), None)
        self.names = {}
        text = open(mapfile, encoding="latin1").read()
        # where each part of a section starts (`0002:000000cf 00000044H .text$zy CODE`): cold code stands in parts of its
        # own, behind the last function of .text with nothing between them
        self.parts = sorted(self._bounds[int(n, 16) - 1][0] + int(o, 16) for n, o in re.findall(
            r"^ ([0-9a-f]{4}):([0-9a-f]{8}) [0-9a-f]{8}H \S+ +\S+", text, re.M) if 0 < int(n, 16) <= len(self._bounds))
        self.part_end = {self._bounds[int(n, 16) - 1][0] + int(o, 16): self._bounds[int(n, 16) - 1][0] + int(o, 16) + int(k, 16)
                         for n, o, k in re.findall(r"^ ([0-9a-f]{4}):([0-9a-f]{8}) ([0-9a-f]{8})H \S+ +\S+", text, re.M)
                         if 0 < int(n, 16) <= len(self._bounds)}
        # Only they can hold the cold piece of a function: bytes of a jump table read as code give addresses elsewhere.
        self.cold_parts = [(self._bounds[int(n, 16) - 1][0] + int(o, 16), self._bounds[int(n, 16) - 1][0] + int(o, 16) + int(k, 16))
                           for n, o, k in re.findall(r"^ ([0-9a-f]{4}):([0-9a-f]{8}) ([0-9a-f]{8})H \.text\$zy ", text, re.M)]
        for m in re.finditer(r"^ [0-9a-f]{4}:[0-9a-f]{8} {7}(\S+) +([0-9a-f]{8}) (f?)", text, re.M):
            va = int(m.group(2), 16)
            if m.group(1).startswith("$LN"):              # a jump table's label: the table belongs to its function
                continue
            if va >= self.base + 0x1000:
                self.names.setdefault(va, (m.group(1), m.group(3) == "f"))
        self.starts = sorted(self.names)
        self.symbols = {}
        for i, va in enumerate(self.starts):
            lo, _hi, sec = self._where(va) or (va, 0, 0)
            s = Symbol()
            s.name, fn = self.names[va]
            s.value, s.section, s.type, s.cls = va - lo, sec, 0x20 if fn else 0, 2
            s.va = va
            self.symbols[va] = s
        for lo, _hi, i in self._bounds:
            rel = []
            for r in self.rel[bisect.bisect_left(self.rel, lo):bisect.bisect_left(self.rel, _hi)]:
                if not self.sections[i][3] & 0x20:
                    t = struct.unpack_from("<I", self.mem, r - self.base)[0]
                    s, add = self._symbol(t)
                    rel.append((r - lo, t, 6))
                    self.symbols.setdefault(t, s if add == 0 else self._plain(t))
            n, raw, _r, ch = self.sections[i]
            raw = bytearray(raw)
            for o, _t, _k in rel:
                raw[o:o + 4] = b"\0" * 4
            self.sections[i] = (n, bytes(raw), rel, ch)
        self.functions = {}
        for va in self.starts:
            name, fn = self.names[va]
            w = self._where(va)
            if fn and w and self.sections[w[2]][0] not in (".stub",) and name not in self.functions:
                self.functions[name] = Code(self, va)

    def _where(self, va):
        return next((b for b in self._bounds if b[0] <= va < b[1]), None)

    def _plain(self, va):
        lo, _hi, sec = self._where(va) or (va, 0, 0)
        s = Symbol()
        s.name, s.value, s.section, s.type, s.cls = "g_%08x_here" % va, va - lo, sec, 0, 3
        s.va = va
        return s

    def following(self, va):
        """(name, distance) of the variables with a public name that come within 16 KB after an address. The map calls what the
        file only declares a function, whatever it is; the decorated name tells: `@@3` is a global, `@@2` a static member."""
        for i in range(bisect.bisect_right(self.starts, va), len(self.starts)):
            d = self.starts[i] - va
            if d > 0x4000:
                return
            name = self.names[self.starts[i]][0]
            if re.match(r"\?[^?].*@@[23]", name):
                yield name, d

    def _symbol(self, va):
        """(symbol, offset) an address belongs to."""
        i = bisect.bisect_right(self.starts, va) - 1
        w = self._where(va)
        if w and i >= 0 and self.starts[i] >= w[0]:
            return self.symbols.get(self.starts[i]) or self._plain(va), va - self.starts[i]
        return self._plain(va), 0


class Code:
    trimmed = True                       # int3 at the end was cut off: it could be padding or the function's own

    def __init__(self, im, va):
        self.obj, self.va, self.sym = im, va, im.symbols[va]
        self.name = self.sym.name
        self._bytes = None

    def _has_address(self, i):
        """Whether an absolute address (a base relocation) overlaps this instruction. A relative call or jump has none: what
        looks like one there is an entry of a jump table that was disassembled along with the code."""
        rel = self.obj.rel
        k = bisect.bisect_left(rel, i.address - 3)
        return k < len(rel) and rel[k] < i.address + i.size

    def _load(self):
        im, va = self.obj, self.va
        i = bisect.bisect_right(im.starts, va)
        end = im.starts[i] if i < len(im.starts) else va
        w = im._where(va)
        if end <= va or end > w[1]:
            end = w[1]
        i = bisect.bisect_right(im.parts, va)
        if i < len(im.parts):
            end = min(end, im.parts[i])
        full = im.mem[va - im.base:end - im.base]
        raw = full.rstrip(b"\xcc")
        if len(raw) < len(full) and raw and (raw[-1] == 0xEB or 0x70 <= raw[-1] <= 0x7F) and \
                sum(i.size for i in MD.disasm(bytes(raw), va)) == len(raw) - 1:
            raw = full[:len(raw) + 1]                # `eb cc` at the end: a jump back by 0x34, not padding
        b, rel = bytearray(raw), {}
        insns = list(MD.disasm(bytes(raw), va))
        # `movzx eax, byte [eax + table - 0x50d]; jmp [eax*4 + jumps]`, a switch whose lowest case is 0x50d: the byte table
        # is the function's own, but the address lies in front of the function. Count it from the function's start.
        biased = set()
        for i, j in zip(insns, insns[1:]):
            m = re.fullmatch(r"dword ptr \[\w+\*4 \+ (0x[0-9a-f]+)\]", j.op_str) if j.mnemonic == "jmp" else None
            if m and va <= int(m.group(1), 16) < va + len(raw) and i.mnemonic == "movzx" and \
                    re.search(r"byte ptr \[\w+ \+ 0x[0-9a-f]+\]$", i.op_str):
                biased.add(i.address + i.size - 4 - va)
        for r in im.rel[bisect.bisect_left(im.rel, va):bisect.bisect_left(im.rel, va + len(raw))]:
            o = r - va
            t = struct.unpack_from("<I", raw, o)[0]
            if va <= t < va + len(raw) or o in biased:
                s, add = self.sym, t - va
            else:
                s, add = im._symbol(t)
            rel[o] = (6, s)
            struct.pack_into("<i", b, o, add)
        for i in MD.disasm(bytes(raw), va):
            if i.size == 5 and i.bytes[0] in (0xE8, 0xE9) and not self._has_address(i):
                t = int(i.op_str, 16)
                o = i.address + 1 - va
                if t == va:
                    rel[o] = (20, self.sym); struct.pack_into("<i", b, o, 0)
                elif not va <= t < va + len(raw):
                    s, add = im._symbol(t)
                    rel[o] = (20, s); struct.pack_into("<i", b, o, add)
        main = len(b)
        lo, hi = self._cold(raw)
        self.pieces = [(w[2], va - w[0], 0, main)]
        if lo:
            craw = im.mem[lo - im.base:hi - im.base]
            b += craw
            self.pieces.append((w[2], lo - w[0], main, hi - lo))
            for r in im.rel[bisect.bisect_left(im.rel, lo):bisect.bisect_left(im.rel, hi)]:
                t = struct.unpack_from("<I", craw, r - lo)[0]
                s, add = (self.sym, main + t - lo) if lo <= t < hi else im._symbol(t)      # its own jump table
                rel[main + r - lo] = (6, s)
                struct.pack_into("<i", b, main + r - lo, add)
            # a case of the main piece's own jump table that stands in the cold piece: an offset of this function, too
            for r in im.rel[bisect.bisect_left(im.rel, va):bisect.bisect_left(im.rel, va + main)]:
                t = struct.unpack_from("<I", raw, r - va)[0]
                if lo <= t < hi:
                    rel[r - va] = (6, self.sym)
                    struct.pack_into("<i", b, r - va, main + t - lo)
        # jumps and calls between the two pieces, and from the cold piece out: references to this function's offsets
        # (the cold piece counted after the main one), or to the symbol they reach, as in an object file
        for base, at, code in ((0, va, bytes(raw)), (main, lo, bytes(b[main:])) if lo else (0, 0, b"")):
            for i in MD.disasm(code, at):
                if i.size < 5 or not (i.bytes[0] in (0xE8, 0xE9) or (i.bytes[0] == 0x0F and 0x80 <= i.bytes[1] <= 0x8F)) \
                        or self._has_address(i):
                    continue
                t, o = int(i.op_str, 16), base + i.address + i.size - 4 - at
                if base == 0 and va <= t < va + main:
                    continue                                 # inside the main piece: a plain displacement
                if va <= t < va + main or (lo and lo <= t < hi):
                    rel[o] = (20, self.sym)
                    struct.pack_into("<i", b, o, t - va if t < va + main else main + t - lo)
                elif base:
                    s, add = im._symbol(t)
                    rel[o] = (20, s); struct.pack_into("<i", b, o, add)
        self._bytes, self._rel = bytes(b), rel

    def _cold(self, raw, data=()):
        """(first, end) of this function's cold piece: code its jumps reach, or its scope table names, that starts no
        function of the map, read from there until no path goes on (a jump back, a ret, a call that does not return). (0, 0) without one."""
        im, va = self.obj, self.va
        todo, limits, last = [], {}, 0       # limits: the last `cmp reg, N` before the jump to a cold place
        for i in MD.disasm(raw, va):
            if i.mnemonic == "cmp" and re.fullmatch(r"e\w\w, (0x[0-9a-f]+|\d+)", i.op_str):
                last = int(i.op_str.split()[1], 0)
            if i.size >= 5 and (i.bytes[0] == 0xE9 or (i.bytes[0] == 0x0F and 0x80 <= i.bytes[1] <= 0x8F)) and \
                    not self._has_address(i):
                t = int(i.op_str, 16)
                if not va <= t < va + len(raw) and t not in im.names:
                    todo.append(t)
                    limits[t] = last
        for r in im.rel[bisect.bisect_left(im.rel, va):bisect.bisect_left(im.rel, va + len(raw))]:
            table = struct.unpack_from("<I", raw, r - va)[0]
            if table not in im.names and not va <= table < va + len(raw) and im._where(table) and im._where(table)[0] == im._where(va)[0]:
                todo.append(table)               # an entry of the main piece's jump table: a case that is only reached through it
                limits[table] = None             # no `cmp` stands before it: how far a table there goes is not known
                continue
            if im.names.get(table, ("",))[0].startswith("__sehtable$"):       # a __try: its filters and handlers
                i = bisect.bisect_right(im.starts, table)
                end = im.starts[i] if i < len(im.starts) else table + 28      # no next name: the first record only
                for x in im.rel[bisect.bisect_left(im.rel, table):bisect.bisect_left(im.rel, end)]:
                    t = struct.unpack_from("<I", im.mem, x - im.base)[0]
                    if not va <= t < va + len(raw) and t not in im.names:
                        todo.append(t)
        todo = [t for t in todo if any(p <= t < q for p, q in im.cold_parts)]
        if not todo:
            return 0, 0
        seen, lo, hi, tables, ends = set(), min(todo), min(todo), [], {}
        limit, numbers = 0, []               # the last `cmp reg, N`; the tables of case numbers (N + 1 bytes)
        while todo:
            a = todo.pop()
            if not any(p <= a < q for p, q in im.cold_parts):
                continue
            limit = limits.get(a, limit)
            while a not in seen and im._where(a) and not any(p <= a < q for p, q in data):
                seen.add(a)
                i = next(MD.disasm(im.mem[a - im.base:a - im.base + 16], a, 1), None)
                if not i:
                    break
                lo, hi = min(lo, a), max(hi, a + i.size)
                ends[a] = a + i.size
                if i.mnemonic == "cmp" and re.fullmatch(r"e\w\w, (0x[0-9a-f]+|\d+)", i.op_str):
                    limit = int(i.op_str.split()[1], 0)
                if i.mnemonic == "movzx" and "byte ptr" in i.op_str:
                    k = bisect.bisect_left(im.rel, a)                 # the case numbers in front of a jump table
                    if k < len(im.rel) and im.rel[k] < a + i.size:
                        numbers.append((struct.unpack_from("<I", im.mem, im.rel[k] - im.base)[0], (limit or 0) + 1))
                if i.mnemonic == "ret" or i.mnemonic == "int3":
                    break
                if i.mnemonic == "jmp" or i.mnemonic.startswith("j"):
                    try:
                        t = int(i.op_str, 16)
                    except ValueError:
                        k = bisect.bisect_left(im.rel, a)             # jmp [reg*4+table]: the table is a part of the piece
                        if k < len(im.rel) and im.rel[k] < a + i.size:
                            t = struct.unpack_from("<I", im.mem, im.rel[k] - im.base)[0]
                            k = bisect.bisect_left(im.rel, t)
                            # an entry that cannot be reached (__assume) is 0 and has no relocation; several in a row
                            # belong to the table as far as the `cmp reg, N` in front of the jump lets the index go; without
                            # such a cmp, up to an address that leads into the function and not to a name
                            first = t
                            while im._where(t) == im._where(a) and k < len(im.rel) and (
                                    im.rel[k] - t in (0, 4) or ((im.rel[k] - t) % 4 == 0
                                                                and not any(im.mem[t - im.base:im.rel[k] - im.base])
                                                                and (im.rel[k] - first <= 4 * limit if limit is not None else
                                                                     struct.unpack_from("<I", im.mem, im.rel[k] - im.base)[0]
                                                                     not in im.names))):
                                if im.rel[k] == t:
                                    x = struct.unpack_from("<I", im.mem, t - im.base)[0]
                                    if im._where(x) != im._where(a) and not va <= x < va + len(raw):
                                        break                         # no target in the code: the table has ended
                                    todo.append(x)
                                    k += 1
                                t += 4
                                hi = max(hi, t)
                            tables.append((first, t))
                            todo = [x for x in todo if not va <= x < va + len(raw)]
                        break
                    if not va <= t < va + len(raw) and t not in im.names:
                        todo.append(t)
                    if i.mnemonic == "jmp":
                        break
                if i.mnemonic == "call" and i.op_str.startswith("0x") and int(i.op_str, 16) in im.names and \
                        im.mem[a + i.size - im.base] == 0xCC:
                    # the int3 is c2's own, not padding, when the map counts it in this part of the section
                    k = bisect.bisect_right(im.parts, a) - 1
                    if k >= 0 and a + i.size < im.part_end.get(im.parts[k], 0):
                        hi = max(hi, a + i.size + 1)
                    break
                a += i.size
        # Behind a call that does not return the walk may have read on into a table, and from there into the next function's
        # code. The tables are known now: once more, and stop where one starts.
        found = tables + [(first, first + n) for first, n in numbers]
        if not data and any(p <= a < q for a in seen for p, q in found):
            return self._cold(raw, found)
        if tables and hi == max(ends.values()):       # code before a table was read on into it (a nop behind a call that does not return)
            hi = max([e for a, e in ends.items() if not any(p <= a < q for p, q in tables)] + [q for _, q in tables])
        for first, n in sorted(numbers):
            if first == hi:                                    # it stands right behind its jump table
                hi += n
        return lo, hi

    @property
    def bytes(self):
        if self._bytes is None:
            self._load()
        return self._bytes

    @property
    def rel(self):
        if self._bytes is None:
            self._load()
        return self._rel
