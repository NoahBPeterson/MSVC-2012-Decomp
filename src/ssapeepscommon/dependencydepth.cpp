// build: ltcg /Ob1
// How many instructions deep the chain of definitions behind an operand is.
#include "accessors.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;     // 0x08
    char field_9[0x20 - 9];
    int reg;                // 0x20
};
class Tuple {
public:
    int field_0;
    Tuple *next;            // 0x04
    int opcode;             // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    char field_e[0x14 - 0xe];
    unsigned field_14;
    Tuple *definition;      // 0x18
    unsigned char operandFlags; // 0x1c
    char field_1d[0x28 - 0x1d];
    tagSYM *reg;            // 0x28
    int field_2c;
    Tuple *src;             // 0x30
};
extern const unsigned long RegAttrib[];

// Same PpSsaFindDef as in ssapeepscommon/definitions.cpp, kept visible for LTCG's analysis of the output pointer.
Tuple *PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->definition;
    *definition = def;
    if (def) {
        int tag = def->field_14 & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->definition;
    }
    return 0;
}

CHECKED_READ(kind)

static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    Tuple *definition = t->definition;
    __assume(t != 0);
    return definition;
}

static __forceinline int IsIn(Tuple *t, int mask)
{
    // Returning the mask on its own path keeps c2's AND for both tests.
    int bits = (1u << Read_kind(t)) & mask;
    if (!bits)
        return 0;
    return bits;
}

static __forceinline Tuple *FindDef(Tuple *t)
{
    Tuple *use;
    return PpSsaFindDef(t, &use);
}

// Whether SSA form follows the operand: a register or memory, but not a register with a fixed use.
static __forceinline int IsTracked(Tuple *t)
{
    if (!IsIn(t, 6) && !IsIn(t, 0x60))
        return 0;
    if (t->kind == 1 && t->reg && t->reg->kind == 1 && RegAttrib[t->reg->reg] & 4)
        return 0;
    return 1;
}

// @ 0x1007fc20 forced 0,1,2,8,9,10,19,20,3,11,12,13,14,15,21,23,24,25,26,16,17,18,5,22,28,29,27,4,30/6,7; speed off; counts entry=1000 fill L4#1=1/99 L4#2=1/3 L7#1=9/1 L9#1=99/1 L11#1=9/1 L2#1=9/1 L18#1=3/1 L19#1=1/1 L19#2=1/99 L21#1=1/1
int PpSsaDependencyDepth(Tuple *t, int limit)
{
    if (limit <= 0)
        return 0;
    if (!IsTracked(t) || !DefinitionOf(t))
        return 0;
    Tuple *def = FindDef(t);
    if (!def)
        return 0;
    if (!(def->flags & 1))
        return 1;
    if (def->opcode == 0x529)
        return 10;
    int cost = def->opcode != 0x52a;
    limit -= cost;
    if (limit <= 0)
        return cost;
    int depth = 0;
    for (Tuple *src = def->src; src; src = src->next) {
        if (src->kind == 1 || src->operandFlags & 0x80) {
            // The larger result is computed a second time, as a max() macro does.
            depth = PpSsaDependencyDepth(src, limit) > depth ? PpSsaDependencyDepth(src, limit) : depth;
            if (depth >= limit)
                break;
        }
    }
    return depth > limit ? depth : depth + cost;
}
