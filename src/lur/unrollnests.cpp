// Unrolling of a loop nest, lur.obj.
#include "loop.h"
struct tagFUNC;

void __fastcall LoptCalcInit();
void __fastcall LoptScratchInit();
void __fastcall LoptScratchClear();
int __fastcall LurUnrollLoop(tagFUNC *func, tagLOOP *loop);

// @ 0x1015b8c0 exact
int __fastcall LurUnrollNests(tagFUNC *func, tagLOOP *loop)
{
    int changed = 0;
    LoptCalcInit();
    LoptScratchInit();
    for (; loop; loop = loop->next) {
        changed |= LurUnrollNests(func, loop->child);
        changed |= LurUnrollLoop(func, loop);
        LoptScratchClear();
    }
    return changed;
}
