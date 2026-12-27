// build: ltcg
// UWEmitLocAfterFL (unwindmd.obj): the location behind a function's instruction.
#include "unwind.h"
#include "context.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct initil;
enum INIT_TYPE { IT_12 = 0x12 };
initil **InitCreateSymbolicSubrec(initil **out, tagSYMBOL *symbol, long offset, char size, INIT_TYPE type);

// The next two as in unwindmd/locations.cpp. They stand here because the whole-program link knows which registers they
// leave alone.
__declspec(noinline) tagSEGDSCR *UWGetSegDesc(int segment)
{
    return &tlsContext.tls_119f8[segment];
}

__declspec(noinline) int UWIsSepSeg(tagSEGDSCR *segment)
{
    if (segment->symbol == *segment->primary)
        return 0;
    return (unsigned char)~segment->symbol->flags >> 7;
}

// @ 0x10114fb0 forced 0,3,1/2
initil **UWEmitLocAfterFL(initil **out, tagFUNCLOC *loc)
{
    tagSEGDSCR *segment = UWGetSegDesc(loc->segment);
    tagSYMBOL *symbol = (tagSYMBOL *)segment->symbol;
    _ReadWriteBarrier();            // the original reads symbol here, in front of the call
    long offset = loc->field_4 + ((unsigned char)loc->field_10 & 0xf);
    if (loc->segment && UWIsSepSeg(segment))
        offset -= segment[-1].base->field_4;
    return InitCreateSymbolicSubrec(out, symbol, offset, 4, IT_12);
}
