// build: ltcg
// The next induction variable that depends on a given one, for linear function test replacement.
#include "symbol.h"
struct tagLOOP;
struct _induct;
struct tagSYM;

// The bits of the base type where they stand in the word, not shifted down.
static __forceinline unsigned BaseBits(const TupleType &t)
{
    return t.bits & 0x1f000;
}

enum tagMEMPOOL { MEMPOOL_HEAP };

// The expression that defines a symbol.
struct tagHASH {
    void *field_0;
    unsigned long opcode;         // 0x04
    int field_8;
    Tuple *tup;                   // 0x0c
};

// A node of a symbol's list of dependent induction variables.
struct DepNode {
    DepNode *next;                // 0x00
    void *field_4;
    tagSYM *sym;                  // 0x08
};

int LoptIsDependentInduc(tagSYM *dep, tagSYM *sym);
int LoptDerivationDepth(tagSYM *sym, tagSYM *same, int depth);
unsigned char LoptRegionConstRequiresReg(Tuple *t);
unsigned char LoptBoundOk(TupleType bound, unsigned long op, Tuple *lhs, Tuple *rhs, tagLOOP *loop);
Tuple *LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
Tuple *LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op);
_induct *LoptGetInduc(tagSYM *sym, Tuple *t, unsigned long op, tagSYM *base);
Tuple *LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
unsigned char LoptIsRegionConstant(Tuple *t);

// The two callees below are here for the registers they leave alone; their own files hold the matched copies.
__declspec(noinline) unsigned long LoptTranslateOpcode(unsigned long op)
{
    unsigned long result = 0x539;
    if (op <= result) {
        if (op != result) {
            switch (op) {
            case 0x514: return 0x53c;
            case 0x52c: return result;
            case 0x52d: return 0x53a;
            default: return result + 2;
            }
        }
        return 0x52c;
    }
    switch (op) {
    case 0x53a: return 0x52d;
    case 0x53b: return 0x52e;
    default: return 0x514;
    }
}

static __forceinline int GetSym(Tuple *t, tagSYM **sym)
{
    int kinds = 1 << t->kind & 6;
    if (kinds)
        *sym = t->sym;
    return kinds;
}

__declspec(noinline) Tuple *LoptTupConstK(tagSYM *a, tagSYM *b)
{
    Tuple *t = ((tagHASH *)a->hash)->tup;
    tagSYM *sym;
    if (GetSym(t, &sym) && sym == b)
        t = t->next;
    return t;
}

// @ 0x1015b470 forced 0,1,34,35,36,38,39,2,33,3,5,6,7,8,9,10,20,21,22,23,27,30,31,37,11,12,13,14,15,16,17,18,19,28,32,29,24,25,26/4; frame align pad
_induct *LoptFindNextIV(tagLOOP *loop, _induct *prev, tagSYM *sym, Tuple **bound, TupleType type, int checkBound,
                        int checkInit)
{
    int bestDepth = -1;
    tagSYM *best = sym;
    Tuple *newBound;
    for (DepNode *node = (DepNode *)sym->field_3c_p; node; node = node->next) {
        tagSYM *dep = node->sym;
        if (!LoptIsDependentInduc(dep, sym))
            continue;
        unsigned long op = LoptTranslateOpcode(((tagHASH *)dep->hash)->opcode);
        Tuple *k = LoptTupConstK(dep, sym);
        int depth = LoptDerivationDepth(dep, sym, 1);
        if (depth <= bestDepth)
            continue;
        if (LoptRegionConstRequiresReg(k) && !LoptRegionConstRequiresReg(*bound))
            continue;
        if (op == 0x52e && k->kind == 7 && BaseBits(k->type) == 0x1000 && k->constValue < 0) {
            checkInit = 1;
            checkBound = 1;
        }
        if (op == 0x52c && BaseBits(type) == 0x2000 && k->kind == 7 && BaseBits(k->type) == 0x1000 && k->constValue < 0) {
            checkInit = 1;
            checkBound = 1;
        }
        if (checkBound) {
            if (!LoptBoundOk(type, op, *bound, k, loop))
                continue;
            int isUnsigned = BaseBits(type) == 0x1000;
            int depIsUnsigned = BaseBits(dep->type) == 0x1000;
            if (isUnsigned != depIsUnsigned) {
                if (!LoptBoundOk(dep->type, op, *bound, k, loop))
                    continue;
                Tuple *leaf = Tuple::MakeSym(0x4fc, dep->type, dep);
                leaf->flags_1c |= 0x40;
                Tuple *init = LoptGetIVInitialValue(leaf, loop);
                Tuple::Free(leaf);
                if (init->kind != 7)
                    continue;
            }
        }
        if (checkInit) {
            Tuple *leaf = Tuple::MakeSym(0x4fc, sym->type, sym);
            leaf->flags_1c |= 0x40;
            Tuple *init = LoptGetIVInitialValue(leaf, loop);
            Tuple::Free(leaf);
            if (!LoptIsRegionConstant(init))
                continue;
            if (!LoptBoundOk(type, op, init, k, loop))
                continue;
        }
        Tuple *step = Tuple::Copy(LoptCalcRegionConstantValue(k, loop), MEMPOOL_HEAP);
        Tuple *value = LoptCalcBinary(*bound, step, op);
        if (value->opcode_u32 == 0x510) {
            bestDepth = depth;
            best = dep;
            newBound = Tuple::Copy(value->src, MEMPOOL_HEAP);
        }
    }
    if (best == sym)
        return 0;
    Tuple *k = LoptTupConstK(best, sym);
    unsigned long op = LoptTranslateOpcode(((tagHASH *)best->hash)->opcode);
    _induct *iv = LoptGetInduc(best, k, op, sym);
    *bound = Tuple::Copy(newBound, MEMPOOL_HEAP);
    return iv;
}
