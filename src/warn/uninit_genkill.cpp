#include "analysis_types.h"

struct WRNSYMLIST;
void WrnUninitGenKillDefAll(Tuple *, tagBV *, tagBV *, unsigned long);
void WrnAddToSymList(WRNSYMLIST **, tagSYM *);
int WrnIsEmptyClass(tagSYM *, TupleType);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
tagSYM *SSGetBESym(tagSYMBOL *);
struct CatchInfo {
    char field_0[0x14];
    tagSYMBOL *symbol;
};

// @ 0x1016a5b0 forced 0,1,6,8,7/2,3,4,5; speed off
int WrnUninitGenKillIntrinsic(Tuple *t, tagBV *kill, tagBV *gen, unsigned long count, WRNSYMLIST **uses)
{
    switch (t->intrinNum) {
    case 0xdb:
        WrnUninitGenKillDefAll(t, kill, gen, count);
        return 1;
    case 0x21b: {
        Tuple *src = t->src->sym->definition->src;
        if (src->kind == 3) {
            tagSYM *sym = src->sym;
            if (sym->index_38 && !WrnIsEmptyClass(sym, sym->type))
                WrnAddToSymList(uses, src->sym);
        }
        break;
    }
    }
    return 0;
}

struct CatchTuple {
    char field_0[0x25];
    unsigned char flags;
    char field_26[0x16];
    CatchInfo **handler;
};

// @ 0x101aa430 forced 0,1,2,3,6,7,8,9,10/4,5; speed off
void WrnUninitGenKillCatch(Tuple *t, tagBV *kill, tagBV *gen)
{
    CatchTuple *item = (CatchTuple *)t;
    CatchInfo *info = *item->handler;
    tagSYM *sym = SSGetBESym(info->symbol);
    if (sym->index_38) {
        for (tagSYM *part = sym->root; part; part = part->next) {
            unsigned long index = part->index_38;
            if (overlaps(part, sym)) {
                SbvSetBit(kill, index);
                SbvClrBit(gen, index);
            }
        }
        item->flags |= 4;
    }
}
