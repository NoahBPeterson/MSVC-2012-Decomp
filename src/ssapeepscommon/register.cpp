#include "ssa.h"
#include "symbol.h"

// The two-source cases permit only the second operand, and only if
// replacing it would not separate two uses of the same register.
// @ 0x100756b0 forced 0,3,4,5,12,13,14,15,16,1,2,24,25,26,27,28,29,6,7,8,9,21,10,23,11,39,36,37,42,43,44,47,48,49,50,38,19,17,45,46,20~,30,31,32,33,34,35,18,40,41/22~; speed off; counts entry=100000 fill v@1=1:20,2:20,4:20,6:20,7:20,8:20,10:20,12:20,14:20,16:20,18:20,20:20,22:20,24:20,26:20,28:20,30:20,32:20,34:20,36:20,38:20,40:20,41:20,42:20,43:20,44:20,46:20,48:20,50:20,51:20,52:900,53:20,54:20,56:20,58:20,59:20,60:20,62:20,64:20,66:20,67:20,68:20,69:20,70:20,71:20,72:20,74:20,75:20,76:20,77:20; cse L17#6 off
int __fastcall PpSsaCanReplaceByAnotherRegister(Tuple *t, Tuple *reg)
{
    if ((unsigned)reg->block_ptr & 0x80)
        return 0;
    switch (t->opcode_u32) {
    case 2:
    case 3:
    case 0xa:
    case 0xf5:
    case 0x16d:
    case 0x21b:
    case 0x29e:
    case 0x2b5: {
        Tuple *s = t->src;
        if ((volatile unsigned char &)s->kind == 1 && s->reg && s->reg->kind == 1) {
            Tuple *n = s->next;
            if ((volatile unsigned char &)n->kind == 1 && n->reg && n->reg->kind == 1 &&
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
        if ((volatile unsigned char &)dst->kind == 6 && dst->opcode_u32 == 0x504)
            return 0;
        Tuple *src = t->src;
        if ((volatile unsigned char &)src->kind == 6 && src->opcode_u32 == 0x504)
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
