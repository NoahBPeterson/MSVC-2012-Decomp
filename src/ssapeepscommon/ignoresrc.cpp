#include "ssa.h"

// @ 0x1008f170 open 82% layout: the eight register cases share a cold test and the mask test is also cold
int __fastcall SsaIgnoreSrcMd(Tuple *t, Tuple *s)
{
    switch (t->opcode) {
    case 0x16d: {
        Tuple *src = t->src;
        Tuple *n = src->next;
        if (n->kind != 7 || s != src)
            return 0;
        if (n->field_28 == -1 && n->field_2c == -1)
            return 1;
        unsigned short parts = t->type & 0xfff;
        if (parts == 4 && n->field_28 == -1 && n->field_2c == 0)
            return 1;
        if (parts == 2 && n->field_28 == 0xffff && n->field_2c == 0)
            return 1;
        return 0;
    }
    case 0x1ff:
    case 0x21b:
    case 0x2b5:
    case 0x2b6:
    case 0x2b7:
    case 0x3cc:
    case 0x3e8:
    case 0x3e9: {
        Tuple *src = t->src;
        if (src->kind != 1)
            return 0;
        SsaRegister *reg = src->reg;
        if (!reg || reg->kind != 1)
            return 0;
        Tuple *second = src->next;
        if (second->kind != 1)
            return 0;
        SsaRegister *reg2 = second->reg;
        if (!reg2 || reg2->kind != 1)
            return 0;
        if (reg->number != reg2->number)
            return 0;
        return s == src || s == second;
    }
    default:
        return 0;
    }
}
