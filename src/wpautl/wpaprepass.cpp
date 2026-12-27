// build: /Ob1 /EHs-c-
// Runs the whole-program bottom-up and top-down passes, keeping the module warning tables across them.
#include "pool.h"
#include <map>
struct tagMOD;
struct tagSYMLIST;
struct tagLOGGRAPH;
enum tagMEMPOOL { POOL_NONE };
class WARNING_TABLE {
public:
    short e[128][2];
};
typedef UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > WarningAllocator;
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, WarningAllocator> WarningMap;
typedef std::_Tree<std::_Tmap_traits<tagMOD *, WARNING_TABLE, std::less<tagMOD *>, WarningAllocator, false> > WarningTree;
template<> void WarningTree::_Tidy();
template<> WarningMap::map(const WarningMap &);
typedef std::_Tree_alloc<false, std::_Tree_base_types<std::pair<tagMOD *const, WARNING_TABLE>, WarningAllocator> > WarningAlloc;
template<> void WarningAlloc::_Freeheadnode(WarningAlloc::_Nodeptr);
struct TLSSTATE {
    char field_0[0x6b0];
    WarningMap *warnings;
    char field_6b4[0x11560 - 0x6b4];
    int field_11560;
};
extern __declspec(thread) TLSSTATE tls_0;

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagSYMBOL;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;
void ResetContext() throw();
unsigned __int64 LtcgInlClassify() throw();
void InlInitLtcgSetting(unsigned __int64) throw();
tagLOGGRAPH *LayoutCreateGraph() throw();
void ECGInitializeBeforeWpaPrePass() throw();
void enop_v() throw();
void WpaBottomUp(tagSYMLIST **) throw();
void WpaTopDown(tagSYMLIST *) throw();
void freemem(tagMEMPOOL) throw();
namespace InterProceduralSolver {
void RunAfterBottomUpPassInitialize() throw();
}
namespace InterProceduralExceptionOptimization {
void RunAfterBottomUpPass() throw();
}
namespace InterProceduralRestrictAnalysis {
void RunAfterBottomUpPass() throw();
}
// @ 0x10136860 forced 0,1,4,5/2,3; conv ?_Freeheadnode@?$_Tree_alloc@$0A@U?$_Tree_base_types@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@@std@@@std@@QAEXPAU?$_Tree_node@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@PAX@2@@Z dead=0; inline ??$insert@V?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@@std@@@std@@@std@@@?$_Tree@V?$_Tmap_traits@PAUtagMOD@@VWARNING_TABLE@@U?$less@PAUtagMOD@@@std@@V?$UTCPoolAllocator@$0DA@U?$pair@PAUtagMOD@@VWARNING_TABLE@@@std@@@@$0A@@std@@@std@@QAEXV?$_Tree_const_iterator@V?$_Tree_val@U?$_Tree_simple_types@U?$pair@QAUtagMOD@@VWARNING_TABLE@@@std@@@std@@@std@@@1@0@Z no; frame align pad
void WpaPrePass()
{
    tagSYMLIST *list = 0;
    if (!((void *)Eentry_list.value))
        return;
    WarningMap warnings(*tls_0.warnings);
    int saved = tls_0.field_11560;
    ResetContext();
    InlInitLtcgSetting(LtcgInlClassify());
    if (PogoMasterFlag.value == 2 && PogoPagePacker.value == 1)
        LayoutCreateGraph();
    ECGInitializeBeforeWpaPrePass();
    enop_v();
    WpaBottomUp(&list);
    InterProceduralSolver::RunAfterBottomUpPassInitialize();
    InterProceduralExceptionOptimization::RunAfterBottomUpPass();
    InterProceduralRestrictAnalysis::RunAfterBottomUpPass();
    enop_v();
    freemem((tagMEMPOOL)0x2b);
    enop_v();
    WpaTopDown(list);
    ResetContext();
    const WarningMap &kept = warnings;
    tls_0.warnings->insert(kept.begin(), kept.end());
    tls_0.field_11560 = saved;
    freemem((tagMEMPOOL)0x12);
}
