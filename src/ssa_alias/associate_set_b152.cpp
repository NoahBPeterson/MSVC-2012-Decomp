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

// Two callees that write no memory: with their bodies here c2 reads fields again after the calls instead of keeping
// them. The same functions as in src/ssa_alias/ssa_t152.cpp and src/globregs/lists.cpp.
struct GlobregState {
    char field_0[0xdf34];
    tagSYM dummy;                   // 0xdf34, stands for a register that is not known yet
};
extern __declspec(thread) GlobregState tls_0;
__declspec(noinline) int GrgIsDummyGlobreg(tagSYM *sym)
{
    return sym == &tls_0.dummy;
}
__declspec(noinline) tagSYM *SsaOptUnaliasedScalarSym(Tuple *t)
{
    if (t->kind == 2)
        return t->sym;
    if (t->kind == 1 && t->reg && t->reg->kind == 2 && GrgIsDummyGlobreg(t->reg))
        return t->sym;
    return t->reg ? t->reg : t->sym;
}

// SsaOptUnaliasedScalarSym's own body, which the original has inline here once.
static __forceinline tagSYM *ScalarSym(Tuple *t)
{
    if (t->kind == 2 || t->kind == 1 && t->reg && t->reg->kind == 2 && GrgIsDummyGlobreg(t->reg))
        return t->sym;
    return t->reg ? t->reg : t->sym;
}

// Where the symbol ends in its whole, or the end of the whole if that comes first. The sum is written out twice and the
// whole's size returned from the first arm for the bytes: a local for either one gets another register.
static __forceinline int EndOf(tagSYM *sym)
{
    if (sym->offset + sym->size >= sym->owner->size)
        return sym->owner->size;
    return sym->offset + sym->size;
}

static __forceinline bool Covers(tagSYM *a, tagSYM *b)
{
    if (a->offset <= b->offset && EndOf(a) >= EndOf(b))
        return true;
    // A write of a 32-bit register clears the rest of the 64-bit one.
    return a->number <= 0x20 && a->number >= 0x11 && a->owner == b;
}

// The same with the two bounds of the number tested in the other order, as the original does for a value further down.
static __forceinline bool CoversPart(tagSYM *a, tagSYM *b)
{
    if (a->offset <= b->offset && EndOf(a) >= EndOf(b))
        return true;
    return a->number >= 0x11 && a->number <= 0x20 && a->owner == b;
}

static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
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

// @ 0x1005e060 forced 0,1,2,3,5,7,73,74,8,9,10,11,12,13,18,6,14,16,19,20,21,22,23,25,26,27,31,33,34,35,36,37,39,40,45,68,69,70,72,24,38,43,44,17~,15,28,46,47,48,71,32,49/4,29,30,41,42,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67
tagOPTRENAME *SsaOptMaintainAssociateSet(Tuple *leaf, Tuple *t, int hash, tagOPTRENAME *def, tagOPTRENAME *set,
                                         tagBLOCK *block)
{
    tagOPTRENAME *last = 0;
    tagSYM *sym = ScalarSym(leaf);
    if (sym->owner == sym || WritesWhole(sym) || sym->owner->size <= sym->size || !set) {
        // Nothing overlaps the symbol, or its write is a write of everything it is a part of.
        def->associate = 0;
        def->covered = 0;
    } else {
        tagOPTRENAME *cur = set;
        tagOPTRENAME *first = set;                  // of what stays of the set
        // `rest` is only for the bytes: `first` alone would do. The loop's own end has to have a statement of its own.
        // If it went straight to the same place as the `break` after the overlap test, c2 would end the loop with one
        // more block and load `def` again too early in the second Covers.
        tagOPTRENAME *rest;
        for (;;) {
            tagSYM *other = SsaOptUnaliasedScalarSym(cur->leaf);
            if (Covers(other, sym)) {
                if (last)
                    last->associate = cur->associate;
                else
                    first = cur->associate;
                if (Covers(sym, other))
                    def->covered = cur->covered;
                else
                    def->covered = cur;
            } else if (Overlap(sym, other)) {
                SsaOptInsertRho(leaf, t, first, block);
                def->covered = SsaOptTos(hash, leaf);
                rest = 0;
                break;
            } else {
                for (tagOPTRENAME *under = cur->covered; under; under = under->covered) {
                    tagSYM *part = SsaOptUnaliasedScalarSym(under->leaf);
                    if (CoversPart(part, sym)) {
                        def->covered = under;
                        break;
                    }
                    if (Overlap(sym, part)) {
                        SsaOptInsertRho(leaf, t, first, block);
                        def->covered = SsaOptTos(hash, leaf);
                        first = 0;
                        cur = def;
                        break;
                    }
                }
            }
            last = cur;
            cur = cur->associate;
            if (!cur) {
                rest = first;
                break;
            }
        }
        def->associate = rest;
    }
    return def;
}
