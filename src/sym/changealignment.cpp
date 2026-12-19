// sym.obj: a new alignment for a symbol and every symbol linked after it.

struct tagSYM {
    char field_0[0xc];
    tagSYM *field_c;                      // 0x0c: what the symbol's offset counts from
    tagSYM *field_10;                     // 0x10: the next symbol of the list
    char field_14[0x28 - 0x14];
    int offset;                          // 0x28
    char field_2c[4];
    unsigned char align;                 // 0x30: the alignment as a power of two, plus one
};

// The alignment is the widest power of two that divides both the size and the offset's distance from the
// offset of the symbol it counts from.
// @ 0x10117090 forced reg _bits$1 ebx
void SymChangeAlignment(tagSYM *sym, unsigned char align)
{
    unsigned char shift = align - 1;
    unsigned size = (unsigned)((unsigned __int64)1 << shift);
    do {
        unsigned value = (unsigned)(sym->offset - sym->field_c->offset) | size;
        int bits = 0;
        for (unsigned bit = (value & ~(value - 1)) >> 1; bit; bit >>= 1)
            bits++;
        sym->align = bits + 1;
        sym = sym->field_10;
    } while (sym);
}
