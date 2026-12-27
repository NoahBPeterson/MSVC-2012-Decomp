// Merge the equal-weight blocks found by NColBuildTraces.
// NColSetBlockTrace takes over all of a block's old trace, so the second
// membership check must observe the first call's changes.
#include "fleet/ncolor_internal_s003.h"
#include "context.h"

// @ 0x102223e0 forced frame align pad
void NColMergeTraces(int a, int b)
{
    tagNCOLBLOCKDATA *ba = &((tagNCOLBLOCKDATA *&)tlsContext.blockData)[a];
    tagNCOLBLOCKDATA *bb = &((tagNCOLBLOCKDATA *&)tlsContext.blockData)[b];
    tagNCOLTRACE *t = ba->trace;
    if (!t) {
        t = bb->trace;
        if (!t)
            t = NColNewTrace();
    }
    if (ba->trace != t)
        NColSetBlockTrace(t, a);
    if (bb->trace != t)
        NColSetBlockTrace(t, b);
}
