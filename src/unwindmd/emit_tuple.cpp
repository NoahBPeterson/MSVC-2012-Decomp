// build: ltcg
#include "block.h"
#include "unwind.h"

struct initil;
enum INIT_TYPE { IT_12 = 0x12 };
initil **InitCreateSymbolicSubrec(initil **, tagSYMBOL *, long, char, INIT_TYPE);
tagSEGDSCR *UWGetSegDesc(int);
initil **UWEmitLocBeforeFL(initil **out, tagFUNCLOC *loc);

// Its body stands in locations.cpp too; here it shows the link that the call leaves ecx alone.
__declspec(noinline) int UWIsSepSeg(tagSEGDSCR *segment)
{
    if (segment->symbol == *segment->primary)
        return 0;
    return (unsigned char)~segment->symbol->flags >> 7;
}

// @ 0x10254430 forced frame align pad
initil **UWEmitLocBeforeTuple(initil **out, Tuple *t)
{
    initil **result;
    if (t->flags & TUPLE_IS_INSTR) {
        result = UWEmitLocBeforeFL(out, UWGetFuncLoc(t));
    } else {
        tagSEGDSCR *segment = UWGetSegDesc(t->block->segment);
        SegmentSymbol *base = UWIsSepSeg(segment) ? segment->symbol : *segment->primary;
        long offset = ((SegmentSymbol *)t->field_2c)->offset - base->offset;
        result = InitCreateSymbolicSubrec(out, (tagSYMBOL *)segment->symbol, offset, 4, IT_12);
    }
    return result;
}
