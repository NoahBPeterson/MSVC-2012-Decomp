// Recursively pushes short-conversion operations down through operand trees.
#include "tuple.h"

Tuple *__fastcall OptPushShortConvert(Tuple *t, Tuple *parent);

// @ 0x101b07d0 forced 0,6,1,2,4,5,3; frame align pad; shrinkwrap off
Tuple *__fastcall OptPushShortConvertWayDown(Tuple *t, Tuple *parent)
{
    Tuple *res = OptPushShortConvert(t, parent);
    if ((1 << res->kind) & 0xffe)
        return res;
    for (Tuple *s = res->src; s; ) {
        Tuple *next = s->next;
        if (s->opcode == 0x514)
            OptPushShortConvertWayDown(s, res);
        s = next;
    }
    return res;
}
