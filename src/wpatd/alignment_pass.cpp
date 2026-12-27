#include "alignment.h"
#include "context.h"
struct tagBLOCK;
void PtInlProcessCallSiteInvariantArgs(tagBLOCK *, Tuple *, tagSYMBOL *);
void WpaCollectCallConstGlobInfo(Tuple *, tagSYMBOL *);
void WpaCollectCallConstParamInfo(tagFUNC *, Tuple *, tagSYMBOL *);
void WpaCollectCallRangeParamInfo(tagFUNC *, Tuple *, tagSYMBOL *);
void WpaCollectCallMemRefAlignParamInfo(Tuple *, tagSYMBOL *);
void WpaTDGenMemRefAlignInfoUseAux(tagFUNC *);

// @ 0x101073c0 forced frame align pad
void WpaTDProcessCallInstructionTarget(tagFUNC *func, tagBLOCK *block, Tuple *call, tagSYMBOL *target)
{
    if (!PogoMasterFlag.value)
        PtInlProcessCallSiteInvariantArgs(block, call, target);
    WpaCollectCallConstGlobInfo(call, target);
    if (PogoMasterFlag.value != 1) {
        WpaCollectCallConstParamInfo(func, call, target);
        WpaCollectCallRangeParamInfo(func, call, target);
        WpaCollectCallMemRefAlignParamInfo(call, target);
    }
}

__forceinline bool useAlignment()
{
    return !skipAlignment() && tlsContext.optimizing && !FWvmSafe.value && Ltcg.value && PogoMasterFlag.value != 1;
}

// @ 0x10079ac0 forced 0,2,3,4,5,6,7/1; frame align pad
void WpaTDSimulateMemRefAlignInfoUse(tagFUNC *func)
{
    if (useAlignment())
        WpaTDGenMemRefAlignInfoUseAux(func);
}

// @ 0x1019c000 forced 0,2,3,4,5,6,7,8,9/1
int WpaWorthGlobOpt(tagFUNC *func)
{
    if (useAlignment()) {
        tagCALLGRAPHNODE *node = func->symbol->node;
        if (node && (node->flags & 2))
            return 1;
    }
    return 0;
}
