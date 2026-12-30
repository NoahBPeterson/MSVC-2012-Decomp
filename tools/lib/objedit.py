"""Change who sees what in an object file, without touching its code: tools/named.py uses it."""
import re, struct

FUNCTION = 0x20                      # the type of a symbol that is a function
PUBLIC, STATIC = 2, 3                # its storage class: for all files, for this one
# Names that say nothing about who owns a section: labels, and the pieces of a function with exceptions.
LABEL = re.compile(r"[.$]|__(sehtable|ehfuncinfo|unwindtable|catchsym|tryblocktable|ehhandler|catch|unwindfunclet)\$")


def symbols(d):
    """(number, offset, name, value, section, type, class, how many records follow) for each symbol."""
    pos, n = struct.unpack_from("<II", d, 8)
    strings, i = pos + 18 * n, 0
    while i < n:
        o = pos + 18 * i
        if d[o:o + 4] == b"\0\0\0\0":
            a = strings + struct.unpack_from("<I", d, o + 4)[0]
            name = d[a:d.index(b"\0", a)]
        else:
            name = d[o:o + 8].rstrip(b"\0")
        value, section, typ, cls, more = struct.unpack_from("<IhHBB", d, o + 8)
        yield i, o, name.decode("latin1"), value, section, typ, cls, more
        i += 1 + more


def header(d, section):
    return 20 + struct.unpack_from("<H", d, 16)[0] + 40 * (section - 1)


def relocations(d, section):
    """(offset, number of the symbol, type) for each."""
    at, _lines, n = struct.unpack_from("<IIH", d, header(d, section) + 24)
    first = 0
    if n == 0xffff and struct.unpack_from("<I", d, header(d, section) + 36)[0] & 0x01000000:       # too many for the field
        n, first = struct.unpack_from("<I", d, at)[0], 1
    return [struct.unpack_from("<IIH", d, at + 10 * k) for k in range(first, n)]


def section_name(d, section):
    raw = d[header(d, section):][:8].rstrip(b"\0")
    if raw.startswith(b"/"):
        pos, n = struct.unpack_from("<II", d, 8)
        a = pos + 18 * n + int(raw[1:])
        raw = d[a:d.index(b"\0", a)]
    return raw.decode("latin1")


def contents(d, section):
    size, at = struct.unpack_from("<II", d, header(d, section) + 16)
    return d[at:at + size] if at else bytes(size)


def is_code(d, section):
    return bool(struct.unpack_from("<I", d, header(d, section) + 36)[0] & 0x20)


def is_shared(d, section):
    """Whether the linker keeps one of several (a COMDAT)."""
    return bool(struct.unpack_from("<I", d, header(d, section) + 36)[0] & 0x1000)


def public(d):
    """{name: section} of what the object defines for all files."""
    return {name: sec for _i, _o, name, _v, sec, _t, cls, _m in symbols(d) if cls == PUBLIC and sec > 0}


def static_functions(d):
    return {name: sec for _i, _o, name, _v, sec, t, cls, _m in symbols(d)
            if cls == STATIC and sec > 0 and t == FUNCTION and not name.startswith(".")}


def static_variables(d):
    """Without the pointers to start-up functions, which are named after the variable (x$initializer$)."""
    return {name: sec for _i, _o, name, _v, sec, t, cls, more in symbols(d)
            if cls == STATIC and sec > 0 and t != FUNCTION and not more and not name.startswith((".", "$")) and not name.endswith("$initializer$")}


def edit(d, drop=(), hide=(), share=()):
    """A copy of the object in which
    drop:  names it defines, for all files or for itself, come from another file; code that only these names have is removed;
    hide:  names it defines for all files are its own;
    share: names it defines for itself are for all files."""
    d, removed = bytearray(d), set()
    every, count = list(symbols(bytes(d))), {}
    for _i, _o, name, _v, sec, t, cls, more in every:
        if sec > 0 and not more and cls in (PUBLIC, STATIC) and not LABEL.match(name):
            count.setdefault(sec, set()).add(name)
    for _i, o, name, _v, sec, t, cls, more in every:
        if sec <= 0 or more or cls not in (PUBLIC, STATIC):
            continue
        if name in drop:
            d[o + 16] = PUBLIC
            struct.pack_into("<Ih", d, o + 8, 0, 0)
            if count[sec] <= set(drop):
                removed.add(sec)
        elif name in hide and cls == PUBLIC:
            d[o + 16] = STATIC
        elif name in share:
            d[o + 16] = PUBLIC
    for _i, o, name, value, sec, _t, cls, more in every:       # tables of exceptions go with the function they belong to
        if cls == STATIC and more and sec > 0 and value == 0 and name.startswith(".") and d[o + 18 + 14] == 5 \
                and struct.unpack_from("<H", d, o + 18 + 12)[0] in removed:
            removed.add(sec)
    for sec in removed:
        h = header(d, sec)
        flags = struct.unpack_from("<I", d, h + 36)[0]
        struct.pack_into("<I", d, h + 36, flags & ~0x1000 | 0x800)       # no COMDAT, not in the program
        struct.pack_into("<H", d, h + 32, 0)                             # and nothing to fill in
    used = {i for s in range(1, struct.unpack_from("<H", d, 2)[0] + 1) for _at, i, _how in relocations(d, s)}
    for i, o, _name, _v, _s, _t, cls, more in every:           # the linker would look for names that only removed code used
        if d[o + 16] == PUBLIC and i not in used and not more and struct.unpack_from("<Ih", d, o + 8) == (0, 0):
            d[o + 16] = STATIC
            struct.pack_into("<h", d, o + 12, -1)
    return bytes(d)


def start_up(d):
    """(section, number of the relocation, name) for each pointer to a start-up function."""
    names = {}
    for s in range(1, struct.unpack_from("<H", d, 2)[0] + 1):
        if section_name(d, s).startswith((".rdata$init", ".CRT$XC")):
            names = names or {i: n for i, _o, n, _v, _s, _t, _c, _m in symbols(d)}
            for k, (_at, symbol, _how) in enumerate(relocations(d, s)):
                yield s, k, names[symbol]


def without_start_up(d, keep):
    """A copy in which the pointers to all start-up functions but these names are zeros, which are skipped."""
    out = bytearray(d)
    for s, k, name in start_up(d):
        if name not in keep:
            struct.pack_into("<H", out, struct.unpack_from("<I", d, header(d, s) + 24)[0] + 10 * k + 8, 0)      # IMAGE_REL_I386_ABSOLUTE
    return bytes(out)
