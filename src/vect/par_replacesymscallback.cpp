// Replaces a walked symbol by its promoted copy, through an equivalent symbol when it is part of a larger one.
struct tagBV;
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    TupleType type;
    int field_4;
    int field_8;
    tagSYM *base;
    char field_10[0x10];
    unsigned long number;
    unsigned long field_24;
    long offset;
    char field_2c[0x14];
    tagSYM *replacement;
};
struct tagSYMWALKDATA {
    tagSYM **slot;
};
struct TLSSTATE { char field_0[0xf5d0]; tagBV *promoted; };
extern __declspec(thread) TLSSTATE tls_8;
unsigned char SbvTestBit(tagBV *, unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
// @ 0x101e8a20 exact
void PAR_ReplaceSymsCallback(tagSYMWALKDATA *walk)
{
    tagSYM **slot = walk->slot;
    tagSYM *sym = *slot;
    tagSYM *base = sym->base;
    unsigned long number = base->number;
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (SbvTestBit(state->promoted, number)) {
        tagSYM *replacement = base->replacement;
        if (base == sym)
            *slot = replacement;
        else
            *walk->slot = SymMakeEquiv(replacement, sym->type, sym->field_24, sym->offset);
    }
}
