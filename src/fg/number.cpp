// Numbering the blocks of a flow graph.
#include "flowblocks.h"
#include "context.h"

struct tagSYMBOL;

__declspec(noreturn) void __cdecl fatal(int code, ...);
void __cdecl warning(unsigned flags, int code, ...);
unsigned short *__fastcall SSGetUnameW(tagSYMBOL *);

// @ 0x1010b900 forced 0,1,2,6,7/3,4,5
int __fastcall FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *sym, int verbose)
{
    int count = 0;
    for (tagBLOCK *b = graph->first; b; b = b->next)
        b->number = count++;
    if (count >= 0x7fffffff) {
        if (verbose)
            fatal(0x35, SSGetUnameW(sym));
        warning(4, 0x2d9);
        return 0;
    }
    ((int &)tlsContext.blockCount) = count;
    return 1;
}
