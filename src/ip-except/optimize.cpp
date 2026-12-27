#include "exception_solver.h"
struct tagBV;
#pragma pack(push, 1)
struct FunctionInfo {
    char field_0[0xa6];
    tagBV *deadCatches;
};
#pragma pack(pop)
struct tagSYMBOL { char field_0[0x58]; FunctionInfo *info; };
struct tagFUNC { tagSYMBOL *symbol; };
enum tagMEMPOOL { RegionPool = 8 };
void freemem(tagMEMPOOL);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern __declspec(thread) char tls_0[];
struct ThreadState { char field_0[0xdcec]; int field_dcec; };

namespace InterProceduralExceptionOptimization {
bool IsEnabled();
class CppEHRegionNode {
public:
    enum Kind { Root = 1, Try, Catch };
    void PostOrderTraversal(CppEHRegionNodeVisitorBase *);
};
typedef CppEHRegionNode *(__fastcall *NodeAllocator)(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);
template<int Pool> CppEHRegionNode *AllocateNodeFunction(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);
CppEHRegionNode *BuildCppRegionTree(tagFUNC *, NodeAllocator, bool);

// @ 0x1013a060 forced 0,1,2,3,4,6,7,5
bool OptimizeFunction(tagFUNC *func)
{
    if (!IsEnabled())
        return false;
    ThreadState *state = (ThreadState *)(tls_0 + 8);
    __assume(state != 0);
    if (!state->field_dcec || FWvmSafe.value)
        return false;
    FunctionInfo *info = func->symbol->info;
    if (!info || !info->deadCatches)
        return false;
    tagBV *dead = info->deadCatches;
    CppEHRegionNode *root = BuildCppRegionTree(func, AllocateNodeFunction<RegionPool>, true);
    DeleteDeadCatchesVisitor visitor(dead);
    root->PostOrderTraversal(&visitor);
    freemem(RegionPool);
    return true;
}
}
