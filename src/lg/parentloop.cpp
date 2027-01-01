#include "loop.h"

// 1 when `parent` is the loop itself or one around it.
// @ 0x1004ab50 forced 0,3,4,1,2,6,7,5
int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent)
{
    for (; loop; loop = loop->parent)
        if (loop == parent)
            return 1;
    return 0;
}
