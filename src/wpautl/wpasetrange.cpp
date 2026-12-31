// Adds the range that a comparison with a constant gives to what is known of a parameter, unless it is there already.
#include "tuple.h"
enum tagMEMPOOL { POOL_0, POOL_SYMBOLS = 0x12, POOL_WARNINGS = 0x2b };
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
struct s_realt;
struct tagWPACONSTINFO {
    unsigned char kind;             // 1 an integer, 2 a real, 3 and 4 a symbol
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
        tagSYMBOL *symbol;
    };
};
struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;
    int field_4;
    tagWPACONSTINFO low, high;
    unsigned char flags;
    unsigned char positive : 1;
    unsigned char negative : 1;
    char field_2a[6];
};
struct tagWPARANGEPARAMINFO {
    unsigned char param;
    char field_1[3];
    tagWPARANGEDESC *ranges;
};
static __forceinline void AddRange(tagWPARANGEPARAMINFO *info, int index, tagWPARANGEDESC *range)
{
    if (info[index].ranges)
        range->next = info[index].ranges;
    else
        info[index].param = index;
    info[index].ranges = range;
}
enum FPMOperation { FPM_NONE };
unsigned char FPMOperationIsAllowed(FPMOperation);
unsigned char WpaSetRangeHelper(Tuple *, Tuple *, Tuple **, Tuple **, unsigned char *, unsigned char *);
unsigned char WpaEqualCondition(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char);
tagWPARANGEDESC *WpaSetRangeDesc(tagWPARANGEDESC *, Tuple *, Tuple *, unsigned char, Tuple *, tagMEMPOOL);
static __forceinline bool Fits(IntLeaf *leaf, TupleType type)
{
    return Tuple::FixIval(leaf->value, type) == leaf->value;
}
// @ 0x1012d490 forced 0,2,3,4,5,6,7,8,9,10,11,12,15,13,14,16,18,19,20,17,1; spill _condition$1
void WpaSetRange(int index, tagWPARANGEPARAMINFO *info, Tuple *value, Tuple *constant, unsigned char condition, tagMEMPOOL)
{
    unsigned char negative = 0;
    if ((value->type.bits & 0x1f000) == 0x5000 && !FPMOperationIsAllowed((FPMOperation)0x14))
        return;
    Tuple *high = 0;
    Tuple *low = 0;
    if (!WpaSetRangeHelper(constant, value, &low, &high, &condition, &negative))
        return;
    if (1 << (value->type.bits >> 12 & 0x1f) & 0x1e) {
        if (condition != 6 && condition != 4 &&
            Tuple::FixIval(((IntLeaf *)high)->value, value->type) != ((IntLeaf *)high)->value)
            return;
        if (condition != 5 && condition != 3 &&
            !Fits((IntLeaf *)low, value->type))
            return;
    }
    tagWPARANGEDESC *range;
    for (range = info[index].ranges; range; range = range->next)
        if (WpaEqualCondition(range, low, high, condition))
            return;
    range = WpaSetRangeDesc(range, low, high, condition, value, POOL_SYMBOLS);
    AddRange(info, index, range);
}
