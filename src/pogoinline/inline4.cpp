// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"

// The flags word of a block, which the shared block header names flags.
static unsigned GetBlockFlags(tagBLOCK *b)
{
    return b->flags;
}

static void SetBlockFlags(tagBLOCK *b, unsigned f)
{
    b->flags = f;
}

// @ 0x10210a80 forced frame align pad
void __fastcall PogoInlineMarkDataAddrParam(tagCALLGRAPHNODE *node, unsigned long index, unsigned long bit)
{
    if (node->pgd->field_48 == 0) {
        node->pgd->field_48 = getmem(0x14, node->pgd->num_entries * 4);
    }
    if (((tagBV **)node->pgd->field_48)[index] == 0) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0x14);
        *(unsigned char *)&bv->bits = 0x14;
        ((tagBV **)node->pgd->field_48)[index] = bv;
    }
    SbvSetBit(((tagBV **)node->pgd->field_48)[index], bit);
}

// @ 0x10211500 exact
void __fastcall PogoInlineSetParamMapping(tagCALLGRAPHNODE *node,
    unsigned long a, unsigned long b, unsigned long c, unsigned long d)
{
    if (node->pgd->field_4c == 0) {
        node->pgd->field_4c = getmem(0x14, b * 4);
    }
    if (((tagBV ***)node->pgd->field_4c)[d] == 0) {
        ((tagBV ***)node->pgd->field_4c)[d] =
            (tagBV **)getmem(0x14, node->pgd->num_entries * 4);
    }
    if (((tagBV ***)node->pgd->field_4c)[d][a] == 0) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)0x14);
        *(unsigned char *)&bv->bits = 0x14;
        ((tagBV ***)node->pgd->field_4c)[d][a] = bv;
    }
    SbvSetBit(((tagBV ***)node->pgd->field_4c)[d][a], c);
}

// @ 0x1020f710 exact
tagBLOCKLIST *__fastcall PogoInlineAddEntryBlock(tagBLOCKLIST *a,
    tagBV *bv, tagBLOCK *blk, long n, unsigned long *p)
{
    tagBLOCKLIST *q;
    if (!FbvTestAndSetBit(bv, blk->number)) {
        ++*p;
        q = (tagBLOCKLIST *)getmem(8, 0xc);
        q->next = a;
        q->block = blk;
        SetBlockFlags(blk, GetBlockFlags(blk) | 2);
        a = q;
    } else {
        q = a;
        while (q && q->block != blk)
            q = q->next;
    }
    q->weight += n;
    return a;
}
