#include "tuple.h"
struct tagFUNCLOC;
struct tagREGION {
    int field_0;
    int kind;
    char field_8[0x24];
    tagFUNCLOC *location;
    char field_30[0x2c];
    class Tuple *filter;
};
tagFUNCLOC *UWGetFuncLoc(Tuple *t);

// Notes where the handler of a __try region begins.
// @ 0x101b40a0 forced 0,2,4,5,6,3,7,1
void RgnMdOpenSehRegion(Tuple *t, tagREGION *region)
{
    if (!(t->flags & 1))
        t = Tuple::FindNextInstr(t);
    if (region->kind == 3)
        region->filter = t;
    else if (region->kind == 4 && !region->location)
        region->location = UWGetFuncLoc(t);
}
