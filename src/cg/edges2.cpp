// build: ltcg
// Adding and removing call graph edges and their call sites.
#include "cg.h"

template<class T> T *__fastcall MscListNew(int, T **);

// The real finder, kept in this file so the link sees what the call leaves alone.
__declspec(noinline) tagCALLGRAPHEDGE *CgFindCalleeEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    for (tagCALLGRAPHEDGE *e = caller->callees; e; e = e->calleeNext) {
        if (e->callee == callee)
            return e;
    }
    return 0;
}

// The other finder, matched in src/cg/edges.cpp, for the same reason.
__declspec(noinline) tagCALLGRAPHEDGE *CgFindCallerEdge(tagCALLGRAPHNODE *callee, tagCALLGRAPHNODE *caller)
{
    for (tagCALLGRAPHEDGE *e = callee->callers; e; e = e->callerNext) {
        if (e->caller == caller)
            return e;
    }
    return 0;
}

// @ 0x101b6040 exact
tagCALLGRAPHEDGE *CgAllocCallee(tagCALLGRAPHNODE *callee)
{
    tagCALLGRAPHEDGE *edge = MscListNew<tagCALLGRAPHEDGE>((int)callee, &g_103e5f48.value);
    edge->callee = callee;
    return edge;
}

// @ 0x101b61b0 exact
// noinline keeps the call in CgRemoveCallSites out of line, as in the original.
__declspec(noinline) void CgRemoveOneCallSite(tagCALLGRAPHCALLSITE *site)
{
    site->next = g_103e5f4c.value;
    g_103e5f4c.value = site;
}

// @ 0x101b6020 forced frame align pad; reg _callee$1 edi; reg _caller$1 esi
tagCALLGRAPHEDGE *CgAllocCallEdge(tagCALLGRAPHNODE *caller, tagCALLGRAPHNODE *callee)
{
    tagCALLGRAPHEDGE *edge = MscListNew<tagCALLGRAPHEDGE>((int)caller, &g_103e5f48.value);
    edge->callee = callee;
    edge->caller = caller;
    return edge;
}

// @ 0x101b5f30 exact
tagCALLGRAPHEDGE *CgAddCalleeEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node)
{
    tagCALLGRAPHEDGE *existing = CgFindCalleeEdge(node, (tagCALLGRAPHNODE *)edge->callee);
    if (existing)
        return existing;
    edge->calleeNext = node->callees;
    node->callees = edge;
    return edge;
}

// @ 0x101b5fb0 exact
tagCALLGRAPHEDGE *CgAddCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node)
{
    tagCALLGRAPHEDGE *existing = CgFindCallerEdge(node, edge->caller);
    if (existing)
        return existing;
    edge->callerNext = node->callers;
    node->callers = edge;
    return edge;
}

// @ 0x101b6130 exact
void CgRemoveCallSites(tagCALLGRAPHEDGE *edge)
{
    tagCALLGRAPHCALLSITE *site = edge->callSites;
    do {
        tagCALLGRAPHCALLSITE *next = site->next;
        CgRemoveOneCallSite(site);
        site = next;
    } while (site);
    edge->callSites = 0;
}

// @ 0x101b61c0 exact
void CgRemoveOneCallee(tagCALLGRAPHEDGE *edge)
{
    CgRemoveCallSites(edge);
    edge->calleeNext = g_103e5f48.value;
    g_103e5f48.value = (tagCALLGRAPHEDGE *)edge;
}
