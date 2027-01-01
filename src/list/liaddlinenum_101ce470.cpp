#include "context.h"
#include "fesymbol.h"

char *__fastcall getmem(unsigned, unsigned);

// @ 0x101ce470 exact
void __fastcall LiAddLineNum(unsigned long line)
{
    if (!((tagSYMBOL * volatile&)tlsContext.firstLine) || ((tagSYMBOL * volatile&)tlsContext.firstLine)->line > line) {
        tagSYMBOL *entry = reinterpret_cast<tagSYMBOL *>(getmem(sizeof(unsigned long) + sizeof(tagSYMBOL *), 8));
        entry->line = line;
        entry->next_4 = ((tagSYMBOL * volatile&)tlsContext.firstLine);
        tlsContext.curLine = entry;
        ((tagSYMBOL * volatile&)tlsContext.firstLine) = entry;
    } else {
        if (tlsContext.curLine->line > line)
            tlsContext.curLine = ((tagSYMBOL * volatile&)tlsContext.firstLine);
        while (tlsContext.curLine->next_4 && tlsContext.curLine->next_4->line <= line)
            tlsContext.curLine = tlsContext.curLine->next_4;
        if (tlsContext.curLine->line != line) {
            tagSYMBOL *entry = reinterpret_cast<tagSYMBOL *>(getmem(sizeof(unsigned long) + sizeof(tagSYMBOL *), 8));
            entry->line = line;
            entry->next_4 = tlsContext.curLine->next_4;
            tlsContext.curLine->next_4 = entry;
            tlsContext.curLine = entry;
        }
    }
}
