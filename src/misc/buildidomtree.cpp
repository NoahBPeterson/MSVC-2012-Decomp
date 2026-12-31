// Builds the immediate dominator tree for a function's basic blocks.
#include "func.h"
#include "block.h"
#include "context.h"
class Tuple;



template <int N, class T>
T *__fastcall AllocateArray(unsigned int count);

void __fastcall MscDeriveDomTree(tagBLOCK *entry, tagBLOCK **idom, tagBLOCK **work, int flag);

// @ 0x1019b6b0 exact
tagBLOCK **__fastcall MscBuildIDomTree(tagFUNC *func)
{
    for (tagBLOCK *b = func->blocks->head; b; b = b->next)
        b->flags &= ~1u;
    tagBLOCK **idom = (tagBLOCK **)AllocateArray<8, Tuple *>(tlsContext.blockCount);
    tagBLOCK **work = (tagBLOCK **)AllocateArray<8, Tuple *>(tlsContext.blockCount + 1);
    MscDeriveDomTree(func->blocks->head, idom, work, 0);
    return idom;
}
