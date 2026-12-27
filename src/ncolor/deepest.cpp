// Select the loop containing the start of a nonzero-weight range.
// Ties in loop depth retain the earlier range. See minrange.cpp for the tables.
#include "context.h"
struct tagLOOP;
struct tagBLOCK {
    char pad_0[0xac];
    tagLOOP *loop;
};

struct tagNCOLRANGE {
    unsigned start, end;
    unsigned firstAppear, lastAppear;
    unsigned weight;
    int stopsInside;
};

// @ 0x10190d10 forced 0,1,2,5,6,7,3,4
tagLOOP *NColFindDeepestRange(int count)
{
    tagLOOP *best = 0;
    unsigned depth = 0;
    tagNCOLRANGE *range = tlsContext.tls_f668;
    if (count > 0) {
        do {
            if (range->weight && tlsContext.loopDepth[range->start] > depth) {
                depth = tlsContext.loopDepth[range->start];
                best = tlsContext.blocks[tlsContext.blockOf[range->start]]->loop;
            }
            ++range;
        } while (--count);
    }
    return best;
}
