// build: /Ob1
#include "flowblocks.h"
#include "context.h"

struct tagGRAPH;
struct tagGRAPHEDGE;
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void FgDeleteTuples(tagBLOCK *, unsigned char);
void FgDeleteBlock(tagFUNC *, tagBLOCK *);

// @ 0x101ad460 exact
tagBLOCK *FgFindBlockInGraph(tagFLOWGRAPH *graph, int number)
{
    tagBLOCK *block = graph->first;
    while (block && block->number != number)
        block = block->next;
    return block;
}

// @ 0x101ad430 exact
tagBLOCK *FgFindBlock(int number)
{
    return FgFindBlockInGraph(tlsContext.func->graph, number);
}

// @ 0x10084760 forced 0,4,5,1,7,9,2,6,8,3
tagBLOCK *FgFindBlock2(int number, tagBLOCK *hint)
{
    while (hint && hint->number != number) {
        if (hint->number > number) {
            hint = 0;
            break;
        }
        hint = hint->next;
    }
    if (!hint)
        hint = FgFindBlock(number);
    return hint;
}

// @ 0x10107210 forced 0,2,1,3
Tuple *FgFindLastTuple(tagBLOCK *block)
{
    Tuple *t = block->marker->next;
    while (t->next->kind != KIND_BLOCK)
        t = t->next;
    return t;
}

// @ 0x100c6d10 exact
unsigned char FgHasBackArc(tagBLOCK *block)
{
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
        if (arc->destination->number <= block->number)
            return 1;
    return 0;
}

// @ 0x1017df80 forced 0,2,1
void FgTakenNotTaken(tagBLOCK *block, tagARC **taken, tagARC **notTaken)
{
    tagARC *first = block->outgoing;
    tagARC *second = first->nextOut;
    *taken = first;
    tagBLOCK *destination = second->destination;
    *notTaken = second;
    if (destination != block->next) {
        *taken = second;
        *notTaken = first;
    }
}

// @ 0x10106a70 forced 0,1,4,5,2,3
void FgDeleteArcBlks(tagBLOCK *from, tagBLOCK *to, tagFUNC *func)
{
    tagARC *arc = from->outgoing;
    if (!arc)
        return;
    tagARC *next;
    do {
        next = arc->nextOut;
        if (arc->destination == to) {
            GrDeleteEdge((tagGRAPH *)func->graph, (tagGRAPHEDGE *)arc);
            return;
        }
        arc = next;
    } while (next);
}

// @ 0x1017e5b0 forced frame align pad
void FgDeleteBlockAndTuples(tagFUNC *func, tagBLOCK *block)
{
    FgDeleteTuples(block, 1);
    FgDeleteBlock(func, block);
}
