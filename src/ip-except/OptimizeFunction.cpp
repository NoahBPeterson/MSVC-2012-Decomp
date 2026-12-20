// build: /Ob1
struct tagBV;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
enum tagMEMPOOL { MEMPOOL_8 = 8 };
void __fastcall freemem(tagMEMPOOL pool);

// The thread's state from offset 8 on, reached through its address (same shape as src/addr/AdrKilledBetween.cpp).
struct ThreadState {
    char pad_0[0xdcec];
    int field_dcec;
};
extern __declspec(thread) ThreadState tls_8;

#pragma pack(push, 1)
struct FunctionInfo {
    char field_0[0xa6];
    tagBV *deadCatches;
};
struct tagSYMBOL {
    char field_0[0x58];
    FunctionInfo *info;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };

namespace InterProceduralExceptionOptimization {
class CppEHRegionNode;
class CppEHRegionNodeVisitorBase {
public:
    virtual void VisitRoot(CppEHRegionNode *);
    virtual void VisitTry(CppEHRegionNode *);
    virtual void VisitCatch(CppEHRegionNode *);
};
class CppEHRegionNode {
public:
    enum Kind { Root = 1, Try, Catch };
    void PostOrderTraversal(CppEHRegionNodeVisitorBase *);
};
class DeleteDeadCatchesVisitor : public CppEHRegionNodeVisitorBase {
public:
    tagBV *deadCatches;
    DeleteDeadCatchesVisitor(tagBV *bv) : deadCatches(bv) {}
    virtual void VisitCatch(CppEHRegionNode *);
};
typedef CppEHRegionNode *(__fastcall *NodeAllocator)(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);
template<int Pool> CppEHRegionNode *AllocateNodeFunction(CppEHRegionNode::Kind, CppEHRegionNode *, unsigned);
CppEHRegionNode *BuildCppRegionTree(tagFUNC *, NodeAllocator, bool);
bool IsEnabled();

// @ 0x1013a060 layout
bool __fastcall OptimizeFunction(tagFUNC *func)
{
    if (!IsEnabled())
        return false;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (!state->field_dcec || FWvmSafe.value)
        return false;
    tagSYMBOL *symbol = func->symbol;
    if (!symbol->info)
        return false;
    tagBV *dead = symbol->info->deadCatches;
    if (dead) {
        CppEHRegionNode *root = BuildCppRegionTree(func, AllocateNodeFunction<8>, true);
        DeleteDeadCatchesVisitor visitor(dead);
        root->PostOrderTraversal(&visitor);
        freemem(MEMPOOL_8);
        return true;
    }
    return false;
}
}
