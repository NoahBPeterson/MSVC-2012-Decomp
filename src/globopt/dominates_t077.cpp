// build: ltcg /Ob1
// Whether one instruction dominates another, using the dominator bit vectors on blocks.
#include "block.h"
class Tuple;
struct tagBV;
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)


struct Ref {
    char pad_0[4];
    tagBLOCK *block;                        // 4
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 4
    int opcode;                             // 8
    unsigned char kind;                     // 0xc
    char pad_d[0xb];
    Tuple *prev;                            // 0x18
    char pad_1c[0xc];
    union { Ref *reg; tagBLOCK *block; };   // 0x28
    static tagBLOCK *FindBlock(Tuple *);
};

enum { KIND_BLOCK = 0x19 };

tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return t->block;
        t = t->prev;
    } while (t);
    return 0;
}

// @ 0x1015a960 forced 0,1,2,3,4,6,7,9,10,11,5,12,8; shrinkwrap off
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b)
{
    Tuple *p = a;
    if (!p)
        return 0;
    do {
        unsigned char kind = p->kind;
        _ReadWriteBarrier(); // Separate the load from the block test.
        if (kind == KIND_BLOCK)
            break;
        if (p == b)
            return 1;
        p = p->next;
    } while (p);
    if (!p)
        return 0;
    tagBLOCK *ab;
    if (p->reg)
        ab = p->reg->block;
    else
        ab = Tuple::FindBlock(a);
    tagBLOCK *bb = Tuple::FindBlock(b);
    if (FbvTestBit(bb->bv_9c, ab->number) && ab != bb)
        return 1;
    return 0;
}
