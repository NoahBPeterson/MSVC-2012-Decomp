// PGO inlining analysis.
#include "fleet/pogoinline_s056.h"

// @ 0x10210a40 exact
int PogoInlineGetParamNumber(Tuple *a, Tuple *b, tagSYM *s)
{
    return PogoInlineGetSymParamNumber(a, (tagSYM *)b->field_24, s);
}

// @ 0x10210a50 exact
int PogoInlineGetSymParamNumber(Tuple *a, tagSYM *b, tagSYM *s)
{
    tagSYM *arg = s;
    if (arg != 0) {
        if (b->ptr_c == (void *)arg)
            return 0;
        return Tuple::GetParameterNumberFromSym(a, b);
    }
    return Tuple::GetParameterNumberFromSym(a, b) - 1;
}

// @ 0x1020fb50 exact
int PogoInlineCantDirectSubstParams(tagPOGODATASET *ds, tagBV *bv)
{
    if (bv && ds->field_48 && SbvAnyCommon(ds->field_48, bv))
        return 1;
    return 0;
}

// @ 0x10210eb0 exact
int PogoInlineOverhead(tagCALLGRAPHNODE *a, tagCALLGRAPHNODE *b)
{
    int esi = 0;
    if (a) {
        tagPGD *pgd = a->pgd;
        esi = pgd->field_44 + pgd->field_40;
    }
    if (b)
        esi += b->field_d3;
    return esi;
}

// The flags word of a block, which the shared block header names flags.
static unsigned GetBlockFlags(tagBLOCK *b)
{
    return b->flags;
}

static void SetBlockFlags(tagBLOCK *b, unsigned f)
{
    b->flags = f;
}

// @ 0x10210d30 exact
void PogoInlineMarkPtInlSuccs(tagBLOCK *b)
{
    tagBLOCK *p = (tagBLOCK *)b->succs_int;
    for (; p; p = p->next) {
        tagBLOCK *succ = (tagBLOCK *)p->succs_int;
        if (!(GetBlockFlags(succ) & 1)) {
            SetBlockFlags(succ, GetBlockFlags(succ) | 1);
            PogoInlineMarkPtInlSuccs(succ);
        }
    }
}
