// Finds how many leading cases of a switch belong in one piece.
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
#include "accessors.h"
CHECKED_READ(size)
struct tagSWITCHMODE { int size; };
// Per goal: the most cases for a linear search, field 1, the density, field 3.
extern const unsigned Switch_Parameters[][4];
// The switch limits for the current optimization goal.
static __forceinline const unsigned (&Limits())[4]
{
    return Switch_Parameters[Read_size(&((tagSWITCHMODE &)tlsContext.favorSpeed)) == 0];
}
long SwJumpTableSplit(casenode_st *node, long count, long index, unsigned __int64 range);
// @ 0x101674b0 forced 0,1,18/2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17; conv ?SwJumpTableSplit@@YIJPAUcasenode_st@@JJ_K@Z dead=2,3
long SwSplit(casenode_st *node, long count, long index, unsigned __int64 range)
{
    if (((tagSWITCHMODE &)tlsContext.favorSpeed).size)
        return SwJumpTableSplit(node, count, 0, 0);
    __int64 first = node->low;
    __int64 previous = first;
    int taken = 1;
    for (long left = count - 1; left; left--) {
        node = node->next;
        if (node->low - previous > Limits()[2] && left != 1
            && 2 * node->low - previous <= node->next->low)
            break;
        if ((__int64)taken * Limits()[2] < node->low - first + 1)
            break;
        previous = node->low;
        taken++;
    }
    if (taken <= (int)Limits()[0])
        return count + 1;
    return taken + 1;
}
