#include <stddef.h>
#include "context.h"

// A register operand's SSA record.
struct SsaRegister {
    char field_0[8];
    unsigned char opcode;           // +8
    char field_9[3];
    char field_c[0x14];
    unsigned number;                // +0x20
};

struct tagFUNC {
    char field_0[0x58];
    void *def_number;               // +0x58
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    char field_d[0x1b];
    SsaRegister *volatile reg;      // 0x28: reloaded after the barrier check
    char field_2c[4];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

// @ 0x101a4460 forced 0,1,2,3,4,7,8,5,6
int __fastcall PpSsaMdCanDelete(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!dst || dst->kind != 1)
        return 1;
    SsaRegister *reg = dst->reg;
    if (!reg || reg->opcode != 1)
        return 1;
    void *q = tlsContext.func->def_number;
    if (q && dst->reg->number == (unsigned)q)
        return 0;
    return 1;
}
