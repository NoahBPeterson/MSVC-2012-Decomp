#include "callgraphnode.h"
struct PartialInlineInfo {
    char field_0[0xc];
    int field_c;
    char field_10[8];
    __int64 count;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

// Takes back the decision to inline part of a function that has no profile or never ran. Not for a build that uses a profile.
// @ 0x1013bda0 forced 0,1,4,5,6,7,8,9,2,3
void PtInlDecision(tagCALLGRAPHNODE *node)
{
    if (PogoMasterFlag.value)
        return;
    if (!node->partial->field_c && node->hasInvariantArgs)
        node->alwaysPartial = 0;
    if (node->partial->count <= 0)
        node->alwaysPartial = 0;
}
