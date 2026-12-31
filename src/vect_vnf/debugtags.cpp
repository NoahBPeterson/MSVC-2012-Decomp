// Copying a tuple's debug tags and region (vectoriser).
#include "tuple.h"
struct tagREGION;

// @ 0x1004d700 exact
void __fastcall VNF_CopyDebugTagsAndRegion(Tuple *dst, Tuple *src)
{
    Tuple::CopyDebugTags(dst, src);
    dst->set_region(src->region);
}
