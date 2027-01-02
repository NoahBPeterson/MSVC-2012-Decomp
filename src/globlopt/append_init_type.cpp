// Appending a block-move initialisation constant to a tuple.

#include "tuple.h"
extern TupleType g_103e7908;

// @ 0x10157dd0 exact
void __fastcall LoptAppendBlockMoveInitType(Tuple *t, TupleType type, unsigned char flag)
{
    Tuple *c = Tuple::MakeIntConst(g_103e7908, type.bits);
    Tuple::AppendSrc(t, c);
    unsigned f = (unsigned)flag << 13;
    c->flags_1c ^= (f ^ c->flags_1c) & 0x2000;
}
