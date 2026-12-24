// The set of values whose variables overlap one another: what a new definition does to it.
struct tagSYM {
    unsigned size12 : 12;           // 0x00: the size in bytes
    unsigned base : 5;              //       the base type
    unsigned field_2 : 15;
    int field_4;
    unsigned char kind;             // 0x08: 1 a register
    char field_9[3];
    tagSYM *owner;                  // 0x0c: the whole variable or register this one is a part of
    char field_10[0x10];
    unsigned number;                // 0x20
    int size;                       // 0x24, in bits
    int offset;                     // 0x28, in bits
};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;             // 0x0c
    char field_d[0x17];
    tagSYM *sym;                    // 0x24
    tagSYM *reg;                    // 0x28
};
struct tagBLOCK;
struct tagOPTRENAME {
    int state;
    int field_4;
    Tuple *leaf;                    // 0x08
    char field_c[0x10];
    tagOPTRENAME *associate;        // 0x1c: the next value of the set
    tagOPTRENAME *covered;          // 0x20: the value this one was laid over
};

int GrgIsDummyGlobreg(tagSYM *sym);
tagSYM *SsaOptUnaliasedScalarSym(Tuple *leaf);
void SsaOptInsertRho(Tuple *leaf, Tuple *t, tagOPTRENAME *set, tagBLOCK *block);
tagOPTRENAME *SsaOptTos(int hash, Tuple *leaf);

// SsaOptUnaliasedScalarSym's own body, which the original has inline here once.
static __forceinline tagSYM *ScalarSym(Tuple *t)
{
    if (t->kind == 2)
        return t->sym;
    if (t->kind == 1) {
        tagSYM *sym = t->reg;
        if (sym && sym->kind == 2 && GrgIsDummyGlobreg(sym))
            return t->sym;
    }
    return t->reg ? t->reg : t->sym;
}

// Whether a write of this symbol is a write of everything it is a part of.
static __forceinline bool WritesWhole(tagSYM *sym)
{
    if (sym->owner == sym)
        return true;
    if (sym->kind == 1) {
        unsigned base = sym->base;
        if ((1 << base & 0x1e) && (unsigned short)sym->size12 >= 4)
            return true;
        if (base == 5)
            return true;
        if ((base == 12 && (unsigned short)sym->size12 <= 16 || base == 13 && (unsigned short)sym->size12 <= 16
             || base == 14 && (unsigned short)sym->size12 <= 16) && sym->size == 0x80)
            return true;
    }
    return sym->owner->size <= sym->size;
}

static __forceinline int EndOf(tagSYM *sym)
{
    int end = sym->offset + sym->size;
    return end < sym->owner->size ? end : sym->owner->size;
}

static __forceinline bool Covers(tagSYM *a, tagSYM *b)
{
    if (a->offset <= b->offset && EndOf(a) >= EndOf(b))
        return true;
    // A write of a 32-bit register clears the rest of the 64-bit one.
    return a->number <= 0x20 && a->number >= 0x11 && a->owner == b;
}

static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || a->offset < b->offset + b->size && b->offset < a->offset + a->size;
}

// @ 0x1005e060 open 86%
tagOPTRENAME *SsaOptMaintainAssociateSet(Tuple *leaf, Tuple *t, int hash, tagOPTRENAME *def, tagOPTRENAME *set,
                                         tagBLOCK *block)
{
    tagOPTRENAME *last = 0;
    tagSYM *sym = ScalarSym(leaf);
    if (WritesWhole(sym) || !set) {
        def->associate = 0;
        def->covered = 0;
        return def;
    }
    for (tagOPTRENAME *cur = set; cur; cur = cur->associate) {
        tagSYM *other = SsaOptUnaliasedScalarSym(cur->leaf);
        if (Covers(other, sym)) {
            tagOPTRENAME *next = cur->associate;
            if (last)
                last->associate = next;
            else
                set = next;
            if (Covers(sym, other))
                def->covered = cur->covered;
            else
                def->covered = cur;
        } else if (Overlap(sym, other)) {
            SsaOptInsertRho(leaf, t, set, block);
            def->covered = SsaOptTos(hash, leaf);
            set = 0;
            break;
        } else {
            for (tagOPTRENAME *under = cur->covered; under; under = under->covered) {
                other = SsaOptUnaliasedScalarSym(under->leaf);
                if (Covers(other, sym)) {
                    def->covered = under->covered;
                    break;
                }
                if (Overlap(other, sym)) {
                    SsaOptInsertRho(leaf, t, set, block);
                    def->covered = SsaOptTos(hash, leaf);
                    set = 0;
                    cur = def;
                    break;
                }
            }
        }
        last = cur;
    }
    def->associate = set;
    return def;
}
