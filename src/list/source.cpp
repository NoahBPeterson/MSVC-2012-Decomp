// build: /GS
#include "list.h"
#include "context.h"

// Print a range of source lines into the listing.
// @ 0x101cffb0 exact
void LiPrintRangeSrcLines(unsigned long first, unsigned long last)
{
    char line[0x804];
    tlsContext.column = 0;
    LiPrint(szNewline);
    for (unsigned long n = first; n <= last; ++n) {
        unsigned char done = !LiGetSrcLine(line, n);
        if (!line[0])
            return;
        LiStartComment();
        tlsContext.column += LiPrint(" %-5lu: %s", n, line);
        while (!done && line[0]) {
            done = !LiGetSrcLine(line, n);
            tlsContext.column += LiPrint("%s", line);
        }
    }
    tlsContext.column = 0;
    LiPrint(szNewline);
}
