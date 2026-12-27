// Whether leaving out the default test pays for the code of a switch, given the two ways to lower it.
#include "context.h"
class Tuple;
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;
    __int64 high;
    Tuple *label;
    int field_1c;
    __int64 field_20;
    __int64 field_28;
    __int64 field_30;
    __int64 field_38;
};
unsigned long SwMdJumpTableSize(long, unsigned long, unsigned);
unsigned long SwMdLinearSearchSize(casenode_st *, int);
// @ 0x101e65f0 forced conv ?SwMdJumpTableSize@@YIKJKI@Z dead=0
int SwUseIgnore(int kind, casenode_st *node, unsigned __int64 range, unsigned long cases, long count, unsigned targets,
    int kind2, casenode_st *node2, unsigned __int64 range2, unsigned long cases2, long count2, unsigned targets2)
{
    switch (kind * 4 + kind2) {
    case 4:
        if (tlsContext.favorSpeed)
            return cases2 >= 4;
        {
            unsigned long table = SwMdJumpTableSize(count, (unsigned long)range, targets);
            return table < SwMdLinearSearchSize(node2, count2);
        }
    case 8:
    case 9:
        return 0;
    case 1:
        if (tlsContext.favorSpeed)
            return cases2 < cases;
        {
            unsigned long table = SwMdJumpTableSize(count2, (unsigned long)range2, targets2);
            return SwMdLinearSearchSize(node, count) < table;
        }
    case 5:
        if (tlsContext.favorSpeed)
            return 0;
        {
            unsigned long table = SwMdJumpTableSize(count, (unsigned long)range, targets);
            return table < SwMdJumpTableSize(count2, (unsigned long)range2, targets2);
        }
    case 2:
    case 6:
        return 1;
    case 0:
    case 10:
        return cases < cases2;
    default:
        __assume(0);
    }
}
