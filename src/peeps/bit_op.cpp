// Turning a logical operation with a single-bit constant into the operation on the bit's number.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "peep_types.h"
#include "context.h"

CHECKED_READ(next)

extern TupleType g_103fa82c;                     // the type of the bit's number
struct RegisterSym { char field_0[0x64]; };

enum { REG_FLAGS = 0x161 };

// volatile, and the assumption: the original reads the kind into a register before it compares it.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char kind = *(const volatile unsigned char *)&t->kind;
    __assume(kind <= 0x1f);
    return kind;
}

static __forceinline unsigned short SizeOf(unsigned short type)
{
    return type & 0xfff;
}

// @ 0x10196070 forced 0,3,4,1,2,5,6,7,16,8,9,10,11,12,13,14,15,18,19,20,21,23,24,25,22,17; speed off; frame align pad; cse L13#1 off; counts entry=1000 bi@69.0=0:0:0 fill
void PpBitOp(Tuple *t, unsigned long opcode)
{
    if (tlsContext.favorSpeed && KindOf(t->src) != KIND_REG)
        return;
    Tuple *src = t->src;
    if (KindOf(src->next) != KIND_CONST)
        return;
    unsigned type = *(unsigned short *)&t->type;
    if (SizeOf(type) < 4)
        return;
    unsigned __int64 value = Read_next(src)->constValue;
    if (opcode == 0x14) {
        value = ~value;
        if (SizeOf(type) == 4)
            value &= 0xffffffff;
    }
    if (!IsPowerOf2(value))
        return;
    int bit = 0;
    while (value >>= 1)
        bit++;
    // The short forms take the smaller constants.
    if (bit < 7)
        return;
    if (t->dst->next) {
        for (Tuple *user = t->next; user->kind != KIND_BLOCK && user->kind != KIND_LABEL; user = user->next) {
            if (!(user->flags & 1))
                continue;
            if (Tuple::FindSrcRegInterf(user, (tagSYM *)&((RegisterSym *&)tlsContext.registers)[REG_FLAGS]))
                return;
            if (Tuple::FindDstRegInterf(user, (tagSYM *)&((RegisterSym *&)tlsContext.registers)[REG_FLAGS]))
                break;
        }
    }
    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(g_103fa82c, bit));
    t->opcode = MapOpcode(opcode);
}
