// Removing a symbol's aliases from the bit vectors that track killed expressions.
#include "symbol.h"
#include "tuple.h"
#include "context.h"


struct tagBV;
extern void __fastcall SbvMinus(tagBV *dst, tagBV *src);
extern void __fastcall SbvOr(tagBV *dst, tagBV *src);

struct AliasList { char pad_0[4]; tagSYM *first; };
struct AliasEntry {
    AliasEntry *next;                               // 0x00
    tagSYM *sym;                                    // 0x04
    char pad_8[4];                                  // 0x08
    unsigned index;                                 // 0x0c
};


// @ 0x1018ffa0 forced 0,1,3,4,6,7,8,2,5; frame align pad
void __fastcall GoptKillAliasesSym(tagSYM *sym)
{
    tagSYM *alias = ((AliasList *)sym->base_p)->first;
    AliasEntry *e = (AliasEntry *)tlsContext.symbolMap[alias->offset_u & 0x3ff];
    while (e && e->sym != alias)
        e = e->next;
    unsigned index = e ? e->index : 0;
    tagBV *bv = tlsContext.tls_e294[index];
    SbvMinus(tlsContext.available, bv);
    if (tlsContext.killed)
        SbvOr(tlsContext.killed, bv);
}
