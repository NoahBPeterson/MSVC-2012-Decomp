// Marking the tuples of an outlined region volatile.
#include "tuple.h"

#pragma pack(push, 1)
struct VolTuple {
    char pad_0[4];
    VolTuple *next;
    char pad_8[4];
    unsigned char opcode;
    unsigned char flags;
    char pad_e[0xe];
    int field_1c;
    char pad_20[4];
    int field_24;
    char pad_28[0xc];
    VolTuple *dst;
};

struct VolBlock {
    char pad_0[8];
    unsigned char kind;
};
#pragma pack(pop)

// @ 0x101def90 forced 0,9,1,2,3,4,5,6,7,8,10; frame align pad
void __fastcall OtlMakeVolatile(Tuple *ta, Tuple *tb)
{
    VolTuple *a = (VolTuple *)ta;
    VolTuple *b = (VolTuple *)tb;
    VolTuple *outer = a;
    VolTuple *inner = 0;
    for (;;) {
        if (outer == b->next)
            break;
        if (outer->flags & 1) {
            inner = outer->dst;
            while (inner) {
                VolBlock *blk = (VolBlock *)inner->field_24;
                if (((1 << inner->opcode) & 6) == 0 || blk->kind != 3) {
                    inner->field_1c |= 0x100;
                    Tuple::Volatilize((Tuple *)outer, 1);
                }
                inner = inner->next;
            }
        }
        outer = outer->next;
    }
}
