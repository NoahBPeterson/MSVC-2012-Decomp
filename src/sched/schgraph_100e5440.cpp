// The core list scheduler: fill the graph, then repeatedly select a group of
// independent instructions, link them into the output list and age the units.
#include "dagnode.h"
#include "tuple.h"
#include "context.h"
struct tagDAGNODE;




struct tagDAGGRAPH {
    tagDAGNODE *first;
    tagDAGNODE *last;
};

struct FuncUnit {
    short field_0;
    short field_2;
    int field_4;
    int avail;                  // 8: cycles until the unit is free
};

void __fastcall SchmdResetFuncUnit();
void __fastcall SchAddToReadyList(tagDAGNODE *node);
int __fastcall SchSelectInstrs(unsigned);
int __fastcall SchmdDagThroughput(tagDAGNODE *node);

// The scheduler tests the head against null, then reloads it for the
// sentinel check. A separate TLS read keeps those operations distinct.
static __forceinline tagDAGNODE *ReadyHead()
{
    CContext *st = &tlsContext;
    return st->readyHead;
}

// @ 0x100e5440 forced 0,1,5,6,7,2,20,21,3,8,9,10,18,19,11,12,13,14,22,25,26,16,17~,27,28,29,30,31,4,15/23,24; counts entry=100000 fill L23#1=999/1; speed off; reg _n ebx
void __fastcall SchSchedGraph(tagDAGGRAPH *g)
{
    tlsContext.tls_11444 = 0;
    tlsContext.tls_11448 = 0;
    tlsContext.tls_1143c = g->first;
    tlsContext.tls_11440 = g->last;
    tlsContext.lastIssued = 0;
    SchmdResetFuncUnit();
    tlsContext.readyTail = 0;
    tlsContext.readyHead = 0;
    tlsContext.readyCount = 0;
    tlsContext.tls_1143c->flags |= 0x10;

    // Nodes that only depend on the graph's artificial start node are ready.
    for (tagDAGEDGE *e = tlsContext.tls_1143c->successors; e; e = e->nextSucc) {
        --e->to->predCount;
        if (e->to->predCount == e->to->breakablePreds)
            SchAddToReadyList(e->to);
    }

    tlsContext.tls_1144c = 0;
    while (tlsContext.readyHead && ReadyHead() != tlsContext.tls_11440) {
        int n = SchSelectInstrs(tlsContext.tls_1144c);
        if (n > 1 && n < 4) {
            for (int i = 0; i < n; ++i) {
                CContext *st = &tlsContext;
                __assume(st != 0);
                st->selected[i]->atom->flags &= ~4;
            }
        }
        for (int i = 0; i < n; ++i) {
            CContext *st = &tlsContext;
            tagDAGNODE *node = st->selected[i];
            Tuple *atom = node->atom;
            st->scheduledTail->next = atom;
            atom->prev = st->scheduledTail;
            tlsContext.scheduledTail = atom;
            ++tlsContext.tls_11444;

            if ((unsigned)node->atom->opcode < 0x4f5 && (unsigned)node->atom->opcode > 0) {
                int unit = node->unit;
                if (((char *&)st->module)[0x398] & 0x40) {
                    int tp = SchmdDagThroughput(node);
                    if (tp > ((FuncUnit *)st->functionalUnits)[unit].avail)
                        ((FuncUnit *)st->functionalUnits)[unit].avail = tp;
                } else {
                    if (((FuncUnit *)st->functionalUnits)[unit].avail < 0)
                        ((FuncUnit *)st->functionalUnits)[unit].avail = 0;
                    ((FuncUnit *)st->functionalUnits)[unit].avail += node->latency;
                }
            }
        }
        ++tlsContext.tls_1144c;
        for (int u = 0; u < tlsContext.unitCount; ++u) {
            CContext *st = &tlsContext;
            --((FuncUnit *)st->functionalUnits)[u].avail;
        }
    }
}
