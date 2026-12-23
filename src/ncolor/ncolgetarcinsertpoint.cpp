#include "accessors.h"
CHECKED_READ(target)
// Choose the block in which to insert a load for an existing control-flow arc.
class Tuple;
struct tagFUNC;
struct tagSYM;
struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *source;
    tagBLOCK *target;
};

struct tagBLOCK {
    char pad_0[8];
    tagARC *pred;
    tagARC *succ;
    char pad_10[0xa8];
    int number;
};

struct tagNCOLLOAD {
    char pad_0[0xc];
    unsigned from;
    unsigned to;
};

extern __declspec(thread) tagBLOCK **tls_f64c;
Tuple *NColGetBlockLoadPosition(tagBLOCK *);
unsigned char NColMdRequiresSingleSuccAirlock(tagSYM *, tagBLOCK *);
tagBLOCK *FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
Tuple *NColGetBlockLoadPositionStart(tagBLOCK *);

// @ 0x1019db00 forced 0,1,2,3,17,18,4,5,7,8,15,16,9,10,14,11,12,13/6; reg t254 ecx
Tuple *__fastcall NColGetArcInsertPoint(tagNCOLLOAD *load, tagFUNC *func, tagBLOCK **out, tagSYM *sym)
{
    unsigned fromIndex = load->from;
    unsigned toIndex = load->to;
    tagBLOCK **blocks = tls_f64c;
    tagBLOCK *from = blocks[fromIndex];
    tagBLOCK *to = blocks[toIndex];
    tagARC *arc = from->succ;
    if (arc && !arc->nextOut && !NColMdRequiresSingleSuccAirlock(sym, from)) {
        *out = from;
        return NColGetBlockLoadPosition(from);
    }
    if (to->pred && !to->pred->nextIn) {
        *out = to;
        return NColGetBlockLoadPositionStart(to);
    }

    tagBLOCK *candidate;
    for (; arc; arc = arc->nextOut) {
        candidate = Read_target(arc);
        if (candidate == to)
            break;
        if (candidate->number < 0 && Read_target(candidate->succ) == to)
            break;
    }
    if (candidate == to)
        candidate = FgInsertAirlockBlock(func, arc, from, to);
    *out = candidate;
    return NColGetBlockLoadPosition(candidate);
}
