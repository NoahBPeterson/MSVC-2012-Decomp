// Drops a sign extension feeding a bit test when the bit test can read the narrower register directly.
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned number;
};
struct SsaUse {
    tagSYM *sym;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
// Whether a leaf is a physical register.
static __forceinline bool IsPhysReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1;
}
Tuple *PpSsaFindDef(Tuple *, Tuple **);
void PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
// @ 0x101aa830 forced 0,1,2,3,4,5,6,7,10,11,12,13,17,18,8,9~,14,16,15
int PpSsaRemoveMovSxdBeforeBt(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *firstUse;
    Tuple *first = PpSsaFindDef(src, &firstUse);
    Tuple *index = src->next;
    Tuple *secondUse;
    Tuple *second = PpSsaFindDef(index, &secondUse);
    if (!first || !second || first->opcode_u32 != 0x13b || first->src->kind != 7)
        return 0;
    SsaDefUses *uses = tlsContext.uses;
    if (uses[firstUse->ssaBits >> 2].count != 1)
        return 0;
    unsigned op = second->opcode_u32;
    if (op != 0x71) {
        if (op <= 0x15a)
            return 0;
        if (op > 0x15d && (op > 0x162 || op <= 0x15f))
            return 0;
    }
    Tuple *value = second->src;
    if (value->kind != 1 || !value->reg || value->reg->kind != 1)
        return 0;
    Tuple *use = secondUse;
    if (uses[use->ssaBits >> 2].count != 1)
        return 0;
    PpSsaTupReplaceSrc(t, index, value);
    Tuple *dst = first->dst;
    if (dst->reg->base == second->src->reg->base) {
        dst->reg = use->reg;
        t->src->reg = use->reg;
    }
    *out = t->def;
    return 1;
}
