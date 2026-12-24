// optimize.obj: a double intrinsic whose operands are all widened floats, and whose result is narrowed again,
// becomes the float intrinsic on the floats.
// build: ltcg
#include "accessors.h"

class Tuple;

class TupleType {
public:
    unsigned bits;
};
// Declared as an array so that c2 takes a store through a pointer to be able to change it: the original reads it
// again after every such store, and does not keep it in a register across the first loop.
extern TupleType g_103e81fc[];                            // the single-precision type

struct OptSym {
    TupleType type;                                     // 0x00
    char field_4[0x14];
    Tuple *def;                                         // 0x18
    char field_1c[8];
    int width;                                          // 0x24
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    int field_1c;
    unsigned short line;                                // 0x20
    unsigned short field_22;
    OptSym *sym;                                        // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    char field_38[0x10];
    unsigned short intrinsic;                           // 0x48

    static Tuple *FindUse(Tuple *t, Tuple **out);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static void Remove(Tuple *t, int);
    static void Free(Tuple *t);
};

unsigned short OptDemotedIntrinsicNum(Tuple *t);
unsigned long MapOpcode(unsigned long opcode);

// tuple.obj's body: the link knows that it does not read its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

CHECKED_READ(sym)
CHECKED_READ(def)

// A register operand (kinds 1 and 2); the mask is kept as a value.
static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    __assume((unsigned)mask <= 6);
    return mask;
}

enum { OP_CVT_DOUBLE = 0x514, OP_CVT_SINGLE = 0x510 };

// @ 0x101dd6a0 open 90% regalloc: left are the late register pushes (shrinkwrap:off removes them), eax for ecx after FindUse (reg forces it), the first loop's compare (the original loads the operand's type and compares the global in memory; ours the reverse) and the order of two loads before the second MapOpcode store
void OptEliminateFloatIntrinCvts(Tuple *t)
{
    unsigned short num = OptDemotedIntrinsicNum(t);
    if (!num)
        return;
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next) {
        Tuple *operand = leaf->sym->def->src;
        if (!IsReg(operand) || !Read_def(Read_sym(operand)))
            return;
        Tuple *cvt = Read_def(Read_sym(operand));
        if (cvt->opcode != OP_CVT_DOUBLE || cvt->src->type.bits != g_103e81fc[0].bits)
            return;
    }
    Tuple *result = t->dst;
    if (!result || !IsReg(result) || !Read_def(Read_sym(result)))
        return;
    Tuple *use;
    Tuple *narrow = Tuple::FindUse(t, &use);
    if (narrow->opcode != OP_CVT_DOUBLE || narrow->type.bits != g_103e81fc[0].bits)
        return;
    result->type = g_103e81fc[0];
    result->sym->type = g_103e81fc[0];
    result->sym->width = 4;
    use->type = g_103e81fc[0];
    narrow->opcode = MapOpcode(OP_CVT_SINGLE);
    t->type = g_103e81fc[0];
    t->intrinsic = num;
    for (leaf = t->src; leaf; leaf = leaf->next) {
        Tuple *def = leaf->sym->def;
        Tuple *cvt = def->src->sym->def;
        Tuple::ReplaceSrc(def, def->src, cvt->src);
        Tuple::Remove(cvt, 0);
        def->type = g_103e81fc[0];
        def->dst->type = g_103e81fc[0];
        leaf->type = g_103e81fc[0];
        leaf->sym->type = g_103e81fc[0];
        leaf->sym->width = 4;
    }
}
