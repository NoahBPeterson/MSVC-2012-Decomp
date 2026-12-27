// Gives the virtual line number of a physical line, opening a new range of lines where the last one cannot grow.
#include "context.h"
struct tagLINERANGE {
    tagLINERANGE *next, *prev;
    unsigned long start, end;
    unsigned long physical;
    const unsigned short *filename;
    void *field_18;
    void *frame;
    int field_20;
};
char *getmem(unsigned, unsigned);
// @ 0x10198a60 forced 0,2,3,4,5,6,7,8,10,15,11,13,14,1,9,12; shrinkwrap off; reg _line$1 edi; reg _range$1 edx; reg _number$2 ebx; recalc _physical$1 off
unsigned long LinSetLinenum(unsigned long line)
{
    if (!line)
        return 0;
    tagLINERANGE *last = ((tagLINERANGE * volatile&)tlsContext.firstRange);
    if (last && !tlsContext.tls_11544 && last->filename == tlsContext.fileName && last->field_20 == ((int &)tlsContext.tls_11554)) {
        unsigned long physical = last->physical;
        unsigned long limit = last->end - last->start + physical;
        if (line >= limit && line <= limit + 1000) {
            unsigned long number = last->start - physical + line;
            if (number > tlsContext.highestVirtualLine) {
                last->end = number;
                tlsContext.highestVirtualLine = number;
            }
            return number;
        }
    }
    tagLINERANGE *range = (tagLINERANGE *)getmem(0, sizeof(tagLINERANGE));
    tlsContext.tls_11544 = 0;
    tlsContext.highestVirtualLine++;
    unsigned long number = tlsContext.highestVirtualLine;
    if (!((tagLINERANGE * volatile&)tlsContext.firstRange))
        tlsContext.freeRanges = range;
    else
        ((tagLINERANGE * volatile&)tlsContext.firstRange)->next = range;
    range->physical = line;
    range->start = number;
    range->end = number;
    range->filename = tlsContext.fileName;
    range->field_18 = ((void *&)tlsContext.tls_11550);
    range->field_20 = ((int &)tlsContext.tls_11554);
    range->prev = ((tagLINERANGE * volatile&)tlsContext.firstRange);
    ((tagLINERANGE * volatile&)tlsContext.firstRange) = range;
    return number;
}
