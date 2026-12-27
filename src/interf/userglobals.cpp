// Symbols marked as used unaliased globals or as restrict user variables.
#include "internal.h"
#include "context.h"

struct tagSYMBOL {
    int field_0;
    tagSYMBOL *field_4;
};

struct GlobalNode {
    GlobalNode *next;                                   // +0
    tagSYMBOL *sym;                                     // +4
};

void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
char *__fastcall getmem(unsigned pool, unsigned size);

// @ 0x10047db0 forced frame align pad
void __fastcall ItfMakeSymSet(unsigned sym)
{
    tagBV *bv = tlsContext.activeSymSets;
    if (bv)
        SbvSetBit(bv, (unsigned long)sym);
    bv = tlsContext.symSets;
    if (bv)
        SbvSetBit(bv, (unsigned long)sym);
}

// @ 0x10193bd0 forced 0,1,4,5,7,8,2,3,6
int __fastcall IsUsedUnaliasedGlobal(tagSYMBOL *sym)
{
    if (!sym)
        return 0;
    for (GlobalNode *p = tlsContext.tls_ebe4; p; p = p->next)
        if (sym == p->sym->field_4)
            return 1;
    return 0;
}

// @ 0x10197890 forced 0,1,4,5,2,3,7,8,6
int __fastcall IsKnownRestrictUserVar(tagSYMBOL *sym)
{
    if (!sym)
        return 0;
    for (GlobalNode *p = tlsContext.tls_ebe8; p; p = p->next)
        if (sym == p->sym->field_4)
            return 1;
    return 0;
}

// @ 0x101a9380 exact
void __fastcall AddUsedUnaliasedGlobal(tagSYM *sym)
{
    GlobalNode *node = (GlobalNode *)getmem(8, 8);
    node->next = tlsContext.tls_ebe4;
    node->sym = (tagSYMBOL *)sym;
    tlsContext.tls_ebe4 = node;
}

// @ 0x1019a850 exact
void __fastcall AddRestrictUserVar(tagSYM *sym)
{
    GlobalNode *node = (GlobalNode *)getmem(8, 8);
    node->next = tlsContext.tls_ebe8;
    node->sym = (tagSYMBOL *)sym;
    tlsContext.tls_ebe8 = node;
}
