// globdf.obj: availability data-flow over bit vectors.
#include "context.h"

struct tagBV {
    void *bits;                   // 0
    unsigned char cBit;           // 4
};

enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };
void __fastcall SbvOr(tagBV *a, tagBV *b);
void __fastcall SbvMinus(tagBV *a, tagBV *b);
void __fastcall SbvFreeList(tagBV *bv);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

struct tagSYM {
    char pad_0[0x48];
    void *field_48;               // 0x48
    char pad_4c[4];               // 0x4c
    void *field_50;               // 0x50
};

// @ 0x10199c20 exact
void GdfZeroGenKillForAvail()
{
    SbvFreeList(tlsContext.availableAtEnd);
    SbvFreeList(tlsContext.tls_dd68);
    SbvFreeList(tlsContext.killedInBlock);
}

// @ 0x10086230 forced frame align pad
tagBV *GdfCalcUserSyms(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv((tagMEMPOOL)8);
    bv->cBit = 8;
    SbvOr(bv, *(tagBV **)((char *)((void * volatile&)tlsContext.symtab) + 0x40));
    SbvOr(bv, *(tagBV **)((char *)((void * volatile&)tlsContext.symtab) + 0x44));
    return bv;
}

// @ 0x10194dc0 forced 0,2,1; frame align pad
void GdfKillExprList(tagSYM *sym)
{
    if (sym->field_48) {
        SbvOr(tlsContext.killedInBlock, (tagBV *)sym->field_48);
        SbvOr(tlsContext.tls_dd68, (tagBV *)sym->field_48);
        SbvMinus(tlsContext.availableAtEnd, (tagBV *)sym->field_48);
        sym->field_50 = ((void *&)tlsContext.generation);
    }
}
