// Loop trees are sibling lists. Transform nested loops before their parents.
#include "tuple.h"
#include "context.h"

struct tagLOOP;
struct tagARC {
    tagARC *nextOutgoing;
    tagARC *nextIncoming;
    tagBLOCK *source;
    tagBLOCK *sink;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[0x10];
    Tuple *end;
    char field_24[0x88];
    tagLOOP *loop;
    char field_b0[8];
    int number;
    unsigned short field_bc;
    unsigned short loopDepth;
};

struct LoopExit {
    tagBLOCK *block;
    LoopExit *next;
    unsigned field_8;
};

struct tagLOOP {
    tagLOOP *next;
    tagLOOP *nested;
    tagLOOP *parent;
    tagBLOCK *landingPad;
    tagBLOCK *field_10;
    tagBLOCK *header;
    tagBLOCK *latch;
    char field_1c[8];
    LoopExit *exits;
};
struct FlowGraph { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};

int LgRemoveBreakBlocks1(tagLOOP *, tagFUNC *);
int LgMakeSinkPad1(tagLOOP *, tagFUNC *);
int LgMakeLandingPad1(tagLOOP *, tagFUNC *);
int LgZtripTest1(tagLOOP *, tagFUNC *);
void LgReexamineZtripTestFlags1(tagLOOP *);
void LgFindExitBlocks1(tagLOOP *, tagFUNC *, int);
char *getmem(unsigned, unsigned);
tagBLOCK *FgJumpInvert(tagBLOCK *, tagFUNC *);
Tuple *FgIsTransferTarget(Tuple *, Tuple *);
void FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);

// @ 0x1004a510 exact
int LgRemoveBreakBlocks(tagLOOP *loop, tagFUNC *func)
{
    int changed = 0;
    for (; loop; loop = loop->next) {
        changed |= LgRemoveBreakBlocks(loop->nested, func);
        changed |= LgRemoveBreakBlocks1(loop, func);
    }
    return changed;
}

// @ 0x10106ab0 exact
int LgMakeSinkPad(tagLOOP *loop, tagFUNC *func)
{
    int changed = 0;
    for (; loop; loop = loop->next) {
        changed |= LgMakeSinkPad(loop->nested, func);
        changed |= LgMakeSinkPad1(loop, func);
    }
    return changed;
}

// @ 0x10106400 forced frame align on
int LgMakeLandingPad(tagLOOP *loop, tagFUNC *func)
{
    int changed = 0;
    for (; loop; loop = loop->next) {
        changed |= LgMakeLandingPad(loop->nested, func);
        changed |= LgMakeLandingPad1(loop, func);
    }
    return changed;
}

// @ 0x10049690 exact
int LgZtripTest(tagLOOP *loop, tagFUNC *func)
{
    int changed = 0;
    for (; loop; loop = loop->next) {
        changed |= LgZtripTest(loop->nested, func);
        changed |= LgZtripTest1(loop, func);
    }
    return changed;
}

// @ 0x1004a540 exact
void LgReexamineZtripTestFlags(tagLOOP *loop, tagFUNC *func)
{
    for (; loop; loop = loop->next) {
        LgReexamineZtripTestFlags(loop->nested, func);
        LgReexamineZtripTestFlags1(loop);
    }
}

static __forceinline bool ContainsBlock(tagLOOP *loop, tagBLOCK *block)
{
    for (tagLOOP *owner = block->loop; owner; owner = owner->parent)
        if (owner == loop)
            return true;
    return false;
}

// @ 0x10189010 forced 0,1,2,3,4,6,7,10,11,8,12,13,14,16,17,9,15,5; frame align pad
void LgFindExitBlocks1(tagLOOP *loop, tagFUNC *, int depth)
{
    if (!loop)
        return;
    for (tagBLOCK *block = loop->header; block != loop->latch->next; block = block->next) {
        if (block->loop == loop) {
            block->loopDepth = (unsigned short)depth;
            if (tlsContext.maxLoopDepth < depth)
                tlsContext.maxLoopDepth = depth;
        }
        for (tagARC *arc = block->outgoing; arc; arc = arc->nextOutgoing) {
            if (!ContainsBlock(loop, arc->sink)) {
                LoopExit *exit = (LoopExit *)getmem(3, sizeof(LoopExit));
                exit->block = block;
                exit->next = loop->exits;
                loop->exits = exit;
                break;
            }
        }
    }
}

// @ 0x10188fc0 forced 0,3,1,2~; frame align on; conv ?LgFindExitBlocks1@@YIXPAUtagLOOP@@PAUtagFUNC@@H@Z dead=1
void LgFindExitBlocks(tagLOOP *loop, tagFUNC *func, int depth)
{
    for (; loop; loop = loop->next) {
        LgFindExitBlocks(loop->nested, func, depth + 1);
        LgFindExitBlocks1(loop, func, depth);
    }
}

// @ 0x1018d5b0 exact
void LgMarkLoopBody(tagLOOP *loop, tagBLOCK *block)
{
    if (block->loop == loop || block == loop->header->prev)
        return;
    block->loop = loop;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming)
        LgMarkLoopBody(loop, arc->source);
}

// @ 0x101a97c0 forced 0,4,5,7,8,1,2,3,6
int LgIsLoopBody(tagLOOP *loop, tagBLOCK *block)
{
    for (; loop; loop = loop->next)
        if (block == loop->header || LgIsLoopBody(loop->nested, block))
            return 1;
    return 0;
}

// @ 0x100b6d20 forced 0,3,4,5,6,1,2,7,9,10,8
int LgFlowGraphMayHaveLoops(tagFUNC *func)
{
    for (tagBLOCK *block = func->graph->first; block; block = block->next)
        for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming)
            if (arc->source->number >= block->number)
                return 1;
    return 0;
}

// @ 0x101adfb0 exact
int LgSkipNewBlocks(tagBLOCK *block)
{
    while (block && block->number < 0)
        block = block->next;
    return block ? block->number : 0;
}

// @ 0x101a92e0 forced 0,2,1; frame align pad
void LgInvertBreak(tagBLOCK *block, tagLOOP *, tagFUNC *func)
{
    tagBLOCK *inverted = FgJumpInvert(block, func);
    block->next->loop = inverted->loop;
    if (inverted->loop->latch == block)
        inverted->loop->latch = block->next;
}

// @ 0x10048580 forced 0,2,3,1; frame align pad
int LgTransferDest(tagARC *arc, Tuple *dest, Tuple *oldTarget, tagFUNC *func)
{
    Tuple *branch = FgIsTransferTarget(arc->source->end->prev, oldTarget);
    if (!branch)
        return 0;
    // A label tuple carries the target block in the +0x28 operand slot.
    FgChangeSink(arc, (tagBLOCK *)dest->field_28, func);
    Tuple::ReplaceBranchTarget(branch, dest, 0);
    return 1;
}
