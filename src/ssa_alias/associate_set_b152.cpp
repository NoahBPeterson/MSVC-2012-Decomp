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
    if (t->kind == 2 || t->kind == 1 && t->reg && t->reg->kind == 2 && GrgIsDummyGlobreg(t->reg))
        return t->sym;
    return t->reg ? t->reg : t->sym;
}

static __forceinline int EndOf(tagSYM *sym, int offset)
{
    int limit = sym->owner->size;
    int end = offset + sym->size;
    if (end < limit)
        limit = end;
    return limit;
}

static __forceinline bool Covers(tagSYM *a, tagSYM *b)
{
    int offset = a->offset;
    int other = b->offset;
    __assume(a != 0 && b != 0);
    if (offset <= other && EndOf(a, offset) >= EndOf(b, other))
        return true;
    // A write of a 32-bit register clears the rest of the 64-bit one.
    return a->number <= 0x20 && a->number >= 0x11 && a->owner == b;
}

// The same two tests as the original has them for a value further down.
static __forceinline bool CoversPart(tagSYM *a, tagSYM *b)
{
    int offset = a->offset;
    if (offset <= b->offset && EndOf(a, offset) >= EndOf(b, b->offset))
        return true;
    return a->number >= 0x11 && a->number <= 0x20 && a->owner == b;
}

static __forceinline bool OverlapPart(tagSYM *a, tagSYM *b)
{
    return a == b || a->offset < b->size + b->offset && b->offset < a->size + a->offset;
}

// Whether a write of this register leaves nothing of the larger one it is a part of.
static __forceinline int WritesWhole(tagSYM *sym)
{
    if (sym->kind != 1)
        return 0;
    unsigned base = sym->base;
    if ((1 << base & 0x1e) && (unsigned short)sym->size12 >= 4)
        return 1;
    if (base == 5)
        return 1;
    if (base == 12 && (unsigned short)sym->size12 <= 16 || base == 13 && (unsigned short)sym->size12 <= 16
        || base == 14 && (unsigned short)sym->size12 <= 16)
        if (sym->size == 0x80)
            return 1;
    return 0;
}

static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    if (a == b)
        return true;
    int size = b->size;
    int offset = b->offset;
    __assume(b != 0);
    return a->offset < size + offset && offset < a->offset + a->size;
}

// @ 0x1005e060 open 87% regalloc: reg _def$1 edi, prio _def$1 first, reg _cur$1 ebx, prio _leaf$1 last and prio _under$1 last bring the differing instructions from 139 to 91; what is left is EndOf in the three Covers tests, where the original keeps the sum in edi and spills it, the limit in eax, and def is loaded again after it. Prio and recalc lines for those (offset, sum, limit) made it worse
tagOPTRENAME *SsaOptMaintainAssociateSet(Tuple *leaf, Tuple *t, int hash, tagOPTRENAME *def, tagOPTRENAME *set,
                                         tagBLOCK *block)
{
    tagOPTRENAME *last = 0;
    tagSYM *sym = ScalarSym(leaf);
    if (sym->owner == sym || WritesWhole(sym) || sym->owner->size <= sym->size || !set) {
        // Nothing overlaps the symbol, or its write is a write of everything it is a part of.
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
                tagSYM *part = SsaOptUnaliasedScalarSym(under->leaf);
                if (CoversPart(part, sym)) {
                    def->covered = under;
                    break;
                }
                if (OverlapPart(sym, part)) {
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
