// build: ltcg
// The listed source line before a given one. The thread keeps the list and the node of the last search.
#include "context.h"
#include "fesymbol.h"

// @ 0x101ce850 forced headmerge L7#2 off
unsigned long LiGetPrevLine(unsigned long line)
{
    tagSYMBOL *first = tlsContext.firstLine;
    if ((volatile unsigned long &)first->line == line)
        return (volatile unsigned long &)first->line - 1;
    if ((volatile unsigned long &)((tagSYMBOL * volatile&)tlsContext.curLine)->line >= line)
        ((tagSYMBOL * volatile&)tlsContext.curLine) = tlsContext.firstLine;
    while ((volatile unsigned long &)((tagSYMBOL * volatile&)tlsContext.curLine)->next_4->line < line)
        ((tagSYMBOL * volatile&)tlsContext.curLine) = ((tagSYMBOL * volatile&)tlsContext.curLine)->next_4;
    return (volatile unsigned long &)((tagSYMBOL * volatile&)tlsContext.curLine)->line;
}
