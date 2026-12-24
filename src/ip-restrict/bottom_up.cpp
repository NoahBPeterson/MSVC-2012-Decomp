#include "callgraph_pass.h"
namespace std {
template<class T> struct _Simple_types;
template<class T> class _Vector_val;
template<class V> class _Vector_const_iterator {
public:
    void *position;
    bool operator!=(const _Vector_const_iterator &) const;
};
template<class T, class A> class vector {
public:
    T *first, *last, *limit;
    bool empty() const;
};
}
namespace InterProceduralRestrictAnalysis {
class GlobalSideEffectNode {
public:
    bool UpdateRestrictness();
};
class RestrictToRestrictDependencyEdge;
typedef RestrictToRestrictDependencyEdge *Edge;
typedef GlobalSideEffectNode *Effect;
struct Pending {
    char field_0[0x14];
    std::vector<Edge, UTCPoolAllocator<45, Edge> > *edges;
    std::vector<Effect, UTCPoolAllocator<45, Effect> > *effects;
};
}
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    InterProceduralRestrictAnalysis::Pending *pending;
};
#pragma pack(pop)

namespace InterProceduralRestrictAnalysis {
using namespace InterProceduralSolver;
bool IsEnabled();
class RestrictSolver : public CallGraphSolver {
    bool changed;
public:
    virtual bool InitializeBottomUp(tagCALLGRAPHNODE *);
};

// @ 0x10138470 forced 0,1,3,4,5,9,10,6,7,8,2; counts entry=1000 bi@9.0=0:0:0 fill; speed off; slot _it$2848 -4; slot _end$2849 -8
bool RestrictSolver::InitializeBottomUp(tagCALLGRAPHNODE *node)
{
    typedef std::_Vector_const_iterator<std::_Vector_val<std::_Simple_types<Effect> > > Iterator;
    std::vector<Effect, UTCPoolAllocator<45, Effect> > *effects = node->pending->effects;
    if (effects) {
        for (Effect *p = effects->first; ; ++p) {
            Iterator it = { p }, end = { effects->last };
            if (!(it != end))
                break;
            changed |= (*p)->UpdateRestrictness();
        }
    }
    return node->pending->edges && !node->pending->edges->empty();
}

// @ 0x10136930 forced frame align pad
void RunAfterBottomUpPass()
{
    if (IsEnabled()) {
        RestrictSolver *solver = Allocate<45, RestrictSolver>();
        GlobalCallGraphPass.value->RegisterCallGraphSolver(solver);
        GlobalCallGraphPass.value->Initialize();
        GlobalCallGraphPass.value->Run();
        GlobalCallGraphPass.value->Finalize();
        GlobalCallGraphPass.value->UnRegisterCallGraphSolver(solver);
    }
    freemem(RestrictPool);
}
}
