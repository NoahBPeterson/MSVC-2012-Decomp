// build: ltcg /EHs-c-
// SsaOptimize, the driver of the SSA alias analysis (ssa_alias.obj). The whole-program link knows that
// Tuple::set_ssa_DefNo leaves ecx alone, so its body (tupleGetSet/operands.cpp, 0x1008f5b0) stands here too.
#include "alias.h"
#include "pool.h"
#include <list>

struct TLSBLOCK {
    char field_110[0x114b8 - 0x110];
    int field_114b8;                                // 0x114b8
    char field_114bc[0x114e4 - 0x114bc];
    int field_114e4;                                // 0x114e4
};
extern __declspec(thread) TLSBLOCK tls_110;

struct tagGRAPH;
int FgNumberBlocksHelper(tagFLOWGRAPH *graph, tagSYMBOL *symbol, int flag);
void FgFindDominatorsGraph(tagFLOWGRAPH *graph);
void GrInitUnvisited(tagGRAPH *graph);
void freemem(tagMEMPOOL pool);
void SsaOptInitialize(tagFUNC *func, int *aliased, int *scalars, int followAliased);
void SsaConstructIDF(tagFUNC *func, int variables);
void SsaOptRenameInit(tagFUNC *func, int variables);
void SsaGoptRename(tagFUNC *func, int variables, SSACLASS cls);
void SsaOptRangeCheck(tagFUNC *func);
void SsaPostPass(tagFUNC *func, int partial, int linkAll);
void SsaAliasedRewrite(tagFUNC *func);
void SsaOptimizeAliasedEnd(tagFUNC *func);
void SsaPartiallyAvailable(tagFUNC *func, int partial);
void SsaOptCleanup(tagFUNC *func, int, int);
void SsaOptIncludeAllUnaliasedUses(tagFUNC *func);
void SsaComputeForwardEdges(tagFUNC *func);

__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned value)
{
    tag = (tag & 3) | (value << 2);
}

// Keeps the link from folding value == 0 into set_ssa_DefNo.
void set_ssa_DefNo_elsewhere(Tuple *t, unsigned value)
{
    t->set_ssa_DefNo(value);
}

typedef std::list<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleList;

// @ 0x10065b40 open
void SsaOptimize(tagFUNC *func, int aliased, int cleanup, int c, int rangeCheck, int e, int partial)
{
    tls_110.field_114e4 = 0;
    tls_110.field_114b8 = c;
    FgNumberBlocksHelper(func->blocks, func->symbol, 1);
    FgFindDominatorsGraph(func->blocks);
    freemem((tagMEMPOOL)0x16);
    freemem((tagMEMPOOL)0x17);
    freemem((tagMEMPOOL)0x18);
    freemem((tagMEMPOOL)0x19);
    freemem((tagMEMPOOL)0x1a);
    int variables, classes;
    SsaOptInitialize(func, &variables, &classes, aliased);
    SsaConstructIDF(func, variables);
    SsaOptRenameInit(func, variables);
    SsaGoptRename(func, classes, SSACLASS_UNALIASED);
    if (aliased) {
        GrInitUnvisited((tagGRAPH *)func->blocks);
        SsaGoptRename(func, classes, SSACLASS_ALIASED);
    }
    if (rangeCheck)
        SsaOptRangeCheck(func);
    if (aliased) {
        SsaPostPass(func, partial, aliased);
        SsaAliasedRewrite(func);
        if (!partial) {
            SsaOptimizeAliasedEnd(func);
        } else {
            TupleList stale;
            for (Tuple *t = func->blocks->tail->last; t; t = t->link) {
                if (!(t->flags & 1))
                    continue;
                for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                    if ((leaf->tag & 3) == 1)
                        leaf->link = 0;
                    else if (leaf->link && leaf->link->link->flags & 1 && (leaf->link->tag & 3) == 1)
                        stale.push_back(leaf);
                }
            }
            for (TupleList::iterator i = stale.begin(); i != stale.end(); ++i) {
                Tuple *leaf = *i;
                leaf->link = 0;
                leaf->set_ssa_DefNo(0);
                leaf->tag &= ~3;
            }
            SsaPartiallyAvailable(func, partial);
        }
    }
    if (cleanup)
        SsaOptCleanup(func, aliased, cleanup);
    else
        SsaOptIncludeAllUnaliasedUses(func);
    SsaComputeForwardEdges(func);
}
