// optimize.obj: a double intrinsic whose operands are all widened floats, and whose result is narrowed again,
// becomes the float intrinsic on the floats.
// build: ltcg
#include "accessors.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;

class TupleType {
public:
    unsigned bits;
};
extern TupleType g_103e81fc;                              // the single-precision type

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

// @ 0x101dd6a0 forced frame align pad; reg _leaf$1 edi; reg ?g_103e81fc@@3VTupleType@@A$1 ecx; reg t390 ecx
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
        if (cvt->opcode != OP_CVT_DOUBLE || cvt->src->type.bits != g_103e81fc.bits)
            return;
        // No code. Without it c2 takes the type for the same in every round and loads it into a register for the
        // compare; the original compares with it in memory.
        _ReadWriteBarrier();
    }
    Tuple *result = t->dst;
    if (!result || !IsReg(result) || !Read_def(Read_sym(result)))
        return;
    Tuple *use;
    Tuple *narrow = Tuple::FindUse(t, &use);
    if (narrow->opcode != OP_CVT_DOUBLE || narrow->type.bits != g_103e81fc.bits)
        return;
    result->type = g_103e81fc;
    _ReadWriteBarrier();                                // the original reads the type again for every store
    result->sym->type = g_103e81fc;
    result->sym->width = 4;
    Tuple *user = use;
    _ReadWriteBarrier();                                // the original reads `use` before the type
    user->type = g_103e81fc;
    narrow->opcode = MapOpcode(OP_CVT_SINGLE);
    t->type = g_103e81fc;
    t->intrinsic = num;
    for (leaf = t->src; leaf; leaf = leaf->next) {
        Tuple *def = leaf->sym->def;
        Tuple *cvt = def->src->sym->def;
        Tuple::ReplaceSrc(def, def->src, cvt->src);
        Tuple::Remove(cvt, 0);
        Tuple *dst = def->dst;
        def->type = g_103e81fc;
        _ReadWriteBarrier();
        dst->type = g_103e81fc;
        _ReadWriteBarrier();
        OptSym *sym = leaf->sym;
        leaf->type = g_103e81fc;
        _ReadWriteBarrier();
        sym->type = g_103e81fc;
        leaf->sym->width = 4;
    }
}
