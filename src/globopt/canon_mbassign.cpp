// build: ltcg
// Turns a memory block assignment (0x527) of 1, 2, 4 or 8 bytes into a move of an unsigned integer, and the ones it is
// chained to by variables with one definition (globopt.obj).
#include "accessors.h"
#include "context.h"

class Tuple;
#include "symbol.h"
#include "tuple.h"

// Reads the definition of a symbol again at each use, as the original does.
CHECKED_READ(def)

static __forceinline TupleType AsUnsigned(const TupleType &type)
{
    return TupleType((type.bits & ~0x1f000) | 0x2000);
}

unsigned long MapOpcode(unsigned long opcode);

struct DpContext {
    unsigned char field_0[0x5c];
    unsigned long flags;            // 0x5c: 0x8000000 while a DP stub is processed
};

// Matched in src/p2dpc/stubprocessing.cpp. It stands here too because GoptCanonMbAssign keeps a value in edx across the
// call: the original's compiler had seen that this function leaves edx alone.
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *context = ((DpContext *&)tlsContext.funcSymbol);
    if (context && (context->flags & 0x8000000))
        return 1;
    return 0;
}

// The thread's block. The compiler's state starts 8 bytes into it and is reached through its own address.

static __forceinline int IsWvm()
{
    CContext *state = &tlsContext;
    __assume(state != 0);           // keeps the pointer's own addition, as the original has it
    return state->managed;
}

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10197160 forced 0,1,2,3,6,7,8,11,13,14,15,17,18,20,21,22,23,25,9,10,4,24~,19,16/5,12; cse L7 off; reg s281 ecx; reg s287 eax; reg s549 eax
void GoptCanonMbAssign(Tuple *t)
{
    for (;;) {
        int isVolatile = Tuple::HasVolatile(t);
        if (!isVolatile) {
            Tuple *src = t->src;
            if (IsSymOrReg(src) && Read_def(src->sym) && Read_def(src->sym)->opcode_u32 == 0x527)
                GoptCanonMbAssign(Read_def(src->sym));
        }
        Tuple::SetKind(t, 0xc);
        t->opcode_u32 = MapOpcode((isVolatile != 0) + 0x510);
        unsigned short bits = (unsigned short)t->type.bits;
        int size = bits & 0xfff;
        if (size > 0 && (size == 8 || size <= 2 || size == 4) && !(InDPStubProcessing() && (unsigned short)(bits & 0xfff) == 8) && !IsWvm()) {
            Tuple::ChangeLeafType(t->dst, TupleType(AsUnsigned(t->dst->type)));
            Tuple *dst = t->dst;
            if (IsSymOrReg(dst) && Read_def(dst->sym))
                Tuple::ChangeToReg(dst, dst->sym);
            Tuple::ChangeLeafType(t->src, TupleType(AsUnsigned(t->src->type)));
            Tuple *src = t->src;
            if (IsSymOrReg(src) && Read_def(src->sym))
                Tuple::ChangeToReg(src, src->sym);
            t->type = AsUnsigned(t->type);
        }
        if (isVolatile)
            return;
        Tuple *dst = t->dst;
        if (!IsSymOrReg(dst) || !Read_def(dst->sym))
            return;
        t = Tuple::FindUse(t, 0);
        if (t->opcode_u32 != 0x527)
            return;
    }
}
