// Turning a logical operation with a single-bit constant into the operation on the bit's number.
#include "peep_types.h"

CHECKED_READ(src)
CHECKED_READ(next)
CHECKED_READ(kind)

extern TupleType g_103fa82c;                     // the type of the bit's number
extern __declspec(thread) int tls_dd08;
struct RegisterSym { char field_0[0x64]; };
extern __declspec(thread) RegisterSym *tls_113f4;     // the registers

enum { REG_FLAGS = 0x161 };

// @ 0x10196070 open 87% other: rewritten from the listing, being refined
void PpBitOp(Tuple *t, unsigned long opcode)
{
    if (tls_dd08) {
        unsigned char kind = t->src->kind;
        __assume(kind <= 0x1f);
        if (kind != KIND_REG)
            return;
    }
    Tuple *src = t->src;
    unsigned char kind = Read_next(src)->kind;
    __assume(kind <= 0x1f);
    if (kind != KIND_CONST)
        return;
    unsigned short type = (unsigned short)t->type.bits;
    if ((unsigned short)(type & 0xfff) < 4)
        return;
    unsigned __int64 value = Read_next(src)->Value();
    if (opcode == 0x14) {
        value = ~value;
        if ((unsigned short)(type & 0xfff) == 4)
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
            if (Tuple::FindSrcRegInterf(user, (tagSYM *)&tls_113f4[REG_FLAGS]))
                return;
            if (Tuple::FindDstRegInterf(user, (tagSYM *)&tls_113f4[REG_FLAGS]))
                break;
        }
    }
    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(g_103fa82c, bit));
    t->opcode = MapOpcode(opcode);
}
