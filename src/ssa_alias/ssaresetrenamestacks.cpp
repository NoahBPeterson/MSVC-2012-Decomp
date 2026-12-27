// Frees the rename entries and gives one class of values new, empty rename stacks.
#include "context.h"
enum SSACLASS { SSA_1 = 1, SSA_3 = 3 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    unsigned char pool;
};
struct MEMALLO;
struct pool_header {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
};
struct tagOPTRENAME;
enum tagMEMPOOL { POOL_24 = 24 };
void freelst(MEMALLO *memory, pool_header *pool);
char *getmem(unsigned pool, unsigned size);
tagBV *BvAllocPbv(tagMEMPOOL pool);
static __forceinline tagBV *AllocBv(tagMEMPOOL pool)
{
    tagBV *bv = BvAllocPbv(pool);
    bv->pool = pool;
    return bv;
}
// @ 0x1005ff90 forced 0,1,4,6,7,10,12,2,3,8,9/5,11; conv ?freelst@@YIXPAUMEMALLO@@PAUpool_header@@@Z dead=0
void SsaResetRenameStacks(SSACLASS cls)
{
    pool_header *pool = &((pool_header &)tlsContext.pools[0x78]);
    freelst(0, pool);
    pool->field_0 = 0;
    pool->field_8 = 0;
    pool->field_4 = 0;
    pool->field_10 = 0;
    pool->field_c = 0;
    ((int &)tlsContext.firstFreeNode[0x18]) = 0;
    ((int &)tlsContext.lastFreeNode[0x18]) = 0;
    ((int &)tlsContext.freeVectors[0x18]) = 0;
    if (cls == SSA_3) {
        tlsContext.killsBySymbol = (tagOPTRENAME **)getmem(24, tlsContext.nameCount * 4);
        tlsContext.stacks = 0;
        tlsContext.tls_11468 = 0;
    } else if (cls == SSA_1) {
        tlsContext.killsBySymbol = 0;
        tlsContext.stacks = (tagOPTRENAME **)getmem(24, tlsContext.tls_11498 * 4);
        tlsContext.tls_11468 = 0;
    } else {
        tlsContext.killsBySymbol = (tagOPTRENAME **)getmem(24, tlsContext.nameCount * 4);
        tlsContext.stacks = (tagOPTRENAME **)getmem(24, tlsContext.tls_11498 * 4);
        tlsContext.tls_11468 = (tagOPTRENAME **)getmem(24, tlsContext.tls_11498 * 4);
    }
    ((void **&)tlsContext.renames) = (void **)getmem(24, tlsContext.tls_114a8 * 4);
    if (cls == SSA_3) {
        tlsContext.stacksInUse = AllocBv(POOL_24);
        tlsContext.tls_11478 = 0;
        tlsContext.indirects = 0;
    } else if (cls == SSA_1) {
        tlsContext.stacksInUse = 0;
        tlsContext.tls_11478 = AllocBv(POOL_24);
        tlsContext.indirects = 0;
    } else {
        tlsContext.stacksInUse = AllocBv(POOL_24);
        tlsContext.tls_11478 = AllocBv(POOL_24);
        tlsContext.indirects = AllocBv(POOL_24);
    }
}

