// build: /GS
// Sorts the arcs of a function by their count, the largest first. What is sorted is an array of arc indices.
#include "probe_info.h"
#include <string.h>
#include <excpt.h>
#include "context.h"

static const tagMEMPOOL PogoPool = (tagMEMPOOL)8;
enum { STACK_OVERFLOW = 0xc00000fd };

extern AccessControlled<tagARC **, ValidateNoWorkerWrite> g_103fa1e8;     // the arcs by index
extern AccessControlled<unsigned *, ValidateNoWorkerWrite> g_103fa1ec;    // the order of the indices

static __forceinline void Swap(unsigned *order, long a, long b)
{
    unsigned index = order[a];
    order[a] = order[b];
    order[b] = index;
}

// @ 0x10206e00 forced counts entry=1000 bi@1.0=0:0:0 fill L2#1=1/999 L2#2=1/999; speed off; shrinkwrap off; prio ?g_103fa1e8@@3PAPAUtagARC@@A$1 first; prio ?g_103fa1ec@@3PAIA$1 first
void __fastcall PogoQuickSortArcsRec(long low, long high)
{
    while (low >= 0 && low < high) {
        Swap(g_103fa1ec.value, low, (low + high) / 2);
        long last = low;
        for (long i = low + 1; i <= high; i++)
            if (g_103fa1e8.value[g_103fa1ec.value[i]]->count > g_103fa1e8.value[g_103fa1ec.value[low]]->count)
                Swap(g_103fa1ec.value, ++last, i);
        Swap(g_103fa1ec.value, low, last);
        PogoQuickSortArcsRec(low, last - 1);
        low = last + 1;
    }
}

// @ 0x10206d30 exact
void __fastcall PogoQuickSortArcs(tagARC ***arcs, unsigned **order, long low, long high)
{
    g_103fa1e8.value = (tagARC **)getmem(PogoPool, ((unsigned &)tlsContext.arcCount) * 4);
    g_103fa1ec.value = (unsigned *)getmem(PogoPool, ((unsigned &)tlsContext.arcCount) * 4);
    memcpy(g_103fa1e8.value, *arcs, ((unsigned &)tlsContext.arcCount) * 4);
    memcpy(g_103fa1ec.value, *order, ((unsigned &)tlsContext.arcCount) * 4);
    __try {
        PogoQuickSortArcsRec(0, high);
    } __except (_exception_code() == STACK_OVERFLOW) {
        return;             // too deep: the arcs keep their order
    }
    *arcs = g_103fa1e8.value;
    *order = g_103fa1ec.value;
}
