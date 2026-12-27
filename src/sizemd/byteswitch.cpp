// The switch a byte compare makes, chosen by size.
#include "tuple.h"
#include "context.h"

struct casenode_st;
void SmdByteSwitch(casenode_st *node, Tuple *t, int size);

// Make the byte switch, unless probe kind 1 is active.
// @ 0x10166010 forced frame align pad
void SmdSwitchSizeOpt(casenode_st *node, Tuple *t, int size)
{
    if (tlsContext.profileMode != 1)
        SmdByteSwitch(node, t, size);
}
