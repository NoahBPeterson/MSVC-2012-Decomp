// The switch a byte compare makes, chosen by size.
#include "tuple.h"

struct casenode_st;
void SmdByteSwitch(casenode_st *node, Tuple *t, int size);

extern __declspec(thread) int tls_1073c;       // the probe kind that is active

// Make the byte switch, unless probe kind 1 is active.
// @ 0x10166010 open 71% schedule: the original restores esi in each exit, after the compare; the build lifts one pop esi above the branch
void SmdSwitchSizeOpt(casenode_st *node, Tuple *t, int size)
{
    if (tls_1073c != 1)
        SmdByteSwitch(node, t, size);
}
