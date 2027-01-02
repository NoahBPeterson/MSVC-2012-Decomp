// build: /Zc:wchar_t-
// Small helpers of the old register allocator.
#include "color.h"
#include "flowblocks.h"

// @ 0x101b6aa0 exact
int __fastcall BetterToDefer(tagSYM *)
{
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1bd);
}

// The instruction block a tuple belongs to, skipping empty block markers.
// @ 0x101b74a0 exact
tagBLOCK *__fastcall ColGetInstrBlock(Tuple *t)
{
    if (t->kind != 0x19 || t->sym28 == 0)
        return ColGetInstrBlock(t->prev);
    return (tagBLOCK *)t->sym28;
}

// @ 0x101b6ab0 exact
int __fastcall BlockIsPred(tagBLOCK *block, tagBLOCK *pred)
{
    for (tagARC *p = block->preds; p; p = p->nextIn) {
        if (p->source == pred)
            return 1;
    }
    return 0;
}

// @ 0x101bae30 exact
tagBV *__fastcall ProcessFoldableDefs(tagDEFLIST *defs, tagSYM *)
{
    if (defs)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1bd);
    return 0;
}

// @ 0x101baa90 exact
void __fastcall MakeComponentsEquivalent(tagCOMPONENT *a, tagCOMPONENT *b)
{
    while (a->field_4)
        a = (tagCOMPONENT *)a->field_4;
    while (b->field_4)
        b = (tagCOMPONENT *)b->field_4;
    if (b != a)
        b->field_4 = (int)a;
}
