// globdf.obj: finding the start block of a loop.
#include "block.h"


tagBLOCK *__fastcall FgFindBackArcDest(tagBLOCK *block);

// Superseded by src/globdf/loopstart.cpp (open 90%).
tagBLOCK *GdfFindStartOfLoop(tagBLOCK *start)
{
    tagBLOCK *best = FgFindBackArcDest(start);
    for (tagBLOCK *b = start; b && b != best; b = b->prev) {
        if (!b->incoming)
            continue;
        int depth = *(int *)((char *)b->incoming + 0xb8);
        for (tagBLOCK *p = b; p; p = p->next) {
            if (!p->incoming || *(int *)((char *)p->incoming + 0xb8) <= depth)
                break;
        }
        tagBLOCK *candidate = FgFindBackArcDest(b);
        if (*(int *)((char *)candidate + 0xb8) < *(int *)((char *)best + 0xb8))
            best = candidate;
    }
    return best;
}
