// Replaces the carry flag a rotate writes by a fresh physical register when the flags are not live.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
struct tagBLOCK;
union tagYMMVALTYPE { unsigned words[8]; };
enum TyBaseType { TY_NONE };
enum TyFEAlign { TY_ALIGN };
struct SsaUse {
    tagSYM *sym;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
int PpCcLiveAtTuple(Tuple *);
void PpSsaTupReplaceSpecificDst(Tuple *, Tuple *, Tuple *);
extern TupleType g_103fa2d8;
// @ 0x1019e180 forced 0,1,2,3,4,10,11,5,6,7,9,8; reg _t$1 ebx
int PpSsaExtendRotateCFlags(Tuple *t, Tuple **out)
{
    Tuple *flags = t->dst->next;
    if (!flags || flags->kind != 1 || !flags->reg || flags->reg->kind != 1 || flags->reg->number != 0x16a)
        return 0;
    if (PpCcLiveAtTuple(t))
        return 0;
    Tuple *reg = Tuple::MakePhysReg(0x161, g_103fa2d8);
    reg->ssaBits = reg->ssaBits & ~1 | 2;
    reg->set_ssa_DefNo(flags->ssaBits >> 2);
    if ((1 << reg->kind & 6) && reg->sym->field_18)
        reg->sym = flags->sym;
    PpSsaTupReplaceSpecificDst(t, flags, reg);
    *out = t;
    return 1;
}
