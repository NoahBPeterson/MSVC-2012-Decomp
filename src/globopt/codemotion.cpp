// Intersect the available expressions at the block's incoming edges, then
// move loop invariants. The header takes only edges from its own loop.
#include "tuple.h"

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
};
struct tagBLOCK {
    char field_0[8];
    tagARC *incoming;
    char field_c[0xc];
    unsigned flags;
    Tuple *marker;
    Tuple *last;
    char field_24[0x38];
    tagBV *availIn;
    tagBV *availOut;
    char field_64[0x48];
    struct tagNATURALLOOP *naturalLoop;
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[0x48];
    unsigned firstLine;
};
struct LoopState {
    char field_0[0xdcb0];
    unsigned absoluteLine;
    char field_dcb4[8];
    unsigned line;
    char field_dcc0[0x148];
    tagBV *available;
    char field_de0c[0x34];
    Tuple *next;
    char field_de44[0xc];
    unsigned char emptyBlock;
};
extern __declspec(thread) LoopState tls_0;

void SbvCopy(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned char LoptBlockDominatesAllExits(tagBLOCK *, tagLOOP *);
Tuple *GoptInvariantCodeMotion(Tuple *, tagLOOP *, unsigned char);
void GoptUpdateAvail(Tuple *, int);

// @ 0x1015c650 forced 0,1,16,17,18,19,20,2,3,4,10,11,12,13,14,15,5,6,7,9,21,25,26,27,22,23,24,28,29,8; counts entry=1000 L3#1=990/10 bi@17.0=0:0:0 fill; speed off; prio _block$1 first; reg t370 edx; reg t390 eax; reg t383 edx
void GoptCodeMotionBlock(tagBLOCK *block, tagLOOP *loop, tagFUNC *fn)
{
    tagARC *edge = block->incoming;
    if (loop->first == block) {
        // A loop header has at least one back edge, so this loop always finds one.
        for (; edge; edge = edge->nextIn) {
            if (block->naturalLoop == edge->source->naturalLoop) {
                SbvCopy(block->availIn, edge->source->availOut);
                break;
            }
        }
        for (edge = edge->nextIn; edge; edge = edge->nextIn)
            if (block->naturalLoop == edge->source->naturalLoop)
                SbvAnd(block->availIn, edge->source->availOut);
    } else if (edge && !(block->flags & 0x100000)) {
        SbvCopy(block->availIn, edge->source->availOut);
        for (edge = edge->nextIn; edge; edge = edge->nextIn)
            SbvAnd(block->availIn, edge->source->availOut);
    }

    tls_0.available = block->availOut;
    SbvCopy(tls_0.available, block->availIn);
    unsigned char dominates = LoptBlockDominatesAllExits(block, loop);
    Tuple *end = block->last;
    bool checkEmpty = false;
    for (Tuple *t = block->marker->next; t != end; t = tls_0.next) {
        // Moving the instruction may change the tuple chain.
        tls_0.next = t->next;
        if (t->flags & TUPLE_IS_INSTR) {
            tls_0.line = t->line;
            if (t->line)
                tls_0.absoluteLine = t->line + fn->firstLine;
            if (t->kind == 0xc)
                checkEmpty = true;
            Tuple *moved = GoptInvariantCodeMotion(t, loop, dominates);
            if (moved)
                GoptUpdateAvail(moved, 0);
        }
    }
    if (checkEmpty && !Tuple::FindNextOp(block->marker))
        tls_0.emptyBlock = 1;
}
