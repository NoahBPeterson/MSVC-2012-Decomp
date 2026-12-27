// Numbering the blocks of a depth-first-ordered flow graph.
#include "fleet/flowblocks_t192.h"
#include "context.h"

unsigned short *__fastcall SSGetUnameW(tagSYMBOL *);
__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x101087a0 forced 0,2,3,1,4,5,6,8/7
void __fastcall FgNumberBlocksDFO(tagFUNC *func)
{
    int count = 0;
    for (tagBLOCK *b = func->graph->first; b; b = b->next) {
        if (!(b->field_18[0] & 1))
            b->number = -1;
    }
    for (tagBLOCK *b = func->graph->dfoHead; b; b = b->dfoNext)
        b->number = count++;
    if (count >= 0x7fffffff)
        fatal(0x35, SSGetUnameW(func->symbol));
    ((int &)tlsContext.blockCount) = count;
}
