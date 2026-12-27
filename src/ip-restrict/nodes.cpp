#include "nodes.h"

struct tagSYMTAB;
extern tagSYMTAB Symtab0;
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);

class BottomUpInformation {
public:
    bool get_ipIsRestrict();
    void set_ipIsRestrict(bool value);
};

struct tagCALLGRAPHNODE {
    void *field_0;
    tagSYMBOL *symbol;
    char field_8[0x48];
    BottomUpInformation summary;
};

__forceinline bool ReadRestrictness(tagCALLGRAPHNODE *entry)
{
    return entry->summary.get_ipIsRestrict();
}

int WpaEntryParamIsAlmostRestrict(tagSYMBOL *entry, int number);
int WpaWpaParamIsRestrict(tagSYMBOL *entry, unsigned char number);
void WpaFinalizeRestrictParamInfo(tagSYMBOL *entry);

namespace InterProceduralRestrictAnalysis {

// @ 0x101379e0 exact
bool FunctionRestrictnessNode::IsRestrict()
{
    return ReadRestrictness(symbol->entry);
}

// @ 0x101afc00 exact
void FunctionRestrictnessNode::SetRestrictness(bool value)
{
    symbol->entry->summary.set_ipIsRestrict(value);
}

// @ 0x101379f0 forced 0,2/1
void SymbolRestrictnessNode::SetRestrictness(bool value)
{
    restricted = value;
    if (field_9) {
        tagSYMBOL *symbol = symtablook(&Symtab0, id);
        SSSetIsWpaNoRestrict(symbol, value);
    }
}

// @ 0x10137a60 exact
bool SymbolRestrictnessNode::IsRestrict()
{
    return restricted;
}

// @ 0x10137a10 exact
bool ParameterRestrictnessNode::IsRestrict()
{
    return bool(WpaWpaParamIsRestrict(symbol, (unsigned char)number));
}

// @ 0x10137a70 exact
bool ParameterPreservesRestrictnessNode::IsRestrict()
{
    return bool(WpaEntryParamIsAlmostRestrict(symbol, number));
}

// @ 0x10138460 exact
bool RestrictSolver::InitializeTopDown(tagCALLGRAPHNODE *, bool)
{
    return false;
}

// Nothing goes from a caller to a callee here. The linker keeps one copy of this and of VECT_CgMdTranslateSet64.
bool RestrictSolver::PropagateToCallee(tagCALLGRAPHNODE *, tagCALLGRAPHEDGE *, bool, bool)
{
    __debugbreak();
    __assume(0);
}

// @ 0x10138440 exact
void RestrictSolver::FinalizeNode(tagCALLGRAPHNODE *node)
{
    WpaFinalizeRestrictParamInfo(node->symbol);
}

}
