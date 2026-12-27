// Clears ((bool &)tlsContext.foldReturns) unless what a returning block returns is a constant along every arc into the block (not necessarily the
// same one).
#include "tuple.h"
#include "context.h"

struct tagBV;

struct tagARC {
    tagARC *nextOut;                        // +00
    tagARC *nextIn;                         // +04
    tagBLOCK *source;                       // +08
    tagBLOCK *destination;                  // +0c
};

struct tagBLOCK {
    tagBLOCK *next;                         // +00
    tagBLOCK *prev;                         // +04
    tagARC *incoming;                       // +08
    tagARC *outgoing;                       // +0c
    char field_10[0xc];
    Tuple *marker;                          // +1c
    Tuple *last;                            // +20
    char field_24[0x30];
    tagBV *availOut;                        // +54
};

unsigned char GoptCopyPropagation(Tuple *t);
int ItfKilledInRange(Tuple *first, Tuple *last, Tuple *value);

enum { KIND_RETURN = 0xf, KIND_BRANCH = 0x11 };

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int ConstKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

// @ 0x101c3140 forced reg _ret$1 esi
void GoptConstantReturnBlk(tagBLOCK *blk, tagFUNC *)
{
    Tuple *ret = Tuple::FindPrevLabelOrInstrBB(blk->last);
    if (!ret)
        return;
    if (ret->kind == KIND_BRANCH && !ret->field_3c) {
        unsigned op = ret->opcode;
        if (op != 0x54d && (op <= 0x5bb || IsBranchOpcode(op)))
            ret = Tuple::FindPrevLabelOrInstrBB(ret);
    }
    if (!ret || ret->kind != KIND_RETURN)
        return;
    Tuple *value = ret->src;
    if (ConstKindMask(value))
        return;
    if (value->type.BaseType() == 6 || value->type.BaseType() == 7 || ItfKilledInRange(blk->marker, ret->prev, value)) {
        ((bool &)tlsContext.foldReturns) = false;
        return;
    }
    for (tagARC *arc = blk->incoming; arc; arc = arc->nextIn) {
        tlsContext.available = arc->source->availOut;
        Tuple *copy = Tuple::MakeTmpUnary(0x510, value->type, value, 0, 0);
        if (!GoptCopyPropagation(copy) || !((1 << copy->src->kind) & 0x180)) {
            Tuple::Free(copy);
            ((bool &)tlsContext.foldReturns) = false;
            return;
        }
        Tuple::Free(copy);
    }
}
