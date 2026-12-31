// Choose the block in which to insert a load for an existing control-flow arc.
#include "block.h"
#include "context.h"
class Tuple;
struct tagFUNC;
struct tagSYM;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *target;
};


struct tagNCOLLOAD {
    char pad_0[0xc];
    unsigned from;
    unsigned to;
};

Tuple *NColGetBlockLoadPosition(tagBLOCK *);
unsigned char NColMdRequiresSingleSuccAirlock(tagSYM *, tagBLOCK *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
Tuple *NColGetBlockLoadPositionStart(tagBLOCK *);
