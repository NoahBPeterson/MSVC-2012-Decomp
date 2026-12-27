// Dead-store removal entry point.
#include "tuple.h"
#include "context.h"

struct tagBLOCK;
struct tagLOOP {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    tagBLOCK *field_10;
    tagBLOCK *field_14;
};

tagBLOCK *LoptGetLastBlock(tagLOOP *loop);
void GdfRemoveDeadStores(tagBLOCK *block, tagBLOCK *last);

// @ 0x10106240 forced 0,2,3,5,4,1
void LoptDeadStores(tagLOOP *loop, int flags)
{
    if (flags & 2)
        tlsContext.skipFour = 1;
    tagBLOCK *inner = (flags & 1) ? loop->field_10 : loop->field_14;
    GdfRemoveDeadStores(inner, LoptGetLastBlock(loop));
    tlsContext.skipFour = 0;
}
