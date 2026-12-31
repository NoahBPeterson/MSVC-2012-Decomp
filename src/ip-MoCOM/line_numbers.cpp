#include "block.h"
#include "tuple.h"

struct tagGRAPH { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
};

namespace MoCOM {
// @ 0x1017b6e0 forced 0,3,1,4,5,6,7,9,10,14,15,16,11,12,13,2,8; reg first edi; reg entry ecx; reg current esi
void FixLineNumbers(tagFUNC *func)
{
    Tuple *first = func->graph->first->first;
    Tuple *entry = first->next;
    while (entry && entry->kind != 0x17)
        entry = entry->next;
    unsigned entryLine = entry->line;
    __assume(entryLine <= 0xffff); // Keep the widened load before the word test.
    if (!(unsigned short)entryLine)
        return;
    unsigned line = 0;
    for (Tuple *t = func->graph->last->last->prev; t != first; ) {
        Tuple *prev = t->prev;
        if (!(unsigned short)line) {
            line = t->line;
        } else {
            unsigned current = t->line;
            if ((unsigned short)current)
                line = current;
            else if (t->kind != 0x16 && t->kind != 0x1a)
                t->line = (unsigned short)line;
        }
        t = prev;
    }
}
}
