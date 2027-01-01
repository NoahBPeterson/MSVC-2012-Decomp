// build: ltcg /Ob1
#include "callgraph.h"
#include "nodes.h"

struct tagBV;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, PogoMasterFlag;
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);

// Keep the parameter queries visible so LTCG can keep the node in edx.
tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

tagBV *WpaEntryAlmostRestrictParamInfo(tagSYMBOL *sym)
{
    if (!Ltcg.value || !sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    unsigned storage = (sym->attributes >> 5) & 15;
    if (storage != 5 && storage != 3)
        return 0;
    return sym->entry ? sym->entry->almostRestrictParams : 0;
}

namespace InterProceduralRestrictAnalysis {
// @ 0x101379a0 forced 0,2,3,1
void ParameterPreservesRestrictnessNode::SetRestrictness(bool value)
{
    tagBV *params = WpaEntryAlmostRestrictParamInfo(symbol);
    if (value == true)
        SbvSetBit(params, number);
    else
        SbvClrBit(params, number);
}

// @ 0x101b3900 forced 0,2,3,1
void ParameterRestrictnessNode::SetRestrictness(bool value)
{
    tagBV *params = WpaEntryRestrictParamInfo(symbol);
    if (value == true)
        SbvSetBit(params, number);
    else
        SbvClrBit(params, number);
}

}
