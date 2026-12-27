#include "flowblocks.h"
#include "context.h"

struct INTERVAL_LIST {
    __int64 low, high, cost;
    INTERVAL_LIST *next;
};

class btopt {
    tagFUNC *func;
    char field_4[0x18];
    tagBLOCK *lastBlock;
    char field_20[0x20];
    unsigned __int64 mask;
    char field_48[0x18];
    tagBV *blocks;
    int field_64;
    INTERVAL_LIST *freeIntervals;
    char field_6c[0x1b00 - 0x6c];
    unsigned __int64 sunflowerMask;
    unsigned __int64 field_1b08;
    unsigned __int64 offset;
    char field_1b18[0x2da8 - 0x1b18];
    int field_2da8;

    int isPowerOfTwo(unsigned __int64);
    int BtIsSunflowerOffsetAtFirstArg(unsigned __int64, unsigned __int64);
    INTERVAL_LIST *addNewInterval(__int64, __int64, __int64, INTERVAL_LIST *);
    int BtIdentifyGroup(tagBLOCK *);
    int BTComputeSATs();
    void BtCodeGen();
public:
    btopt(tagFUNC *);
};

char *getmem(unsigned, unsigned);
enum tagMEMPOOL { IntervalPool = 8 };
struct tagBV {
    void *head;
    unsigned char pool;
};
tagBV *BvAllocPbv(tagMEMPOOL);
void freemem(tagMEMPOOL);
void GoptRebuildFlowGraph(tagFUNC *, unsigned char);
void GdfInitFlowGraph(tagFUNC *, int);

// @ 0x10042610 forced 0,1,3,2
int btopt::BtIsSunflowerOffsetAtFirstArg(unsigned __int64 a, unsigned __int64 b)
{
    unsigned __int64 delta = (b - a) & mask;
    if (!isPowerOfTwo(delta))
        return 0;
    offset = a;
    sunflowerMask = ~delta & mask;
    return 1;
}

// @ 0x10043240 forced 0,4,1,2,3; swap 21; speed off
INTERVAL_LIST *btopt::addNewInterval(__int64 low, __int64 high, __int64 cost, INTERVAL_LIST *next)
{
    if (!freeIntervals) {
        freeIntervals = (INTERVAL_LIST *)getmem(IntervalPool, 128 * sizeof(INTERVAL_LIST));
        for (int i = 0; i < 127; ++i)
            freeIntervals[i].next = &freeIntervals[i + 1];
        freeIntervals[127].next = 0;
    }
    INTERVAL_LIST *item = freeIntervals;
    freeIntervals = item->next;
    item->low = low;
    item->high = high;
    item->cost = cost;
    item->next = next;
    return item;
}

// @ 0x10102b70 forced 0,4,1,2,3,5,7,6; reg f ebx; reg block edi; speed off
btopt::btopt(tagFUNC *f)
{
    func = f;
    field_2da8 = tlsContext.profileMode == 2;
    freeIntervals = 0;
    tagBV *bv = BvAllocPbv(IntervalPool);
    bv->pool = IntervalPool;
    blocks = bv;
    tagBLOCK *block = f->graph->first;
    while (block) {
        int found = BtIdentifyGroup(block);
        block = lastBlock->next;
        if (found && BTComputeSATs())
            BtCodeGen();
    }
    freemem(IntervalPool);
    if (tlsContext.rebuildGraph) {
        GoptRebuildFlowGraph(f, 0);
        GdfInitFlowGraph(f, 1);
    }
}
