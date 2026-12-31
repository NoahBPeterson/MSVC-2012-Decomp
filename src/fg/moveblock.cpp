// build: ltcg
// Relinking a block and removing its tuples share the same list layout.
// Keep these block operations in one LTCG unit. A following named routine
// separates the main part of FgMoveBlock from its cold successor path.
#include "tuple.h"
struct tagFUNC;
enum { };


struct tagLOOP;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    char field_8[0x14];
    Tuple *marker;
    Tuple *last;
    char field_24[0x88];
    tagLOOP *loop;
};

// Keep both callee bodies visible at link time. Neither clobbers edx.
__declspec(noinline) Tuple *FgFindLastTuple(tagBLOCK *block)
{
    Tuple *t = block->marker->next;
    while (t->next->kind != KIND_BLOCK)
        t = t->next;
    return t;
}

tagBLOCK *FgBreakFallThrough(tagBLOCK *, tagBLOCK *, Tuple *, tagFUNC *);
struct tagLOOP {
    char field_0[8];
    tagLOOP *parent;
};

__declspec(noinline) int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}

void LgInvertBreak(tagBLOCK *, tagLOOP *, tagFUNC *);

// @ 0x1004b190 forced 0,1,2,3,11,4,5,6,7,8/9,10
void FgMoveBlock(tagBLOCK *block, tagBLOCK *successor, tagFUNC *func)
{
    tagBLOCK *oldNext = block->next;
    if (oldNext != successor) {
        block->next = successor;
        Tuple *last = FgFindLastTuple(block);
        if (successor) {
            successor->prev = block;
            Tuple *marker = successor->marker;
            block->last = marker;
            last->next = marker;
            marker->prev = last;
        }

        if (FgBreakFallThrough(block, oldNext, last, func)) {
            tagLOOP *loop = block->loop;
            if (loop && !LgIsParentLoop(oldNext->loop, loop) && !last->dst && last->opcode != 0x54d)
                LgInvertBreak(block, loop, func);
        }
    } else if (successor) {
        successor->prev = block;
    }
}

// As in color/rewrite.cpp, linking the unlink operation here lets LTCG
// see that the second argument is unused.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Remove the tuples, optionally preserving labels.
// @ 0x1017e5d0 forced 0,1,2,3,6,9,10,8,4,5,7; shrinkwrap off
void FgDeleteTuples(tagBLOCK *block, unsigned char removeLabels)
{
    Tuple *last = block->last;
    Tuple *t = block->marker->next;
    while (t != last) {
        Tuple *next = t->next;
        switch (t->kind) {
        case 0x11:
            Tuple::RemoveBranch(t);
            break;
        case 0x13:
            Tuple::RemoveSwitch(t);
            break;
        case 0x1a:
            if (removeLabels) {
                Tuple::RemoveLabel(t);
                Tuple *prev = next->prev;
                if (prev->opcode == 0x59e)
                    Tuple::Remove(prev, 0);
            }
            break;
        default:
            Tuple::Remove(t, 0);
            break;
        }
        t = next;
    }
}
