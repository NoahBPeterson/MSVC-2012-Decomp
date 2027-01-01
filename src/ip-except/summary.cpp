// build: ltcg /Ob1
#include "fesymbol.h"
struct tagCALLGRAPHNODE;
class CallGraph;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<CallGraph *, ValidateNoWorkerWrite> CallGraphInstance;
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> AllModulesSynchronousEH;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, Fcvtcil, Ltcg;

namespace InterProceduralExceptionOptimization { class CppEHRegionNode; }
struct ExceptionSummary {
    char field_0[0x10];
    InterProceduralExceptionOptimization::CppEHRegionNode *root;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    ExceptionSummary *summary;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };

// @ 0x1013a5a0 exact
void enop_ul_psym_us(unsigned long, tagSYMBOL *, unsigned short)
{
}

namespace InterProceduralExceptionOptimization {
class CppEHRegionNode {
public:
    enum Kind { Root = 1, Try, Catch };
};
typedef CppEHRegionNode *(__fastcall *NodeAllocator)(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);
template<int Pool> CppEHRegionNode *AllocateNodeFunction(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);
CppEHRegionNode *BuildCppRegionTree(tagFUNC *, NodeAllocator, bool);

// @ 0x1013a0e0 exact
bool IsEnabled()
{
    if (CGnodes.value && AllModulesSynchronousEH.value && CallGraphInstance.value &&
        !PogoMasterFlag.value && !Fcvtcil.value && Ltcg.value)
        return true;
    return false;
}

// @ 0x1013a030 exact
void SummarizeFunction(tagFUNC *func)
{
    if (IsEnabled()) {
        CppEHRegionNode *root = BuildCppRegionTree(func, AllocateNodeFunction<44>, false);
        func->symbol->node->summary->root = root;
    }
}
}
