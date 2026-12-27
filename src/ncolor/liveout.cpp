#include "tuple.h"
#include "context.h"

struct BlockData {
    char pad_0[0x24];
    unsigned first;
    char pad_28[0xc];
};
struct RegionUse {
    RegionUse *next;
    int field_4;
    unsigned start, end;
};
struct tagNCOLREGION {
    char pad_0[0x10];
    RegionUse *uses;
};
int NColPhysregInOprList(Tuple *, unsigned, tagSYM *);

// @ 0x100c98f0 forced 0,4,5,1,2,3,6,7,8,9,12,10,11
int NColLiveOutInRegion(tagNCOLREGION *region, unsigned block, tagSYM *reg)
{
    unsigned pos = tlsContext.blockData[block + 1].first - 1;
    for (RegionUse *u = region->uses; u; u = u->next) {
        unsigned end = u->end;
        if (pos >= u->start && pos <= end) {
            if (pos < end || !reg)
                return 1;
            Tuple *t = tlsContext.tuples[pos];
            if (!(t->flags & TUPLE_IS_INSTR))
                return 1;
            return !NColPhysregInOprList(t->dst, pos, reg);
        }
    }
    return 0;
}
