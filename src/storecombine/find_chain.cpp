#include "chain_table.h"
#include "context.h"
struct SsaDefUses {
    int uses;
    int field_4, field_8;
};
int PpSsaAddStoreToChaintbl(Chaintbl &, Tuple *, int);
int PpSsaIsIntConst(Tuple *, __int64 *);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
int PpSsaFindChainFromStoreHelper(Chaintbl &, Tuple *, int, int);

// @ 0x1007dac0 forced 0,2,3,7,4,5,6,1; speed off
int PpSsaFindChainFromStore(Chaintbl &table, Tuple *store, int index)
{
    Tuple *src = store->src;
    if (!PpSsaAddStoreToChaintbl(table, store, index))
        return 0;
    if (PpSsaIsIntConst(src, 0))
        return 1;
    Tuple *dst;
    Tuple *def = PpSsaFindDef(src, &dst);
    int uses = tlsContext.uses[(unsigned)dst->field_14 >> 2].uses;
    if (uses == 1)
        return PpSsaFindChainFromStoreHelper(table, def, index, 1);
    return table.elementSize * uses >= table.minSize;
}
