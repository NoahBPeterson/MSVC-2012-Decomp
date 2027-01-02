// Kill lists: the sparse bit vectors that describe what a call or store may clobber.
#include "symbol.h"
#include "tuple.h"
#include "context.h"

struct tagBV;
struct tagSBVNEXTPOS {
    unsigned char bytes[12];
};
void __fastcall SbvFreeList(tagBV *bv);
void __fastcall SbvOr(tagBV *dst, tagBV *src);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

// @ 0x10139940 exact
void __fastcall HshRebuildAllAliasIndirKillVector()
{
    tagBV *bv = tlsContext.tls_e2a4;
    if (bv) {
        SbvFreeList(bv);
        tagSBVNEXTPOS pos;
        unsigned long idx = SbvNextEx(tlsContext.tls_ebfc, &pos);
        while (idx != (unsigned long)-1) {
            SbvOr(tlsContext.tls_e2a4, ((tagBV **)((void *&)tlsContext.aliasSets))[idx]);
            idx = SbvNextEx(0, &pos);
        }
        idx = SbvNextEx(tlsContext.activeSymSets, &pos);
        while (idx != (unsigned long)-1) {
            SbvOr(tlsContext.tls_e2a4, ((tagBV **)((void *&)tlsContext.aliasSets))[idx]);
            idx = SbvNextEx(0, &pos);
        }
    }
}

