// Compares the base of an induction variable in place of the variable, with the limit changed to suit.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBASE_NONE };
enum TyFEAlign { TYALIGN_NONE };
struct tagIV {
    int field_0[3];
    Tuple *base;                    // 0x0c
};
struct tagGOPTLIST;
struct tagSYM {
    int field_0[2];
    unsigned char kind;             // 0x08
    char field_9[0xf];
    Tuple *def;                     // 0x18
    tagIV *iv;                      // 0x1c
    unsigned number;                // 0x20
    int field_24;
    int offset;                     // 0x28
    char field_2c[0xe];
    unsigned char flags3a;          // 0x3a
    char field_3b[0x21];
    void *uses;                     // 0x5c
    tagGOPTLIST *folded;            // 0x60
};

// Compares a copy of the byte, as the original keeps it in a register.
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == wanted;
}
tagGOPTLIST *GoptListAddUnique(tagGOPTLIST *list, Tuple *t);
// @ 0x101af1d0 forced 0,1,3,4,6,7,19,18,2,5/8,9,10,11,12,13,14,15,16,17; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
void LoptCompareFold(Tuple *compare, Tuple *limit, Tuple *step, unsigned long opcode, Tuple *base)
{
    __int64 limitValue;
    __int64 stepValue;
    if (limit->kind == 7) {
        limitValue = limit->value;
        stepValue = step->value;
    } else {
        limitValue = limit->sym->offset;
        stepValue = step->sym->offset;
    }
    Tuple *use = Tuple::FindUse(compare, 0);
    unsigned char condition = IsKind(use->kind, 0x11) ? use->condition & 0x1f : (unsigned char)use->field_3c;
    __int64 folded;
    switch (opcode) {
    case 0x52c:
        folded = limitValue - stepValue;
        break;
    case 0x52d:
        folded = limitValue / stepValue;
        if (limitValue % stepValue) {
            if (condition != 3 && condition <= 5) {
                if (folded < 0)
                    folded--;
            } else if (folded > 0)
                folded++;
        }
        break;
    default:
        __assume(0);
    }
    Tuple::ReplaceSrc(compare, compare->src->next, Tuple::MakeIntConst(compare->src->next->type, folded));
    Tuple::ReplaceSrc(compare, compare->src, base);
    compare->type = TupleType((TyBaseType)base->type.Base(), compare->type.Size());
    tagSYM *sym = base->sym;
    sym->folded = GoptListAddUnique(sym->folded, compare);
}
