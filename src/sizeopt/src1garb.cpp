// Whether an instruction leaves garbage in the high half of its first source: a conversion to a smaller type
// leaves (8 - the size) * 8 bits, an instruction of opcode 0x531 with a constant for its second source adds
// them to the constant's own high zeros, and one of opcode 0x537 with a register or constant destination leaves
// the difference between the destination's byte at +0x39 and the constant.
#include "tuple.h"
#include "symbol.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern int __fastcall SzoLeafHiZero(Tuple *);

enum { OPCODE_CONVERT = 0x514, OPCODE_0x531 = 0x531, OPCODE_0x537 = 0x537, KIND_CONST_INT = 7 };

// The bit of the tuple's kind in 6 (the register and constant kinds), as a mask that is tested.
static __forceinline unsigned regKindMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The barriers retain the original's separate kind, definition, comparison and
// result reads. In particular the result reloads the count through src->next.
// @ 0x10142ff0 forced 0,1,4,5,17,18,6,7,8,9,10,11,12,13,14,15,16,2/3; prio t first; prio low 2; reg t edx; reg low edi; reg dst esi; prio amount 3
int __fastcall SzoInstrSrc1HiGarb(Tuple *t)
{
    unsigned short low = (unsigned short)t->type.bits;
    if ((low & 0xfff) > 8)
        return 0;
    unsigned opcode = t->opcode;
    if (opcode == OPCODE_CONVERT && (low & 0xfff) < ((unsigned short)t->src->type.bits & 0xfff))
        return (8 - (low & 0xfff)) * 8;
    Tuple *src = t->src;
    if (!src || !src->next)
        return 0;
    _ReadWriteBarrier();
    unsigned char kind = src->next->kind;
    _ReadWriteBarrier();
    if (kind != KIND_CONST_INT)
        return 0;
    switch (opcode) {
    case OPCODE_0x531:
        return SzoLeafHiZero(src->next) + (8 - (low & 0xfff)) * 8;
    case OPCODE_0x537: {
        Tuple *dst = t->dst;
        if (!regKindMask(dst) || !dst->sym->definition_p)
            return 0;
        _ReadWriteBarrier();
        Tuple *amount = src->next;
        if (*(long long *)&amount->field_28 >= 0) {
            tagSYM *sym = dst->sym;
            int count = amount->field_28;
            _ReadWriteBarrier();
            if (sym->field_39 > count) {
                _ReadWriteBarrier();
                return sym->field_39 - src->next->field_28;
            }
        }
        break;
    }
    }
    return 0;
}
