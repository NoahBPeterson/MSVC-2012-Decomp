#include "context.h"
struct tagSYMBOL {
    unsigned long line;
    tagSYMBOL *next;
};

char *__fastcall getmem(unsigned, unsigned);

// @ 0x101ce470 exact
void __fastcall LiAddLineNum(unsigned long line)
{
    if (!((tagSYMBOL * volatile&)tlsContext.firstLine) || ((tagSYMBOL * volatile&)tlsContext.firstLine)->line > line) {
        tagSYMBOL *entry = reinterpret_cast<tagSYMBOL *>(getmem(sizeof(tagSYMBOL), 8));
        entry->line = line;
        entry->next = ((tagSYMBOL * volatile&)tlsContext.firstLine);
        tlsContext.curLine = entry;
        ((tagSYMBOL * volatile&)tlsContext.firstLine) = entry;
    } else {
        if (tlsContext.curLine->line > line)
            tlsContext.curLine = ((tagSYMBOL * volatile&)tlsContext.firstLine);
        while (tlsContext.curLine->next && tlsContext.curLine->next->line <= line)
            tlsContext.curLine = tlsContext.curLine->next;
        if (tlsContext.curLine->line != line) {
            tagSYMBOL *entry = reinterpret_cast<tagSYMBOL *>(getmem(sizeof(tagSYMBOL), 8));
            entry->line = line;
            entry->next = tlsContext.curLine->next;
            tlsContext.curLine->next = entry;
            tlsContext.curLine = entry;
        }
    }
}
