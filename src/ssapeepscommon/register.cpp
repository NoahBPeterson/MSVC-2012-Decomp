#include "ssa.h"

// The two-source cases permit only the second operand, and only if
// replacing it would not separate two uses of the same register.
// @ 0x100756b0 open 95% layout: the second 0x504 operand check is cold in the original
int __fastcall PpSsaCanReplaceByAnotherRegister(Tuple *t, Tuple *reg)
{
    if ((unsigned)reg->block & 0x80)
        return 0;
    switch (t->opcode) {
    case 2:
    case 3:
    case 0xa:
    case 0xf5:
    case 0x16d:
    case 0x21b:
    case 0x29e:
    case 0x2b5: {
        Tuple *s = t->src;
        if (s->kind == 1 && s->reg && s->reg->kind == 1) {
            Tuple *n = s->next;
            if (n->kind == 1 && n->reg && n->reg->kind == 1 &&
                s->reg->number == n->reg->number)
                return 0;
        }
        return reg == s->next;
    }
    case 0x22: case 0x23: case 0x24: case 0x25:
    case 0x26: case 0x27: case 0x28: case 0x29:
    case 0x2a: case 0x2b: case 0x2c: case 0x2d:
    case 0x2e: case 0x2f: case 0x30: case 0x31:
    case 0x76:
    case 0xf3:
    case 0xf4:
    case 0x163:
        return reg == t->src;
    case 0x13b:
    case 0x161: {
        Tuple *dst = t->dst;
        if (dst->kind == 6 && dst->opcode == 0x504)
            return 0;
        Tuple *src = t->src;
        if (src->kind == 6 && src->opcode == 0x504)
            return 0;
        return 1;
    }
    case 0x32:
    case 0xf6:
    case 0x15b:
    case 0x15c:
    case 0x15d:
    case 0x160:
    case 0x162:
    case 0x2a4:
        return 1;
    default:
        return 0;
    }
}
