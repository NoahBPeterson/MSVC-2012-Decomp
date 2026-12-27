#include "flowblocks.h"
#include "context.h"
class RefCounting {
public:
    bool BuildRefPtrLifetimes(tagFUNC *);
    static void InlineRefInstrs(tagFUNC *, bool);
};
class RefCountingOpt : public RefCounting {
    bool NumberInstrsPerBlock(tagFUNC *);
    void MergeLifetimes(tagFUNC *);
    void RemoveRedundent(tagFUNC *);
public:
    static bool IsEnabled();
    void OptimizeLifetimes(tagFUNC *);
};
int GoptFuncIsHuge();
void LgFindReachableGraph(tagFLOWGRAPH *);
void FgFindPostDominators(tagFUNC *);
void SsaSetContainingBlocks(tagFUNC *);
void SsaOptimizeEnd(tagFUNC *);
void SsaClearContainingBlocks(tagFUNC *);

// @ 0x1004e850 forced 0,9,1,2,4,8,5,6,7/3; conv ?NumberInstrsPerBlock@RefCountingOpt@@AAE_NPAUtagFUNC@@@Z dead=0; conv ?MergeLifetimes@RefCountingOpt@@AAEXPAUtagFUNC@@@Z dead=1
void RefCountingOpt::OptimizeLifetimes(tagFUNC *func)
{
    if (!IsEnabled())
        return;
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (((unsigned char &)state->tls_108f1))
        return;
    if (GoptFuncIsHuge()) {
        InlineRefInstrs(func, true);
        return;
    }
    if (BuildRefPtrLifetimes(func)) {
        LgFindReachableGraph(func->graph);
        FgFindPostDominators(func);
        SsaSetContainingBlocks(func);
        if (NumberInstrsPerBlock(func)) {
            MergeLifetimes(func);
            RemoveRedundent(func);
        }
        SsaOptimizeEnd(func);
        SsaClearContainingBlocks(func);
    }
    InlineRefInstrs(func, true);
}
