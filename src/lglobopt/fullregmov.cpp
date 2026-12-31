// Turn a partial move between XMM registers into a move of the whole registers.
#include "tuple.h"
struct tagSYM {
    char pad_0[0x20];
    unsigned field_20;                                 // register number
};
struct tagBLOCK;



extern TupleType g_103fa2b8;
tagSYM *__fastcall MscGetCorrespondingXMMRegister(tagSYM *, int);
unsigned long __fastcall MapOpcode(unsigned long);

// Accessors with an __assume, as an assertion becomes in a release build: they keep the reads apart, as the original has them
// (docs/codegen.md).
static __forceinline Tuple *NextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->reg; }
// Returns the kind it tested.
static __forceinline int IsReg(Tuple *t) { __assume(t != 0); unsigned char kind = t->kind; if (kind != 1) return 0; return kind; }
#define REGNO(x) (SymOf(x)->field_20)
#define IS_XMM(x) (IsReg(x) && ((REGNO(x) >= 0x70 && REGNO(x) <= 0x7f) || (REGNO(x) >= 0x90 && REGNO(x) <= 0x15f)))

// @ 0x101a7da0 forced 0,6,14,16,15/1,2,3,4,5,7,8,9,10,11,12,13; reg t380 eax; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void __fastcall LgoMakeFullRegMov(Tuple *t)
{
    switch (t->opcode_u32) {
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (NextOf(t->src) && IS_XMM(NextOf(t->src)))      // the old value of the parts that were not written
            Tuple::RemoveSrc(t, NextOf(t->src));
        break;
    case 0x33f:                                        // as default, but the original tests for it
        Tuple::RemoveSrc(t, t->src);
        break;
    default:
        Tuple::RemoveSrc(t, t->src);
        break;
    }

    Tuple *dst = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(t->dst->reg, 0)->field_20, g_103fa2b8);
    Tuple *src = Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(t->src->reg, 0)->field_20, g_103fa2b8);
    if (dst->reg == src->reg) {
        Tuple::Remove(t, 0);
        return;
    }
    t->opcode_u32 = MapOpcode(0x13d);
    Tuple::ReplaceDst(t, t->dst, dst);
    Tuple::ReplaceSrc(t, t->src, src);
}
