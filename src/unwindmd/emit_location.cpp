// build: ltcg
// UWEmitLocBeforeFL (unwindmd.obj): the location in front of a function's instruction.
#include "unwind.h"
#include "context.h"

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

// @ 0x10115000 forced 0,3,1/2; frame align pad; recalcload symbol off
initil **UWEmitLocBeforeFL(initil **out, tagFUNCLOC *loc)
{
    tagSEGDSCR *segment = UWGetSegDesc(loc->segment);
    Tuple *tuple = loc->tuple;
    tagSYMBOL *symbol = (tagSYMBOL *)segment->symbol;
    unsigned char size = (unsigned char)tuple->field_24;
    __assume(size != 0);            // keeps the byte a value of its own: it is given bl, which is why ebx is saved
    long offset = loc->field_4 - size;
    if (loc->segment && UWIsSepSeg(segment))
        offset -= segment[-1].base->field_4;
    return InitCreateSymbolicSubrec(out, symbol, offset, 4, IT_12);
}
