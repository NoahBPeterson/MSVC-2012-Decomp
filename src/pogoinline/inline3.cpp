// PGO inlining analysis (continued).
#include "fleet/pogoinline_s056.h"
#include "module.h"

// @ 0x10210a00 forced reg _a$1 ecx; reg _i$1 edx; reg _n$1 ecx; reg _node$1 edx
unsigned __fastcall PogoInlineFoldableNum(tagCALLGRAPHNODE *node, short a, short b)
{
    int aa = a;
    int bb = b;
    tagPGD *pgd = node->pgd;
    unsigned long i = 0;
    unsigned long n = (unsigned long)pgd->field_2c;
    if (n > 0) {
        int *p = pgd->field_30;
        do {
            if (p[0] == aa && p[1] == bb)
                return i;
            ++i;
            p += 2;
        } while (i < n);
    }
    return (unsigned)-1;
}

// @ 0x1020f770 exact
int __fastcall PogoInlineBadRmdrBlock(tagBLOCK *b)
{
    if (*( __int64 *)((char *)b + 0xd0) > 0)
        return 1;
    tagFUNC *f = (tagFUNC *)b->field_24;
    void *e = *(void **)((char *)f + 8);
    if (e == 0)
        return 0;
    if (*(int *)((char *)f + 0x18) == 0) {
        if (*(unsigned short *)((char *)e + 0x16) & 0x800)
            return 1;
    }
    if (*(int *)((char *)f + 0x18) == 2) {
        if (*(unsigned char *)((char *)e + 0x24) & 1)
            return 1;
    }
    return 0;
}

// @ 0x10211440 exact
tagPGDPARTIALINLINEESRECORD *__fastcall PogoInlineReadPartialInlinee(tagSYMBOL *sym, unsigned long id)
{
    unsigned long wanted = id;
    void *db = sym->module->database;
    void *h = PogoDbLookupId((int)sym->name_04, 0xfffff, *(void **)db);
    void *p = PogoDbReadPartialInlinees(h);
    while (p && *(unsigned long *)((char *)p + 4) != wanted)
        p = PogoDbReadPartialInlinees(0);
    return (tagPGDPARTIALINLINEESRECORD *)p;
}
