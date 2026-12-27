// Expand block boundary clusters into live ranges. A gap inside one
// block splits a live-through range at the local end and restart.
#include "context.h"
struct tagNCOLCLUSTER {
    tagNCOLCLUSTER *next;
    unsigned id;
    unsigned first, last;
    unsigned start, end;
    unsigned field_18, field_1c;
};
struct ClusterSlot {
    unsigned first, last;
    unsigned start, end;
    char pad_10[8];
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear, weight;
    int stopsInside;
};

// The original loads both table pointers again for every field it reads, and only a slot's first field is read through
// the plain table (its address then has the index first).
static __forceinline ClusterSlot *Slots()
{
    return *(ClusterSlot *volatile *)&tlsContext.tls_f680;
}
static __forceinline BlockData *Blocks()
{
    return *(BlockData *volatile *)&tlsContext.blockData;
}

// @ 0x1018d6a0 forced 0,5,6,7,13,17,18,19,8,9,11,15,16,14,1,3,12,2,4,10; reg _last$1 ebx; reg _count$1 edi; prio _last$1 first; prio _count$1 first; order 9 2 < 1
int NColCopyClusterToRangesArray(tagNCOLRANGE *out, tagNCOLCLUSTER *cluster)
{
    unsigned first = cluster->first;
    unsigned last = cluster->last;
    unsigned id = cluster->id;
    if (first == last && (tlsContext.tls_f680[first].first != id || Slots()[first].last != id)) {
        out->stopsInside = Slots()[first].last != id;
        out->begin = cluster->start;
        out->end = cluster->end;
        return 1;
    }

    int count = 0;
    for (unsigned i = first; i <= last; ++i) {
        if (tlsContext.tls_f680[i].first == id) {
            out->begin = Blocks()[i].start;
            if (Slots()[i].last == id) {
                if (Slots()[i].end) {
                    out->stopsInside = 1;
                    out->end = Slots()[i].end;
                    ++count;
                    ++out;
                    out->begin = Slots()[i].start;
                }
                out->end = Blocks()[i + 1].start - 1;
                out->stopsInside = 0;
            } else {
                out->end = Slots()[i].end;
                out->stopsInside = 1;
            }
        } else if (Slots()[i].last == id) {
            out->stopsInside = 0;
            out->begin = Slots()[i].start;
            out->end = Blocks()[i + 1].start - 1;
        } else {
            continue;
        }
        ++count;
        ++out;
    }
    return count;
}
