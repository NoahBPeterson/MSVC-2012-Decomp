// build: ltcg
// Moves blocks that stand between a loop's blocks without belonging to it, such as the target of a break, out of it.

struct tagBLOCK;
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
    char field_10[0x9c];
    tagLOOP *loop;                                     // +ac
    char field_b0[8];
    int number;                                        // +b8, negative for a block made since the numbering
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *nested;
    tagLOOP *parent;
    char field_c[8];
    tagBLOCK *header;                                  // +14
    tagBLOCK *latch;                                   // +18
    char field_1c[0x30];
    unsigned flags;                                    // +4c
};
struct FlowGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;
};

int LgIsParentLoop(tagLOOP *, tagLOOP *);
void FgMoveBlock(tagBLOCK *block, tagBLOCK *successor, tagFUNC *);

// The body is that of traversal.cpp: the link has to see that it leaves edx alone.
__declspec(noinline) int LgSkipNewBlocks(tagBLOCK *block)
{
    while (block && block->number < 0)
        block = block->next;
    return block ? block->number : 0;
}

static __forceinline bool ContainsBlock(tagLOOP *loop, tagBLOCK *block)
{
    for (tagLOOP *owner = block->loop; owner; owner = owner->parent)
        if (owner == loop)
            return true;
    return false;
}

static __forceinline int CountArcs(tagBLOCK *block)
{
    int arcs = 0;
    for (tagARC *arc = block->incoming; arc; arc = arc->nextIncoming)
        arcs++;
    for (tagARC *arc = block->outgoing; arc; arc = arc->nextOutgoing)
        arcs++;
    return arcs;
}

// Puts the latch behind the last block of the loop, then moves each run of foreign blocks behind the loop, before the
// first block there with a higher number.
// @ 0x1004a6b0 forced 0,3,4,5,6,27,28,30,31,32,19,15,16,17,20,21,25,9,10,11,2,12,13,14,18,26,29,22,23,24,34,35,36,37,38,40,41,42,8,1,39~,7/33; counts entry=1000 bi@65.0=0:0:0 fill; speed off; shrinkwrap off; reg tail ecx; reg t410 eax
int LgRemoveBreakBlocks1(tagLOOP *loop, tagFUNC *func)
{
    int changed = 0;
    if (!loop || (loop->flags & 4))
        return 0;
    tagBLOCK *current = loop->header;
    tagBLOCK *last = loop->latch;
    if (loop->nested && last->loop == loop) {
        tagBLOCK *end = func->graph->last->next;
        for (tagBLOCK *later = last; later != end; later = later->next)
            if (later->loop == loop)
                last = later;
        if (last != loop->latch) {
            FgMoveBlock(loop->latch->prev, loop->latch->next, func);
            tagBLOCK *after = last->next;
            FgMoveBlock(last, loop->latch, func);
            FgMoveBlock(loop->latch, after, func);
            last = loop->latch;
        }
    }
    for (; current != last; current = current->next) {
        tagBLOCK *block = current->next;
        if (CountArcs(block) > 0 && !ContainsBlock(loop, block)) {
            tagBLOCK *tail = block;
            while (!LgIsParentLoop(tail->next->loop, loop))
                tail = tail->next;
            FgMoveBlock(current, tail->next, func);
            tagBLOCK *target;
            for (target = last->next; target; target = target->next)
                if (!LgIsParentLoop(target->loop, loop)
                    && (block->number < target->number
                        || (target->number < 0 && block->number < LgSkipNewBlocks(target))))
                    break;
            if (!target)
                target = last->next;
            FgMoveBlock(target->prev, block, func);
            FgMoveBlock(tail, target, func);
            changed = 1;
        }
    }
    return changed;
}
