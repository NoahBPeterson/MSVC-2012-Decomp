// build: ltcg
// UWEmitLocBeforeFL (unwindmd.obj): the location in front of a function's instruction.
#include "unwind.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct initil;
enum INIT_TYPE { IT_12 = 0x12 };
initil **InitCreateSymbolicSubrec(initil **out, tagSYMBOL *symbol, long offset, char size, INIT_TYPE type);

// The next two as in unwindmd/locations.cpp. They stand here because the whole-program link knows which registers they
// leave alone.
__declspec(noinline) tagSEGDSCR *UWGetSegDesc(int segment)
{
    return &tls_119f8[segment];
}

__declspec(noinline) int UWIsSepSeg(tagSEGDSCR *segment)
{
    if (segment->symbol == *segment->primary)
        return 0;
    return (unsigned char)~segment->symbol->flags >> 7;
}

// @ 0x10115000 open 94% regalloc: one register is left. With a single return at the end (91% unforced, two returns give 94%), `frame align pad`, `reg t177 edx` (the byte) and `reg t179 ebx` (segment[-1].base), all but the block order and that ebx agree: the original has eax there, yet saves ebx. Nothing tried makes ebx used and then unused (a local for the segment number, a second segment pointer, spilling out or symbol)
initil **UWEmitLocBeforeFL(initil **out, tagFUNCLOC *loc)
{
    tagSEGDSCR *segment = UWGetSegDesc(loc->segment);
    Tuple *tuple = loc->tuple;
    _ReadWriteBarrier();
    tagSYMBOL *symbol = (tagSYMBOL *)segment->symbol;
    _ReadWriteBarrier();
    long offset = loc->field_4 - (unsigned char)tuple->field_24;
    if (loc->segment && UWIsSepSeg(segment)) {
        offset -= segment[-1].base->field_4;
        return InitCreateSymbolicSubrec(out, symbol, offset, 4, IT_12);
    }
    return InitCreateSymbolicSubrec(out, symbol, offset, 4, IT_12);
}
