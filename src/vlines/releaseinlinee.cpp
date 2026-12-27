// Starts a line map afresh after an inlined function (vlines.obj).
#include "context.h"
struct tagFUNC;
struct tagLINERANGE {
    tagLINERANGE *next;             // 0x0
};

tagLINERANGE *LinVirtualToLineRange(unsigned long line);

// @ 0x101977d0 forced 0,2,3,1
void LinReleaseInlineeLineNumber(tagFUNC *, unsigned long line, unsigned short *filename)
{
    tagLINERANGE *range = LinVirtualToLineRange(line);
    if (!range)
        tlsContext.freeRanges = 0;
    else
        range->next = 0;
    tlsContext.firstRange = range;
    tlsContext.lastRange = range;
    ((unsigned short *&)tlsContext.fileName) = filename;
    tlsContext.tls_11544 = 1;
    tlsContext.highestVirtualLine = line;
    tlsContext.tls_11554 = 0;
}
