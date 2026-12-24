#include "accessors.h"

struct tagSYMBOL {
    char pad[0x20];
    unsigned number;                 // +0x20
};

struct tagSYM {
    char pad[8];
    unsigned char opcode;            // +8
    char pad2[3];
    tagSYMBOL *sym;                  // +0xc
    char field_10[0x10];
    unsigned number;                 // +0x20
};

class Tuple {
public:
    void *vtable;                    // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    unsigned char kind;     // 0x0c
    char pad[3];
    unsigned type;                   // 0x10
    char pad2[0x14];
    tagSYM *reg;                     // 0x28
    char pad3[4];
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34

    static Tuple *__fastcall FindNextInstrBB(Tuple *t);
    static void __fastcall MoveBefore(Tuple *t, Tuple *before);
};

CHECKED_READ(reg)
CHECKED_READ(kind)

static __forceinline int is_reg_operand(Tuple *t)
{
    return t->kind == 1 && Read_reg(t) && Read_reg(t)->opcode == 1;
}

// The adjacent instruction must write outside registers 9 through 16.
// @ 0x10076110 open 93% layout: the original shares the destination test between both opcode cases
int __fastcall PpSsaSwapMovs(Tuple *t)
{
    Tuple *dst = t->dst;
    if (!is_reg_operand(dst) || Read_kind(t->src) != 7)
        return 0;
    if ((unsigned short)(t->type & 0xfff) < 4)
        return 0;
    tagSYMBOL *reg = dst->reg->sym;
    if (reg->number < 9 || reg->number > 0x10)
        return 0;
    Tuple *next = Tuple::FindNextInstrBB(t);
    if (!next)
        return 0;
    if (next->opcode == 0x13b) {
        if (Read_kind(next->src) != 7 || (unsigned short)(next->type & 0xfff) < 4)
            return 0;
    } else if (next->opcode == 0x2b5) {
        Tuple *s = next->src;
        if (!is_reg_operand(s) || !is_reg_operand(s->next) ||
            s->reg->number != s->next->reg->number)
            return 0;
    } else {
        return 0;
    }
    if (!is_reg_operand(next->dst))
        return 0;
    tagSYMBOL *other = next->dst->reg->sym;
    if (other->number >= 9 && other->number <= 0x10)
        return 0;
    Tuple::MoveBefore(t, next);
    return 1;
}
