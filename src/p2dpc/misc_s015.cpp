// Assorted DPC emitter queries.
#include "block.h"
#include "fleet/tuple_s015.h"

struct tagLOOP {
    char field_0[8];
    tagLOOP *next;
};


class DPCCodeEmitter {
protected:
    static int __fastcall InLoopNest(tagLOOP *loop, tagBLOCK *block);
    static Tuple *__fastcall GetLastInstrTup(tagBLOCK *block);
    static unsigned int __fastcall GetMathOpPtrToSize(Tuple *t);
    static int __fastcall IsTuplePtr(Tuple *t);
};


// (also written as 0x102343e0 in src/p2dpc/loops.cpp, exact there; that one counts)
int __fastcall DPCCodeEmitter::InLoopNest(tagLOOP *loop, tagBLOCK *block)
{
    for (tagLOOP *l = block->loops; l; l = l->next) {
        if (l == loop)
            return 1;
    }
    return 0;
}

// @ 0x10234180 exact
Tuple *__fastcall DPCCodeEmitter::GetLastInstrTup(tagBLOCK *block)
{
    Tuple *t = *(Tuple **)((char *)block + 0x20);
    Tuple *result = 0;
    while ((t = t->prev) != *(Tuple **)((char *)block + 0x1c)) {
        if (t->flags & TUPLE_IS_INSTR) {
            result = t;
            break;
        }
    }
    return result;
}

struct tagOpInfo {
    char pad[0x50];
    unsigned char field_50;
};

// @ 0x10234b10 exact
int __fastcall DPCCodeEmitter::IsTuplePtr(Tuple *t)
{
    int result = 1;
    if (((1 << t->kind) & 6) == 0 || (((tagOpInfo *)t->field_24)->field_50 & 1) == 0) {
        if (t->kind != 3)
            result = 0;
    }
    return result;
}
