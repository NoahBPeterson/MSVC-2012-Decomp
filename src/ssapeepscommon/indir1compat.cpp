// build: /O2
// Whether two memory operands address the same object through the same registers.
#include "tuple.h"
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;
};
extern const unsigned long RegAttrib[];
int SymCmpSym(tagSYM *a, tagSYM *b);
CHECKED_READ(kind)

// The definition an SSA leaf refers to; none for a register that takes no part in SSA.
static __forceinline Tuple *SsaDef(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    if (!(1 << kind & 0x66))
        return 0;
    if (kind == 1 && leaf->reg && leaf->reg->kind == kind && (RegAttrib[leaf->reg->number] & 4))
        return 0;
    return leaf->ud_link;
}

static __forceinline int SameDef(Tuple *a, Tuple *b)
{
    Tuple *defA = SsaDef(a);
    if (!defA)
        return 0;
    Tuple *defB = SsaDef(b);
    if (!defB)
        return 0;
    if ((defB->field_14 ^ defA->field_14) & ~3)
        return 0;
    return 1;
}

// The bits of an operand's flag word that two compatible memory operands share.
struct IndirFlags {
    unsigned segment : 4;
    unsigned field_4 : 6;
    unsigned addressMode : 3;
    unsigned field_13 : 19;
};
static __forceinline const IndirFlags *FlagsOf(Tuple *t) { return (const IndirFlags *)&t->operandFlags; }

// @ 0x100a3060 forced 0,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,43,2,30,31,32,33,34,35,36,37,38,39,40,41,42,1,51,50,44,45,46,47,48,49; lines docs/forced/100a3060.txt
int PpSsaIndir1Compatible2(Tuple *a, Tuple *b)
{
    if (FlagsOf(b)->addressMode != FlagsOf(a)->addressMode)
        return 0;
    if (FlagsOf(b)->segment != FlagsOf(a)->segment)
        return 0;
    tagSYM *symA = a->indirectSym, *symB = b->indirectSym;
    if (SymCmpSym(symA, symB)) {
        if (!symA || !symB || symA->root != symB->root)
            return 0;
    }
    Tuple *baseA = a->src, *baseB = b->src;
    Tuple *indexA = a->dst, *indexB = b->dst;
    if ((baseA ? 1 : 0) + (baseB ? 1 : 0) == 1)
        return 0;
    if ((indexA ? 1 : 0) + (indexB ? 1 : 0) == 1)
        return 0;
    if (baseA && !SameDef(baseA, baseB))
        return 0;
    if (indexA && !SameDef(indexA, indexB))
        return 0;
    return 1;
}
