// Numbering the arcs of a flow graph.
#include "fleet/flowblocks_t192.h"

extern __declspec(thread) int tls_dc48;
unsigned short *__fastcall SSGetUnameW(tagSYMBOL *);
__declspec(noreturn) void __cdecl fatal(int, ...);

// @ 0x1010b950 forced 0,1,2,3,4,5,7/6
int __fastcall FgNumberArcs(tagFUNC *func)
{
    int count = 0;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (tagARC *arc = block->outgoing; arc; arc = arc->nextOut)
            arc->field_24 = count++;
    }
    if (count >= 0x7fffffff)
        fatal(0x35, SSGetUnameW(func->symbol));
    tls_dc48 = count;
    return count;
}
