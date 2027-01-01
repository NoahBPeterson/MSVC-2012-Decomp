// Finding the block a loop ends at (whole-program link shows callees keep ecx/edx).
// build: ltcg
#include "loop.h"
#include "block.h"

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
extern volatile int g_lastblock_sink;

__declspec(noinline) tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b)
{
    (void)b;
    g_lastblock_sink = (int)a;
    return (tagGRAPHEDGE *)g_lastblock_sink;
}

__declspec(noinline) int __fastcall FgOutArcCount(tagBLOCK *block)
{
    (void)block;
    return g_lastblock_sink;
}

__declspec(noinline) int __fastcall FgInArcCount(tagBLOCK *block)
{
    return g_lastblock_sink + (int)block->next;
}

// @ 0x10106a00 forced 0,2,3,4,6,1,5; reg _b$1 esi
tagBLOCK *__fastcall LoptGetLastBlock(tagLOOP *loop)
{
    tagBLOCK *b = loop->field_1c;
    if (!b)
        b = (tagBLOCK *)loop->field_18_void;
    tagBLOCK *next = b->next;
    if (!GrFindEdge((tagGRAPHNODE *)b, (tagGRAPHNODE *)next))
        return b;
    if (FgOutArcCount(b) != 1)
        return b;
    if (FgInArcCount(next) == 1)
        b = next;
    return b;
}
