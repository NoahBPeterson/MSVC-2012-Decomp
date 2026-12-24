// storecombine: are two SSA sources compatible for combining their stores?
#include "tuple.h"

struct tagSYM {
    char pad_0[8];
    unsigned char kind;     // 8
    char pad_9[0x17];
    unsigned number;        // 0x20
};

struct SSAUSEVEC {
    int count;              // 0
    int field_4;            // 4
    void *uses;             // 8
};

struct Chaintbl {
    int chains;             // 0
    int length;             // 4
    Tuple *entries[4][10];  // 8
    TupleType type;         // 0xa8
    int minSize;            // 0xac
    int elementSize;        // 0xb0
};

extern const unsigned long RegAttrib[];
struct ThreadState {
    char field_0[0x114cc];
    SSAUSEVEC *uses;
};
extern __declspec(thread) ThreadState tls_0;

int __fastcall PpSsaIsMemLeaf(Tuple *leaf, long *offset);
union tagYMMVALTYPE;
int __fastcall MscIsFloatOrVectorConstant(Tuple *t, tagYMMVALTYPE *value);
int __fastcall PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance);

static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
static __forceinline tagSYM *RegOf(Tuple *leaf) { tagSYM *v = leaf->reg; __assume(leaf != 0); return v; }
static __forceinline int IsPhysReg(Tuple *leaf)
{
    if (KindOf(leaf) != 1)
        return 0;
    tagSYM *reg = RegOf(leaf);
    return reg && reg->kind == 1;
}

// The definition an SSA leaf refers to; none for a register that takes no part in SSA.
static __forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!KindIn(KindOf(leaf), 6) && !KindIn(KindOf(leaf), 0x60))
        return 0;
    if (IsPhysReg(leaf) && (RegAttrib[RegOf(leaf)->number] & 4))
        return 0;
    return leaf->ud_link;
}

static __forceinline int UseCount(ThreadState *state, Tuple *def)
{
    unsigned number = (unsigned)def->field_14 >> 2;
    __assume(state != 0);
    return state->uses[number].count;
}
// @ 0x10171cf0 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,18,19,20,21,22,23,24,25,26,27,28,30,31,32,33,35,34,29/10,17; frame align pad
int __fastcall PpSsaAreSrcsCompatible(Tuple *a, Tuple *b, long offset, Chaintbl &chain)
{
    if (IsPhysReg(b)) {
        if (!IsPhysReg(b) || !IsPhysReg(a))
            return 0;
        Tuple *db = SsaDef(b);
        if (!db)
            return 0;
        Tuple *da = SsaDef(a);
        if (!da)
            return 0;
        int count = UseCount(&tls_0, db);
        if (count != UseCount(&tls_0, da))
            return 0;
        if (chain.elementSize * count < chain.minSize || db == da)
            return 1;
        return 0;
    } else {
        long offA, offB;
        if (!PpSsaIsMemLeaf(a, &offA) || !PpSsaIsMemLeaf(b, &offB))
            return 0;
        if (!(MscIsFloatOrVectorConstant(a, 0) && MscIsFloatOrVectorConstant(b, 0))) {
            if (!PpSsaAreMemsCompatible(a, b, chain.minSize))
                return 0;
            if (offset != offA - offB)
                return 0;
        }
    }
    return 1;
}
