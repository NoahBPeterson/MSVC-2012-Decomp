// Global data-flow: tear down the gen/kill bit vectors of available expressions.
#include "context.h"
struct tagBV {
    tagBV *next;                                // 0x0, free-list link
    signed char pool;                           // 0x4
};

void __fastcall SbvFreeList(tagBV *bv);

#define DD64 (tlsContext.availableAtEnd)
#define DD68 (tlsContext.tls_dd68)
#define DD6C (tlsContext.killedInBlock)
#define FREELIST(i) (*(tagBV **)((char *)tlsContext.freeVectors + (i) * 4))

#define RELEASE(ptr) do {                       \
    tagBV *bv = (ptr);                          \
    if (bv) {                                   \
        SbvFreeList(bv);                        \
        int idx = (signed char)bv->pool;        \
        bv->next = FREELIST(idx);               \
        FREELIST(idx) = bv;                     \
    }                                           \
} while (0)

// @ 0x1009cc30 exact
void __fastcall GdfTermGenKillForAvail(unsigned char flag)
{
    if (!flag) {
        RELEASE(DD64);
        RELEASE(DD68);
        RELEASE(DD6C);
    }
    DD64 = 0;
    DD68 = 0;
    DD6C = 0;
}
