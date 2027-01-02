// Operations on basic blocks and block bit vectors.
#include "color.h"
#include "context.h"

// The nodes of a symbol's "single block lives" list.
struct SymLife {
    SymLife *next;                                      // 0x00
    char pad[0x14];
    unsigned flags;                                     // 0x18
    tagSYM *list;                                       // 0x1c
    char pad2[0x28];
    tagBV *bv;                                          // 0x48
};

// Insert split points in all single-block lives of a symbol.
// @ 0x101b8f30 exact
void __fastcall ForceSingleBlockLives(tagSYM *sym)
{
    SymLife *p = (SymLife *)sym->symList;
    for (;;) {
        if (SbvTestBit(p->bv, sym->globalRegno)) {
            Tuple *t = (Tuple *)p->list;
            // Skip a leading non-label tuple: the split point is the label tuple after the head.
            if (t->next->kind == 0x1a)
                t = t->next;
            ColMakeSplitPointOne(t, sym->globalRegno);
            p->flags |= 0x40000;
        }
        if (p == (SymLife *)sym->symListEnd)
            break;
        p = p->next;
    }
}

// @ 0x101b85b0 exact
void __fastcall CreateBlockBvs(tagFUNC *func)
{
    for (tagBLOCK *block = *func->blocks_block; block; block = block->next) {
        block->field_50 = SbvCreateFrom(block->field_48);
        tagBV *bv = BvAllocPbv((tagMEMPOOL)1);
        ((unsigned char *)bv)[4] = 1;
        block->field_40 = bv;
        bv = BvAllocPbv((tagMEMPOOL)1);
        ((unsigned char *)bv)[4] = 1;
        block->field_44 = bv;
        bv = BvAllocPbv((tagMEMPOOL)9);
        ((unsigned char *)bv)[4] = 9;
        block->field_54 = bv;
        tlsContext.colorBlockCount++;
    }
}
