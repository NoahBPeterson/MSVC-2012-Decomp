// Assigning hot blocks to clusters.
#include "fleet/ncolor_internal_s003.h"
#include "context.h"

struct ClusterSlot {
    unsigned first;                                 // 0x0
    unsigned second;                                // 0x4
    char pad[0x10];                                 // total 0x18
};

// @ 0x10220f60 exact
int NColAddingHotTraceToCluster(tagBLOCK *block, unsigned cluster)
{
    tagNCOLTRACE *t = ((tagNCOLBLOCKDATA *&)tlsContext.blockData)[block->cluster].trace;
    if (!t)
        return 0;
    tagBV *bv = (tagBV *)t->blocks;
    tagSBVNEXTPOS pos;
    unsigned b = SbvNextEx(bv, &pos);
    while (b != (unsigned)-1) {
        if (((unsigned *&)tlsContext.appearances)[b])
            return 0;
        if (tlsContext.tls_f680[b].first == cluster && tlsContext.tls_f680[b].second == cluster)
            return 0;
        b = SbvNextEx(0, &pos);
    }
    return 1;
}
