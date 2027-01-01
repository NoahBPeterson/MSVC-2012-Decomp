// Prints the source lines that belong to a line of the listing.
// build: ltcg
#include "fesymbol.h"
#include "context.h"

void LiPrintRangeSrcLines(unsigned long, unsigned long);

// The listed line before `line` (0x101ce850, open in prevline.cpp). This does the same as the original with other
// instructions. What the caller below needs from it is that it leaves ecx alone, as the original does; the restart
// written with ?: does here, with an if it does not.
__declspec(noinline) unsigned long LiGetPrevLine(unsigned long line)
{
    if (tlsContext.firstLine->line == line)
        return tlsContext.firstLine->line - 1;
    // Start over when the last stop does not lie before the line.
    tlsContext.curLine = tlsContext.curLine->line >= line ? tlsContext.firstLine : tlsContext.curLine;
    while (tlsContext.curLine->next_4->line < line)
        tlsContext.curLine = tlsContext.curLine->next_4;
    return tlsContext.curLine->line;
}

// @ 0x101ceee0 forced frame align pad
void LiPrintAssocSrcLines(unsigned long line)
{
    if (tlsContext.curLine && tlsContext.firstLine)
        LiPrintRangeSrcLines(LiGetPrevLine(line) + 1, line);
}
