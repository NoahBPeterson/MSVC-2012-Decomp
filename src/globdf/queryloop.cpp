// globdf.obj: code motion queries on nested loops.
#include "tuple.h"

struct tagLOOP {
    tagLOOP *next;                // 0
    tagLOOP *field_4;             // 4
    char pad_8[8];                // 0x8..0xf
    void *field_10;               // 0x10
    char pad_14[8];               // 0x14..0x1b
    void *field_1c;               // 0x1c
};


unsigned char __fastcall GdfQueryCodeMotionInNestedLoops(tagLOOP *loop);

// @ 0x1015d190 forced 0,6,7,9,10,1,8,2,4,5,3~
unsigned char GdfQueryCodeMotionInNestedLoops(tagLOOP *loop)
{
    if (!loop)
        return 0;
    if (Tuple::FindNextInstrBB((Tuple *)*(void **)((char *)loop->field_10 + 0x1c)))
        return 1;
    if (loop->field_1c) {
        if (Tuple::FindNextInstrBB((Tuple *)*(void **)((char *)loop->field_1c + 0x1c)))
            return 1;
    }
    if (GdfQueryCodeMotionInNestedLoops(loop->field_4))
        return 1;
    return GdfQueryCodeMotionInNestedLoops(loop->next);
}
