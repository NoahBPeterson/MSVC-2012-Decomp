// Remaining lur.obj functions. Each is a placeholder awaiting a byte-exact implementation.
#include "lur.h"

// @ 0x101d4180 exact
int __fastcall LurWorthMoving(Tuple *t)
{
    if (!(t->flags & TUPLE_IS_INSTR))
        return 0;
    unsigned char kind = t->kind;
    if (kind == 0x14 || kind == 0x11 || kind == 0xe)
        return 0;
    if ((kind == 0x15 && t->opcode == 0x555) || kind == 0xf)
        return 0;
    if (t->opcode == 0x51b || t->opcode == 0x553)
        return 0;
    if (Tuple::QuerySideEffectHelper(t, 1))
        return 0;
    int op = t->opcode;
    if (op == 0x534 || op == 0x535 || op == 0x50d || op == 0x524 ||
        op == 0x516 || op == 0x53d || op == 0x529)
        return 0;
    return 1;
}
