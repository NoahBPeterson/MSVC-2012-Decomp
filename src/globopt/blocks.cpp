// build: /Ob1
#include "flowblocks.h"
#include "context.h"

void GdfRemoveDeadStores(tagBLOCK *, tagBLOCK *);
void GoptConstantFoldCompareBlk(tagBLOCK *, tagFUNC *, int);
void GoptRehashLexicalHelper(Tuple *, unsigned char, unsigned char, unsigned char, unsigned char);

enum tagMEMPOOL { POOL_LOOP = 9 };
struct tagBV {
    int field_0;
    unsigned char pool;
};
struct LoopBlock {
    tagBLOCK *block;
    LoopBlock *next;
};
struct tagLOOP {
    char field_0[0x24];
    LoopBlock *blocks;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvOr(tagBV *, tagBV *);

// @ 0x1009c250 exact
int GoptFuncIsHuge()
{
    return ((unsigned long &)tlsContext.blockCount) >= 10000;
}

// @ 0x101119c0 forced frame align pad
void GoptQuickConstantFoldCompare(tagFUNC *func)
{
    if (!GoptFuncIsHuge())
        for (tagBLOCK *block = func->graph->last; block; block = block->prev)
            GoptConstantFoldCompareBlk(block, func, 0);
}

// @ 0x1009cb80 forced frame align pad
void GoptDeadStores(tagFUNC *func)
{
    tagBLOCK *first = func->graph->first;
    tagBLOCK *last = func->graph->last;
    tlsContext.storeDied = 0;
    tlsContext.skipFour = 0;
    GdfRemoveDeadStores(first, last);
}

// @ 0x1015b900 forced frame align pad
tagBV *GoptCountLoopAvailOut(tagLOOP *loop)
{
    tagBV *result = BvAllocPbv(POOL_LOOP);
    result->pool = POOL_LOOP;
    for (LoopBlock *p = loop->blocks; p; p = p->next)
        SbvOr(result, p->block->availOut);
    return result;
}

// Save the successor before rehashing an instruction.
// @ 0x1015b940 forced frame align pad
void GoptRehashLexicalBlock(tagBLOCK *block, unsigned char, unsigned char)
{
    Tuple *end = block->last;
    for (Tuple *t = block->marker->next; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR)
            GoptRehashLexicalHelper(t, 1, 0, 0, 0);
        t = next;
    }
}

// @ 0x10158300 forced frame align pad
void GoptRehashLexicalRange(Tuple *first, Tuple *last, unsigned char, unsigned char)
{
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; ) {
        Tuple *next = t->next;
        if (t->flags & TUPLE_IS_INSTR)
            GoptRehashLexicalHelper(t, 1, 0, 0, 0);
        t = next;
    }
}
