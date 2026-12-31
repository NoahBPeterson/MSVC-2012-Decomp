// Turns a move of the constant minus one into a register into an or of the register with minus one.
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
    int field_c;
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
int PpCcLiveAtTuple(Tuple *);
void PpAddCcDst(Tuple *);
unsigned long MapOpcode(unsigned long);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
// @ 0x100762b0 forced 0,17,18,1,2,3,4,5,6,7,8,9,10,11,14,15,16/12,13; reg s10 ecx
int PpSsaMovMinusOne(Tuple *t, Tuple **out)
{
    Tuple *ones = t->src;
    if (ones->kind != 7)
        return 0;
    if (1 == t->type.Size())
        return 0;
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (state->favorSpeed && !IsPhysReg(t->dst))
        return 0;
    int high = ones->high;
    if (!(ones->low == -1 && high == -1 || 4 == t->type.Size() && ones->low == -1 && high == 0 || 2 == t->type.Size() && ones->low == 0xffff && high == 0))
        return 0;
    if (PpCcLiveAtTuple(t))
        return 0;
    if (t->dst->operandFlags & 0x100)
        return 0;
    SsaRemoveAllUses(t);
    Tuple::PrependSrc(t, t->dst);
    t->src->def = 0;
    PpAddCcDst(t);
    SsaAddAllUses(t);
    t->opcode_u32 = MapOpcode(0x16d);
    *out = t;
    return 1;
}
