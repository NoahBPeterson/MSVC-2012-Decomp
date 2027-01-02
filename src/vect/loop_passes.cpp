// The vectoriser's passes over the tree of counted loops.
#include "loop.h"
#include "loopinfo.h"

struct tagFUNC;

READ_THEN_CHECK(SizeOf, size)     // an instruction has a flag there

// The block that a label starts; the original reads it from the tuple's block field (the one at 0x28).
static __forceinline tagBLOCK *LabelBlockOf(Tuple *label) { return label->bb; }

// The same as NextLoopBlock in loopinfo.h, with LabelBlockOf.
static __forceinline tagBLOCK *NextLoopBlockOf(tagBLOCK *block)
{
    if (KindOf(PrevOf(block->end)) == 0x1f)
        return LabelBlockOf(PrevOf(block->end)->next);
    return block->next;
}

// A loop of the flow graph.
typedef tagLOOP *(__fastcall *LoopCallback)(tagFUNC *, tagLOOP *);

// Calls `callback` for every loop, the inner ones first. It returns the loop to go on with.
// @ 0x10087460 exact
void __fastcall sub_10087460(tagFUNC *func, tagLOOP *loop, LoopCallback callback)
{
    while (loop) {
        sub_10087460(func, loop->inner, callback);
        loop = callback(func, loop);
    }
}

void __fastcall sub_101652c0(tagFUNC *func, Tuple *loop, int width);

// @ 0x10165270 forced 0,1,3,4,2; frame align pad
void __fastcall sub_10165270(tagFUNC *func, Tuple *loop, int width)
{
    while (loop) {
        if (InfoOf(loop)->inner)
            sub_10165270(func, InfoOf(loop)->inner, width);
        Tuple *next = InfoOf(loop)->sibling;
        sub_101652c0(func, loop, width);
        loop = next;
    }
}

// @ 0x10164b10 exact
Tuple *__fastcall sub_10164b10(tagFUNC *, Tuple *loop)
{
    InfoOf(loop)->bodyCost = -1.0;
    InfoOf(loop)->cost = -1.0;
    return InfoOf(loop)->sibling;
}

void __fastcall FgDeleteBlockAndTuples(tagFUNC *func, tagBLOCK *block);

struct LinkedBlock {
    LinkedBlock *next;
    LinkedBlock *prev;
};

// Deletes the blocks of a loop that was replaced.
// @ 0x10163be0 forced 0,6,1,2,3,4,5
Tuple *__fastcall sub_10163be0(tagFUNC *func, Tuple *loop)
{
    Tuple *sibling = InfoOf(loop)->sibling;
    if (InfoOf(loop)->field_b4) {
        LinkedBlock *before = ((LinkedBlock *)LabelBlockOf(loop->prev))->prev;
        LinkedBlock *after = (LinkedBlock *)LabelBlockOf(loop->next);
        LinkedBlock *block = after->prev;
        while (block != before) {
            LinkedBlock *prev = block->prev;
            FgDeleteBlockAndTuples(func, (tagBLOCK *)block);
            block = prev;
        }
        before->next = after;
        after->prev = before;
    }
    return sibling;
}

void __fastcall sub_101a8050(tagFUNC *func, Tuple *loop, unsigned &a, unsigned &b, unsigned &c, unsigned &d,
                             unsigned &e, unsigned &f, unsigned &g, unsigned &h, unsigned &i, unsigned &j, bool &k);

// Small loops over anything but integers are unrolled once.
// @ 0x10163b40 forced 0,6,1,2,3,4,5
Tuple *__fastcall sub_10163b40(tagFUNC *func, Tuple *loop)
{
    LoopInfo *info = InfoOf(loop);
    TupleType type = info->type;
    int unroll = 0;
    if (info->vectorized && type.bits != g_103f38b8.bits) {
        unsigned a, b, c, d, e, f, g, h, i, j;
        bool k;
        sub_101a8050(func, loop, a, b, c, d, e, f, g, h, i, j, k);
        if (!((1 << type.BaseType()) & 0x1e)) {
            if (k)
                unroll = 1;
            else if (e + f < 5)
                unroll = 1;
        }
    }
    info->unroll = unroll;
    return InfoOf(loop)->sibling;
}

// The mask as a parameter, unlike IsKindIn's local: it then has no stack slot.
static __forceinline bool IsAny(int mask)
{
    __assume(mask < 8);
    return mask != 0;
}

// Removes the marked instructions, and marks the one that uses the result.
// @ 0x10163a80 forced 0,1,22,2,3,4,5,6,7,13,14,15,16,18,19,20,21,8,9,10,11,12,17
Tuple *__fastcall sub_10163a80(tagFUNC *, Tuple *loop)
{
    LoopInfo *info = InfoOf(loop);
    if (!info->vectorized)
        return info->sibling;
    tagBLOCK *end = LabelBlockOf(info->last);
    for (tagBLOCK *block = LabelBlockOf(info->first); block != end; block = NextLoopBlockOf(block)) {
        Tuple *next;
        for (Tuple *t = block->start->next, *stop = block->end; t != stop; t = next) {
            next = t->next;
            if (t->flags & TUPLE_IS_INSTR && SizeOf(t)) {
                Tuple *dst = t->dst;
                if (IsAny((1 << KindOf(dst)) & 6) && dst->sym->def) {
                    Tuple *leaf;
                    Tuple *use = Tuple::FindUse(t, &leaf);
                    if (use)
                        use->size = 1;
                }
                Tuple::RemoveEx(t);
            }
        }
    }
    return InfoOf(loop)->sibling;
}
