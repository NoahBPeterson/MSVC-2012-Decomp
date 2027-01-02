// Lowering: whether an instruction is a candidate for an aligned load.
#include "module.h"
#include <stddef.h>
#include "context.h"
#include "tuple.h"
#include "symbol.h"

extern "C" unsigned __int64 __fastcall allshl(unsigned __int64, unsigned char);

// @ 0x100b2520 forced 0,1,19/2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18
int __fastcall LoIsAlignedLoadCandidate(Tuple *t)
{
    tagMOD *gs = tlsContext.module;
    if (!(gs->flags_394 & 0x10000000))
        return 0;
    if (t->kind == 2) {
        unsigned char n = (unsigned char)t->sym->field_30 - 1;
        if ((1i64 << n) < ((unsigned short)t->type.bits & 0xfff))
            return 1;
    }
    if (t->kind == 1 && (!t->reg || (unsigned char)t->reg->field_8 == 2)) {
        unsigned char n = (unsigned char)t->sym->field_30 - 1;
        if ((1i64 << n) < ((unsigned short)t->type.bits & 0xfff))
            return 1;
    }
    if ((1u << t->kind) & 0x60) {
        unsigned char n = t->field_3c - 1;
        if ((1i64 << n) < ((unsigned short)t->type.bits & 0xfff))
            return 1;
    }
    return 0;
}
