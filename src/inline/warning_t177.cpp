// Taking a warning record from the free list, or allocating a new one.
#include "context.h"
char *__fastcall getmem(unsigned pool, unsigned size);

struct tagINL_WARNING {
    tagINL_WARNING *next;
    char pad_4[0x20 - 4];
};
// Volatile keeps the store to this slot after the pop of edi, as the original has it.

// @ 0x10196440 forced 0,1,3,2
tagINL_WARNING *__fastcall InlAllocWarning()
{
    tagINL_WARNING *w = tlsContext.warningFree;
    if (!w)
        w = (tagINL_WARNING *)getmem(8, 0x20);
    else
        tlsContext.warningFree = w->next;
    return w;
}

// @ 0x1019ddb0 forced 0,2,1
void __fastcall InlFreeAllWarnings(tagINL_WARNING *w, tagINL_WARNING **out)
{
    tagINL_WARNING *cur = tlsContext.warningHead;
    while (cur) {
        tagINL_WARNING *next = cur->next;
        cur->next = tlsContext.warningFree;
        tlsContext.warningFree = cur;
        cur = next;
    }
    tlsContext.warningHead = w;
    ((tagINL_WARNING ** volatile&)tlsContext.warningTail) = out;
}
