#include "cg.h"

template<class T> T *MscListNew(int, T **);

// @ 0x101b1c00 forced 0,2,4/1,3
void CgMoveCallees(tagCALLGRAPHNODE *from, tagCALLGRAPHNODE *to)
{
    tagCALLGRAPHEDGE *next;
    for (tagCALLGRAPHEDGE *e = from->callers; e; e = next) {
        next = e->callerNext;
        e->callerNext = 0;
        e->callee = to;
        CgAddCallerEdge(e, to);
    }
    for (tagCALLGRAPHEDGE *e = from->callees; e; e = next) {
        next = e->calleeNext;
        e->calleeNext = 0;
        e->caller = to;
        CgAddCalleeEdge(e, to);
    }
    from->callees = 0;
    from->callers = 0;
}

// @ 0x10115e00 forced 0,2,3,4,5,10,11,12,13,14,15,16,1/6,7,8,9; reg callee ebx; reg caller esi; reg edge#1 edi; reg edge#2 edi; reg source edx; reg e ecx; reg tail eax; reg next ecx; shrinkwrap off; copyprop L23#1 off; speed on
tagCALLGRAPHEDGE *CgAddCallEdgeInteral(tagCALLGRAPHNODE *caller, tagSYMBOL *sym, int append)
{
    tagCALLGRAPHNODE *callee = sym->node;
    if (!callee)
        return 0;
    tagCALLGRAPHEDGE *edge = caller->callees;
    if (edge) {
        do {
            if (edge->callee == callee)
                return edge;
            edge = edge->calleeNext;
        } while (edge);
    }
    // As in edges2.cpp, MscListNew uses a fixed pool and ignores ecx.
    edge = MscListNew((int)caller, &g_103e5f48.value);
    edge->caller = caller;
    edge->callee = callee;
    if (append && caller->callees) {
        tagCALLGRAPHEDGE *tail = caller->callees;
        tagCALLGRAPHEDGE *next = tail->calleeNext;
        if (next) {
            do {
                tail = next;
                next = tail->calleeNext;
            } while (next);
        }
        tail->calleeNext = edge;
    } else {
        edge->calleeNext = caller->callees;
        caller->callees = edge;
    }
    tagCALLGRAPHNODE *source = edge->caller;
    tagCALLGRAPHEDGE *e = callee->callers;
    if (e) {
        do {
            if (e->caller == source)
                return edge;
            e = e->callerNext;
        } while (e);
    }
    edge->callerNext = callee->callers;
    callee->callers = edge;
    return edge;
}
