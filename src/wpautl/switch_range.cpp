#include "tuple.h"
enum tagMEMPOOL { RangePool = 18 };
struct tagWPACONSTINFO {
    unsigned char kind;
    __int64 value;
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    tagWPACONSTINFO low, high;
    unsigned char condition, flags;
};
struct tagWPARANGEPARAMINFO {
    unsigned char index;
    tagWPARANGEDESC *ranges;
};
extern TupleType g_103f9884;
char *getmem(unsigned, unsigned);
unsigned char WpaEqualCondition(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char);

// @ 0x1012cd60 forced 0,1,2,3,4,5,7,8,6; frame align pad; reg info esi; reg p edi
void WpaSetSwitchRange(int index, tagWPARANGEPARAMINFO *info, Tuple *, long low, long high, tagMEMPOOL)
{
    for (tagWPARANGEDESC *p = info[index].ranges; p; p = p->next) {
        if (WpaEqualCondition(p, Tuple::MakeIntConst(g_103f9884, low),
                              Tuple::MakeIntConst(g_103f9884, high), 0))
            return;
    }
    tagWPARANGEDESC *range = (tagWPARANGEDESC *)getmem(RangePool, sizeof(tagWPARANGEDESC));
    range->flags |= 3;
    range->low.value = low;
    range->condition = 0;
    range->low.kind = 1;
    range->high.kind = 1;
    range->high.value = high;
    if (info[index].ranges)
        range->next = info[index].ranges;
    else
        info[index].index = (unsigned char)index;
    info[index].ranges = range;
}
