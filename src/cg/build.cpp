// build: ltcg
// Adding virtual and real callees, and removing them again.
#include "cg.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

template<class T> T *__fastcall MscListNew(int, T **);

// @ 0x101b6190 exact
void CgRemoveCallerEdge(tagCALLGRAPHEDGE *edge, tagCALLGRAPHNODE *node)
{
    tagCALLGRAPHEDGE **link = &node->callers;
    for (;;) {
        tagCALLGRAPHEDGE *p = *link;
        if (!p)
            return;
        if (p == edge) {
            *link = edge->callerNext;
            return;
        }
        link = &p->callerNext;
    }
}

// @ 0x101b6150 exact
bool CgRemoveCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym)
{
    tagCALLGRAPHEDGE **link = &node->callees;
    tagCALLGRAPHEDGE *e = *link;
    while (e) {
        tagCALLGRAPHNODE *callee = (tagCALLGRAPHNODE *)e->callee;
        if (callee->symbol == sym) {
            *link = e->calleeNext;
            // The callee is re-read from the edge (not the loop's local copy).
            CgRemoveCallerEdge(e, (tagCALLGRAPHNODE *)e->callee);
            CgRemoveCallSites(e);
            e->calleeNext = g_103e5f48.value;
            g_103e5f48.value = e;
            return true;
        }
        link = &e->calleeNext;
        e = e->calleeNext;
    }
    return false;
}

// @ 0x101b5fe0 forced frame align pad
void CgAddVirtualCallee(tagCALLGRAPHNODE *node, tagSYMBOL *sym)
{
    void *id = sym->descriptor;
    if (!id)
        return;
    tagCALLGRAPHEDGE *e;
    for (e = node->virtualCallees; e; e = e->calleeNext) {
        if (e->callee == id)
            return;
    }
    e = CgAllocCallee((tagCALLGRAPHNODE *)id);
    tagCALLGRAPHEDGE *oldHead = node->virtualCallees;
    e->calleeNext = oldHead;
    node->virtualCallees = e;
    // MscListNew does not read its pool argument.
    e->callSites = MscListNew<tagCALLGRAPHCALLSITE>((int)oldHead, &g_103e5f4c.value);
}

// @ 0x101b6060 forced frame align pad
void CgBottomUpVirtualCall(tagCALLGRAPHNODE *node)
{
    for (tagCALLGRAPHEDGE *e = node->virtualCallees; e; e = e->calleeNext) {
        tagCALLGRAPHNODE *callee = (tagCALLGRAPHNODE *)e->callee;
        CgAddCallEdgeInteral(node, callee->symbol, 1);
    }
}

// @ 0x101b5f60 forced frame align pad; reg e esi
tagCALLGRAPHEDGE *CgAddCalleeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *sym, int)
{
    void *id = sym->descriptor;
    if (!id)
        return 0;
    tagCALLGRAPHEDGE *e;
    for (e = caller->callees; e && e->callee != id; e = e->calleeNext)
        ;
    if (e)
        return e;
    e = CgAllocCallEdge(caller, (tagCALLGRAPHNODE *)id);
    e->calleeNext = caller->callees;
    caller->callees = e;
    CgAddCallerEdge(e, (tagCALLGRAPHNODE *)id);
    return e;
}

// @ 0x101b60f0 exact
unsigned CgInstrCountAfterInlining(unsigned count, tagSYMBOL *sym, unsigned)
{
    int cf = sym->descriptor->field_cf;
    unsigned result = 0;
    cf -= 1;
    unsigned countCopy = count;
    if (cf < 0) {
        cf = (int)result;
        // Keep the original's scheduling: cf is cleared before the call setup.
        _ReadWriteBarrier();
    }
    int total = -1;
    total -= MscNumFormalParameters(sym);
    // Keep (total + cf) from being reassociated into (cf + count) - params.
    _ReadWriteBarrier();
    int sum = total + cf;
    sum += (int)countCopy;
    if (sum >= 0)
        result = (unsigned)sum;
    return result;
}
