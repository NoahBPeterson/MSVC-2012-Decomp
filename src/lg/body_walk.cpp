#include "symbol.h"
#include "tuple.h"

struct tagLOOP;
struct tagARC {
    tagARC *nextOutgoing, *nextIncoming;
    tagBLOCK *source, *sink;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *incoming;
    char field_c[0xc];
    unsigned flags;
    Tuple *marker, *end;
    char field_24[0x88];
    tagLOOP *loop;
    char field_b0[8];
    int number;
};
struct tagLOOP {
    char field_0[0xc];
    tagBLOCK *header;
    int field_10;
    tagBLOCK *first, *last;
    char field_1c[0x30];
    unsigned flags;
};

// @ 0x10198360 exact
void LgMarkNRFLoopBody(tagLOOP *loop, tagBLOCK *first, tagBLOCK *last, tagBLOCK *block)
{
    if (block->loop == loop || block->number < first->number || block->number > last->number)
        return;
    block->loop = loop;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming)
        LgMarkNRFLoopBody(loop, first, last, arc->source);
}

// @ 0x10086130 forced 0,2,3,4,5,10,6,8,1,12,11,7,9
int LgB1ReachesB2Search(tagBLOCK *first, tagBLOCK *last, tagBLOCK *block)
{
    if (block == first)
        return 1;
    if ((block->flags & 1) || block->number < first->number || block->number > last->number)
        return 0;
    block->flags |= 1;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming) {
        tagBLOCK *pred = arc->source;
        if (pred->loop && pred == pred->loop->header)
            continue;
        if (LgB1ReachesB2Search(first, last, pred))
            return 1;
    }
    return 0;
}

// @ 0x10197380 forced 0,1,2,10,11,12,13,14,15,16,3,4,5,6,7,8,9,17,18,20,21,19
void LgFindTryInLoop(tagLOOP *loop)
{
    tagBLOCK *after = loop->last->next;
    for (tagBLOCK *b = loop->first; b != after; b = b->next) {
        for (Tuple *t = b->marker->next; t != b->end; t = t->next) {
            switch (t->opcode) {
            case 0x54b: case 0x54d: case 0x54f: case 0x551: case 0x578:
                loop->flags |= 4;
                return;
            }
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                if (dst->kind == KIND_REG &&
                    ((dst->operandFlags & 0x2000) || (dst->sym->equiv->flags_a & 1))) {
                    loop->flags |= 4;
                    return;
                }
            }
        }
    }
}
