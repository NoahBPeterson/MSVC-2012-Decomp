// build: ltcg
// The listed source line before a given one. The thread keeps the list and the node of the last search.
#include "context.h"
struct tagSYMBOL {
    volatile unsigned long line;
    tagSYMBOL *next;
};

// @ 0x101ce850 forced headmerge L7#2 off
unsigned long LiGetPrevLine(unsigned long line)
{
    tagSYMBOL *first = tlsContext.firstLine;
    if (first->line == line)
        return first->line - 1;
    if (((tagSYMBOL * volatile&)tlsContext.curLine)->line >= line)
        ((tagSYMBOL * volatile&)tlsContext.curLine) = tlsContext.firstLine;
    while (((tagSYMBOL * volatile&)tlsContext.curLine)->next->line < line)
        ((tagSYMBOL * volatile&)tlsContext.curLine) = ((tagSYMBOL * volatile&)tlsContext.curLine)->next;
    return ((tagSYMBOL * volatile&)tlsContext.curLine)->line;
}
