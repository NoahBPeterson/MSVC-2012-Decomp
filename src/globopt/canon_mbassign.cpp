// build: ltcg
// Turns a memory block assignment (0x527) of 1, 2, 4 or 8 bytes into a move of an unsigned integer, and the ones it is
// chained to by variables with one definition (globopt.obj).
#include "accessors.h"

class Tuple;

struct tagSYM {
    unsigned char field_0[0x18];
    Tuple *def;                     // 0x18: its only definition, or none
    CHECKED_READ(def)
};

class TupleType {
public:
    unsigned bits;                  // bits 0 to 11: the size, 12 to 16: what kind of type it is
    __forceinline TupleType(unsigned b) : bits(b) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    TupleType AsUnsigned() const
    {
        return TupleType((bits & ~0x1f000) | 0x2000);
    }
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    unsigned char field_14[0x24 - 0x14];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    CHECKED_READ(sym)

    static int HasVolatile(Tuple *t);
    static void SetKind(Tuple *t, unsigned char kind);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *sym);
};

unsigned long MapOpcode(unsigned long opcode);

struct DpContext {
    unsigned char field_0[0x5c];
    unsigned long flags;            // 0x5c: 0x8000000 while a DP stub is processed
};
extern __declspec(thread) DpContext *tls_dd24;

// Matched in src/p2dpc/stubprocessing.cpp. It stands here too because GoptCanonMbAssign keeps a value in edx across the
// call: the original's compiler had seen that this function leaves edx alone.
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *context = tls_dd24;
    if (context && (context->flags & 0x8000000))
        return 1;
    return 0;
}


// The thread's block. The compiler's state starts 8 bytes into it and is reached through its own address.
struct ThreadState {
    unsigned char field_8[0x123ec];
    int isWvm;                      // 0x123f4 of the block: set for a WVM function
};
struct ThreadBlock {
    unsigned char field_0[8];
    ThreadState state;              // 0x08
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline int IsWvm()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);           // keeps the pointer's own addition, as the original has it
    return state->isWvm;
}

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10197160 forced 0,1,2,3,6,7,8,11,13,14,15,17,18,20,21,22,23,25,9,10,4,24~,19,16/5,12; cse L7 off; reg s281 ecx; reg s287 eax; reg s581 eax
void GoptCanonMbAssign(Tuple *t)
{
    for (;;) {
        int isVolatile = Tuple::HasVolatile(t);
        if (!isVolatile) {
            Tuple *src = t->src;
            if (IsSymOrReg(src) && tagSYM::Read_def(src->sym) && tagSYM::Read_def(src->sym)->opcode == 0x527)
                GoptCanonMbAssign(tagSYM::Read_def(src->sym));
        }
        Tuple::SetKind(t, 0xc);
        t->opcode = MapOpcode((isVolatile != 0) + 0x510);
        unsigned short bits = (unsigned short)t->type.bits;
        int size = bits & 0xfff;
        if (size > 0 && (size == 8 || size <= 2 || size == 4) && !(InDPStubProcessing() && (unsigned short)(bits & 0xfff) == 8) && !IsWvm()) {
            Tuple::ChangeLeafType(t->dst, TupleType(t->dst->type.AsUnsigned()));
            Tuple *dst = t->dst;
            if (IsSymOrReg(dst) && tagSYM::Read_def(dst->sym))
                Tuple::ChangeToReg(dst, dst->sym);
            Tuple::ChangeLeafType(t->src, TupleType(t->src->type.AsUnsigned()));
            Tuple *src = t->src;
            if (IsSymOrReg(src) && tagSYM::Read_def(src->sym))
                Tuple::ChangeToReg(src, src->sym);
            t->type = t->type.AsUnsigned();
        }
        if (isVolatile)
            return;
        Tuple *dst = t->dst;
        if (!IsSymOrReg(dst) || !tagSYM::Read_def(dst->sym))
            return;
        t = Tuple::FindUse(t, 0);
        if (t->opcode != 0x527)
            return;
    }
}
