#include "loop.h"
struct tagBLOCK;


// @ 0x101a12c0 forced 0,3,4,1,2,6,7,5
int BpIsExitBlock(tagLOOP *loop, tagBLOCK *block)
{
    for (tagBLOCKLIST *exit = loop->exits; exit; exit = exit->next)
        if (exit->block == block)
            return 1;
    return 0;
}
