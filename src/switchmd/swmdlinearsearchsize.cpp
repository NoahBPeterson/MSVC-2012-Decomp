// How many bytes comparing a value with each case in turn takes.
#include "tuple.h"
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;                    // 0x08
    __int64 high;                   // 0x10
};
extern TupleType g_103fa864;
unsigned long SwMdDoCmpAsSub(casenode_st *node, int count, TupleType type);
static __forceinline int CompareSize(const __int64 &value)
{
    int low = *(const unsigned char *)&value;
    return low == value ? 3 : 6;
}
// @ 0x102541a0 exact
unsigned long SwMdLinearSearchSize(casenode_st *node, int count)
{
    int size = 0;
    int saved = SwMdDoCmpAsSub(node, count, g_103fa864);
    while (count) {
        count--;
        size += CompareSize(node->low) + 2;
        if (node->low != node->high) {
            int more = CompareSize(node->high);
            size += 2;
            size += more;
        }
        node = node->next;
    }
    return size - saved;
}
