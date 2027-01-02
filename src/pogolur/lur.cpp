// Profile-guided loop unrolling: updating branch probabilities.
#include "pogolur.h"

// @ 0x102136c0 exact
void __fastcall PogoLurUpdateLoopBranch(Tuple *tuple)
{
    PogoLoopOuter *outer = (PogoLoopOuter *)tuple->label_30;
    __int64 *value = (__int64 *)tuple->field_38;
    PogoLoopInner *inner = outer->inner;
    PogoBranchProb *branch = inner->branch;
    if (*value <= 100000000) {
        branch->prob = 0;
    } else if (branch->count) {
        branch->prob = branch->count * *value / 100000000 - branch->count;
    }
    PogoSetBranchProb((Tuple *)inner);
}
