#include "fleet/pogo_s021.h"

// Force a branch status onto a probe.
// @ 0x10207380 forced frame align pad
void __fastcall PogoSetBranchStatusDammit(tagPROBEINFO *pi, POGOBRANCHSTATUS status)
{
    if (pi->branch.type <= 2) {
        tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(pi);
        if (info)
            info->status = status;
        else
            PogoAddBranchStatus(pi->callsite, pi->id, pi->branch.copy,
                                pi->branch.type, status, 0);
    }
}
