// LoMdSrcMustBeReg (lower.obj): whether source number `n` of an instruction has to be in a register. The table at
// the thread's front-end data, 11 bytes per opcode (3 entries for a source that is not a constant, then 3 for a
// constant, indexed by the source's number), says: 0 always; 1 when the first destination is not a register; 2 when
// the first source is not; 3 never; 4 by the kind of the source (3 or 4); 5 by the opcode; 6 when the second source is
// not a register.
#include "tuple.h"
#include "operandrules.h"

// The bit of `kind` in a set of kinds. The assertion after the last step keeps the whole computation in one byte.
static __forceinline unsigned char KindIn(unsigned char kind, unsigned char set)
{
    unsigned char bit = 1 << kind;
    bit = bit & set;
    __assume(bit <= set);
    return bit;
}

// @ 0x101449e0 forced 0,2,3,4,5,25,31,32,30,27,28,29,6,7,9,10,15,16,18,1,8,17,24,26/11,12,13,14,19,20,21,22,23
unsigned char __fastcall LoMdSrcMustBeReg(Tuple *t, Tuple *src, int n)
{
    int opcode = t->opcode;
    if (n > 2)
        return 0;
    unsigned char kind = src->kind;
    switch ((&g_10006908[opcode].constantSource[0])[(kind != 7) * 3 + n]) {
    case 0:
        return 1;
    case 1:
        return t->dst->kind != 1;
    case 2:
        return t->src->kind != 1;
    case 3:
        return 0;
    case 4:
        return KindIn(kind, 0x18);
    case 5:
        switch (opcode) {
        case 0x13e: {
            Tuple *d = t->dst;
            if (d->kind == 1 && ((1u << ((d->type.bits >> 12) & 0x1f)) & 0x1e))
                return 1;
            return d->kind != 1;
        }
        case 0xf8:
        case 0x170:
            return n != 0 || kind != 7 || src->field_28 >= 0x100;
        default: {
            Tuple *s2 = t->src->next;
            unsigned char must = 1;
            if (s2->kind == 1 || (*(unsigned short *)&s2->type.bits & 0xfff) == 4)
                must = 0;
            return must;
        }
        }
    default:
        return t->src->next->kind != 1;
    }
}
