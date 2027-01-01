// globdf.obj: code motion queries on nested loops.
#include "loop.h"
#include "tuple.h"



unsigned char __fastcall GdfQueryCodeMotionInNestedLoops(tagLOOP *loop);

// @ 0x1015d190 forced 0,6,7,9,10,1,8,2,4,5,3~
unsigned char GdfQueryCodeMotionInNestedLoops(tagLOOP *loop)
{
    if (!loop)
        return 0;
    if (Tuple::FindNextInstrBB((Tuple *)*(void **)((char *)loop->field_10_void + 0x1c)))
        return 1;
    if (loop->field_1c) {
        if (Tuple::FindNextInstrBB((Tuple *)*(void **)((char *)loop->field_1c + 0x1c)))
            return 1;
    }
    if (GdfQueryCodeMotionInNestedLoops(loop->child))
        return 1;
    return GdfQueryCodeMotionInNestedLoops(loop->next);
}
