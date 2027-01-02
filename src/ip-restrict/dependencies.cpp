// Restrict analysis dependencies and their pooled construction.
#include "nodes.h"
#include <new>

class ValidateNoWorkerWrite;
template<class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);
char *getmem(unsigned, unsigned);

namespace InterProceduralRestrictAnalysis {

// @ 0x10136c20 exact
bool IsEnabled()
{
    return Ltcg.value && !Fcvtcil.value && CGnodes.value;
}

// @ 0x10137240 exact
SymbolRestrictnessNode::SymbolRestrictnessNode(tagSYMBOL *symbol)
    : id(symbol->id), restricted(true), field_9((symbol->flags_36 >> 5) & 1)
{
}

class RestrictToRestrictDependencyEdge {
    RestrictnessNode *dependent, *source;
public:
    RestrictToRestrictDependencyEdge(RestrictnessNode *a, RestrictnessNode *b)
        : dependent(a), source(b) {}
    bool UpdateRestrictness();
};

// @ 0x10137a30 exact
bool RestrictToRestrictDependencyEdge::UpdateRestrictness()
{
    bool changed = false;
    if (!source->IsRestrict() && dependent->IsRestrict()) {
        dependent->SetRestrictness(false);
        changed = true;
    }
    return changed;
}

class GlobalSideEffectNode {
    tagSYMBOL *global, *function;
    bool IsSideEffected();
public:
    GlobalSideEffectNode(tagSYMBOL *f, tagSYMBOL *g)
    {
        function = f;
        global = g;
    }
    bool UpdateRestrictness();
};

// @ 0x101377d0 exact
bool GlobalSideEffectNode::UpdateRestrictness()
{
    bool changed = false;
    if (IsSideEffected() && !SSGetIsWpaNoRestrict(global)) {
        SSSetIsWpaNoRestrict(global, 1);
        changed = true;
    }
    return changed;
}

}

template<int Pool, class T>
T *Allocate()
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T() : 0;
}

template<int Pool, class T, class A>
T *Allocate(A &&a)
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T(a) : 0;
}

template<int Pool, class T, class A, class B>
T *Allocate(A &&a, B &&b)
{
    void *p = getmem(Pool, sizeof(T));
    return p ? new (p) T(a, b) : 0;
}

using namespace InterProceduralRestrictAnalysis;

// @ 0x101b2fb0 exact
template RestrictSolver *Allocate<45, RestrictSolver>();
// @ 0x10137170 exact
template SymbolRestrictnessNode *Allocate<45, SymbolRestrictnessNode, tagSYMBOL *&>(tagSYMBOL *&);
// @ 0x101b0fc0 exact
template FunctionRestrictnessNode *Allocate<45, FunctionRestrictnessNode, tagSYMBOL *&>(tagSYMBOL *&);
// @ 0x101ad400 exact
template ParameterRestrictnessNode *Allocate<45, ParameterRestrictnessNode, tagSYMBOL *&, int &>(tagSYMBOL *&, int &);
// @ 0x10137270 forced 0,1,3,2
template ParameterPreservesRestrictnessNode *Allocate<45, ParameterPreservesRestrictnessNode,
    tagSYMBOL *&, int &>(tagSYMBOL *&, int &);
// @ 0x101b2470 forced 0,1,3,2
template GlobalSideEffectNode *Allocate<45, GlobalSideEffectNode, tagSYMBOL *&, tagSYMBOL *&>(tagSYMBOL *&, tagSYMBOL *&);
// @ 0x101372f0 forced 0,1,3,2
template RestrictToRestrictDependencyEdge *Allocate<45, RestrictToRestrictDependencyEdge,
    RestrictnessNode *&, RestrictnessNode *&>(RestrictnessNode *&, RestrictnessNode *&);

namespace InterProceduralRestrictAnalysis {

// @ 0x101ad3e0 exact
RestrictnessNode *GetParameterRestrictnessNode(tagSYMBOL *function, int number)
{
    return Allocate<45, ParameterRestrictnessNode>(function, number);
}

}
