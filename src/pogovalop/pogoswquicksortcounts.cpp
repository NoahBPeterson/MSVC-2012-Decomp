// Sorts the values of a probe by how often each was seen, most often first.
#include "probeinfo.h"

static __forceinline void Swap(tagPROBEINFO *info, long a, long b)
{
    __int64 count = (*info->value.counts)[a];
    (*info->value.counts)[a] = (*info->value.counts)[b];
    (*info->value.counts)[b] = count;
    long value = (long)(*info->value.values)[a];
    (*info->value.values)[a] = (*info->value.values)[b];
    (*info->value.values)[b] = value;
}
// @ 0x1021cb00 forced 0,10,1,2,3,4,5,6,7,8,9,11; frame align pad
void PogoSwQuickSortCounts(tagPROBEINFO *info, long low, long high)
{
    if (low < 0 || low >= high)
        return;
    Swap(info, low, (low + high) / 2);
    long last = low;
    for (long i = low + 1; i <= high; i++)
        if ((*info->value.counts)[i] > (*info->value.counts)[low])
            Swap(info, ++last, i);
    Swap(info, low, last);
    PogoSwQuickSortCounts(info, low, last - 1);
    PogoSwQuickSortCounts(info, last + 1, high);
}
