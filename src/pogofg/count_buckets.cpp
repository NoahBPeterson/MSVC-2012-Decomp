// build: ltcg
// The counts of the blocks of a function, sorted, and the counts that split the blocks into parts of equal size.
#include "flow_counts.h"
#include "context.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoUsingSweepDataOrPGCSpaceOverflowed;
extern "C" void *__cdecl memset(void *, int, unsigned);
struct tagPOGOCOUNTBUCKET {
    __int64 count;
    int number;                                         // 0x8: how many blocks have it
    int field_c;
};
tagPOGOCOUNTBUCKET *PogoFgGetCountBucket(tagPOGOCOUNTBUCKET **, tagPOGOCOUNTBUCKET *, __int64, int *);
CHECKED_READ(blockCount)

static __forceinline void Swap(tagPOGOCOUNTBUCKET *buckets, int a, int b)
{
    __int64 count = buckets[a].count;
    int number = buckets[a].number;
    buckets[a].count = buckets[b].count;
    buckets[a].number = buckets[b].number;
    buckets[b].count = count;
    buckets[b].number = number;
}

// @ 0x1020dea0 forced 0,1,2,3,4,5,6,8,9,10,11,12,13,22,14,15,17,18,19,16,20,21,23,7; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void PogoFgQSortBuckets(tagPOGOCOUNTBUCKET *buckets, int low, int high)
{
    while (low < high) {
        int left = low;
        int right = high;
        int middle = (low + high) / 2;
        __int64 pivot = buckets[middle].count;
        Swap(buckets, high, middle);
        while (left < right) {
            while (buckets[left].count <= pivot && left < right)
                left++;
            while (buckets[right].count >= pivot && right > left)
                right--;
            if (left < right)
                Swap(buckets, left, right);
        }
        Swap(buckets, right, high);
        PogoFgQSortBuckets(buckets, low, left - 1);
        low = right + 1;
    }
}

// @ 0x1020ed70 forced frame align on; reg _found$1 edx
void PogoFgThresholdComputation(tagFUNC *func)
{
    tagPOGOCOUNTBUCKET *byCount[256] = {0};
    tagPOGOCOUNTBUCKET *buckets =
        (tagPOGOCOUNTBUCKET *)getmem(8, tlsContext.blockCount * sizeof(tagPOGOCOUNTBUCKET));
    int count;
    {
        tagBLOCK *block = func->graph->first;
        int found = 0;
        for (; block; block = block->next) {
            if (block->count < 0 && !PogoUsingSweepDataOrPGCSpaceOverflowed)
                tlsContext.badCounts = 1;
            PogoFgGetCountBucket(byCount, buckets, block->count, &found)->number++;
        }
        count = found;
    }
    if (count > 1)
        PogoFgQSortBuckets(buckets, 0, count - 1);
    tlsContext.tls_10860 = buckets[count - 1].count;

    int parts = 7;
    if (Read_blockCount(&tlsContext) <= parts)
        parts = Read_blockCount(&tlsContext);
    __int64 step = tlsContext.tls_10860 / parts;
    int sum = 0;
    int bucket = 0;
    int i;
    for (i = 0; i < parts - 1; i++) {
        int limit = tlsContext.blockCount * (i + 1) / parts - 1;
        while (sum + buckets[bucket].number < limit) {
            sum += buckets[bucket].number;
            bucket++;
        }
        State()->thresholds[i] = buckets[bucket].count;
    }
    tlsContext.thresholds[i] = tlsContext.tls_10860;

    // Thresholds that are too close to the one before are dropped.
    int last = 0;
    i = 0;
    while (i < parts) {
        if (State()->thresholds[last] + step >= State()->thresholds[i]) {
            i++;
        } else {
            State()->thresholds[++last] = State()->thresholds[i];
            i++;
        }
    }
    tlsContext.thresholdCount = 0;
    while (tlsContext.thresholds[tlsContext.thresholdCount++] != tlsContext.tls_10860)
        ;
}
