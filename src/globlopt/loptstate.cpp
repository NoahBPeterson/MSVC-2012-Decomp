// The global optimiser's per-thread bit-vector state: allocation at function entry, release at exit.
#include "context.h"
struct tagFUNC;
struct tagBV;
void __fastcall SbvFree(tagBV *bv);

enum tagMEMPOOL { MP_9 = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

#pragma pack(push, 1)
struct tagBV { char pad_0[4]; unsigned char pool_kind; };
struct LoptEntry {
    char pad_0[8];
    unsigned char kind;                 // +8
    char pad_9[0x3a - 9];
    unsigned short field_3a;            // +0x3a
    char pad_3c[0x5c - 0x3c];
    int field_5c;                       // +0x5c
    int field_60;                       // +0x60
};
struct LoptNode {
    LoptNode *next;                     // +0
    LoptEntry *end;                     // +4
    char pad_8[4];                      // +8
    LoptEntry entries[1];               // +0xc
};
struct tagBESYMTAB {
    char pad_0[0x10];
    LoptNode *field_10;                 // +0x10
};
#pragma pack(pop)

// @ 0x1019a750 exact
void LoptTermFunc(tagFUNC *func)
{
    SbvFree(tlsContext.tls_dd8c);
    SbvFree(tlsContext.tls_dda4);
    SbvFree(tlsContext.inductionVariables);
    SbvFree(tlsContext.tls_dd98);
    SbvFree(tlsContext.tls_ddac);
    SbvFree(tlsContext.testSet);
    SbvFree(tlsContext.tls_dd9c);
    SbvFree(tlsContext.cantCopyProp);
    SbvFree(tlsContext.tls_dda8);
    SbvFree(tlsContext.tls_ddb0);
    SbvFree(tlsContext.tls_ddb4);
    SbvFree(tlsContext.tls_ddbc);
    SbvFree(tlsContext.tls_dd90);

    tlsContext.tls_dd8c = 0;
    tlsContext.tls_dda4 = 0;
    tlsContext.inductionVariables = 0;
    tlsContext.tls_dd98 = 0;
    tlsContext.tls_ddac = 0;
    tlsContext.testSet = 0;
    tlsContext.tls_dd9c = 0;
    tlsContext.cantCopyProp = 0;
    tlsContext.tls_dda8 = 0;
    tlsContext.tls_ddb0 = 0;
    tlsContext.tls_ddb4 = 0;
    tlsContext.tls_ddbc = 0;
    tlsContext.tls_dd90 = 0;
}

// @ 0x101887e0 forced 0,6,7,8,1,5,2,3,4; frame align pad
void LoptInitFunc(tagFUNC *func)
{
    // Clear the per-tuple scratch fields in the profiler's tuple buffer.
    for (LoptNode *node = tlsContext.symtab->field_10; node; node = node->next) {
        LoptEntry *e = node->entries;
        for (;;) {
            if ((char *)e >= (char *)node->end)
                break;
            if (e->kind != 0x10) {
                e->field_60 = 0;
                e->field_3a &= 0xffd9;
                e->field_5c = 0;
            }
            e = (LoptEntry *)((char *)e + 0x64);
        }
    }

    const tagMEMPOOL pool = MP_9;
    tagBV *bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_dd8c = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_dda4 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.inductionVariables = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_dd98 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_dd9c = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.cantCopyProp = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_ddac = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.testSet = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_dda8 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_ddb0 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_ddb4 = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_ddbc = bv;
    bv = BvAllocPbv(pool);
    bv->pool_kind = pool;
    tlsContext.tls_dd90 = bv;
}
