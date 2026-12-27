// build: ltcg
// Virtual-to-physical line translation (vlines.obj): linked with LinVirtualToLineRange so LTCG keeps ecx across the call.
#include "vlines.h"
#include "context.h"

// Real LinVirtualToLineRange body (src/vlines/ranges.cpp): reads ecx without modifying it.
__declspec(noinline) tagLINERANGE *__fastcall LinVirtualToLineRange(unsigned long virtualLine)
{
    if (!virtualLine || virtualLine > ((unsigned &)tlsContext.highestVirtualLine))
        return 0;
    tagLINERANGE *r = tlsContext.lastRange;
    if (!r)
        r = tlsContext.firstRange;
    while (r) {
        if (virtualLine < r->start)
            r = r->prev;
        else if (virtualLine > r->end)
            r = r->next;
        else {
            tlsContext.lastRange = r;
            return r;
        }
    }
    return 0;
}

// @ 0x101ee0a0 exact
unsigned long __fastcall LinVirtualToPhysicalLine(unsigned long virtualLine)
{
    tagLINERANGE *range = LinVirtualToLineRange(virtualLine);
    if (!range)
        return 0;
    return range->physical - range->start + virtualLine;
}
