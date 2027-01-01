#include "fesymbol.h"
#include "exception_solver.h"
#include "context.h"
struct tagBV;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xa6];
    tagBV *deadCatches;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
enum tagMEMPOOL { RegionPool = 8 };
void freemem(tagMEMPOOL);
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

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
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!state->optimizing || FWvmSafe.value)
        return false;
    tagCALLGRAPHNODE *info = func->symbol->node;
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
