// Lowering: whether an instruction is a candidate for an aligned load.
#include <stddef.h>
#include "context.h"

class TupleType { public: unsigned bits; };
struct TagSym { char pad[0x30]; unsigned char field_30; };
struct TagRegOperand { char pad[8]; unsigned char field_8; };
struct tagMOD { char pad[0x394]; unsigned flags_394; };

extern "C" unsigned __int64 __fastcall allshl(unsigned __int64, unsigned char);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    void *block;
    unsigned short line, field_22;
    TagSym *sym;                 // 0x24
    TagRegOperand *reg;          // 0x28
    int field_2c;
    Tuple *src, *dst;
    int field_38;
    unsigned char field_3c;      // 0x3c
};

// @ 0x100b2520 forced 0,1,19/2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18
int __fastcall LoIsAlignedLoadCandidate(Tuple *t)
{
    tagMOD *gs = tlsContext.module;
    if (!(gs->flags_394 & 0x10000000))
        return 0;
    if (t->kind == 2) {
        unsigned char n = t->sym->field_30 - 1;
        if ((1i64 << n) < ((unsigned short)t->type.bits & 0xfff))
            return 1;
    }
    if (t->kind == 1 && (!t->reg || t->reg->field_8 == 2)) {
        unsigned char n = t->sym->field_30 - 1;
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
