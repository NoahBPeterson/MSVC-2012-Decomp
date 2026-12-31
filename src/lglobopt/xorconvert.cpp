// Removing a tuple or replacing it with an xor of its XMM halves.
#include "tuple.h"
#include "context.h"
struct tagBV;
struct tagSYM {
    char pad_0[0xc];
    tagSYM *fullReg;                                   // +0xc
    char pad_10[0x10];
    unsigned regNumber;                                // +0x20
};
struct tagBLOCK;



extern const TupleType g_103e8184, g_103e8188, g_103e818c;    // the types a register is not cleared for
extern TupleType g_103fa2b8;                                  // the type of a whole XMM register

tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
void __fastcall FbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall FbvTestBit(tagBV *, unsigned long);

struct RegBaseInner {
    char pad_0[0x20];
    unsigned baseReg;                                  // +0x20
};
struct RegBaseOuter {
    char pad_0[0x384c];
    RegBaseInner *inner;                               // +0x384c
};

// @ 0x101a7180 forced 0,1,2,3,4,8,9,10,5,6,7; reg _bit$1 eax; reg t250 ecx; reg t249 ecx; reg t246 edx; reg t247 ecx; reg _t$1 ebx; prio _t$1 first; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall LgoRemoveOrConvertToXor(Tuple *t, tagBV *zero, tagBV *written)
{
    Tuple *dst = t->dst;
    if (TupleType::EquivType(t->type, g_103e8184) ||
        TupleType::EquivType(t->type, g_103e8188) ||
        TupleType::EquivType(t->type, g_103e818c) ||
        dst->next != 0)
        return;

    unsigned number = MscGetCorrespondingXMMRegister(dst->reg, 0)->fullReg->regNumber;
    CContext *state = &tlsContext;
    __assume(state != 0);
    unsigned bit = (number - ((RegBaseOuter *)state->registers)->inner->baseReg) * 4;

    FbvSetBit(written, bit + 3);
    FbvSetBit(written, bit + 2);
    FbvSetBit(written, bit + 1);
    FbvSetBit(written, bit);

    // Nothing to do where the register is known to be zero already: the instruction goes either way.
    if (!FbvTestBit(zero, bit + 3) || !FbvTestBit(zero, bit + 2) || !FbvTestBit(zero, bit + 1)
            || !FbvTestBit(zero, bit)) {
        Tuple *reg = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(dst->reg, 0)->regNumber, g_103fa2b8);
        Tuple::MakeBinary(0x2b7, g_103fa2b8, reg, reg, reg, Tuple::InsertBefore, t);
    }
    Tuple::Remove(t, 0);
}
