// Builds the arc index array for a function and weights its flow graph.
#include "block.h"
struct tagARC {
    tagARC *next;      // 0x00
    char pad_04[0x20];
    int id;            // 0x24
};


struct tagBLOCKLIST {
    tagBLOCK *head;    // 0x00
};

struct tagFUNC {
    char pad_00[0x08];
    tagBLOCKLIST *blocks; // 0x08
};

enum tagMEMPOOL { FlowGraphPool = 6 };

int __fastcall FgNumberArcs(tagFUNC *func);
char *__fastcall getmem(unsigned pool, unsigned size);
void __fastcall freemem(tagMEMPOOL pool);
void __fastcall FgWeightGraph(tagFUNC *func, tagARC **arcs, int flag);

// @ 0x10181290 forced 0,1,3,4,5,6,2; conv ?FgWeightGraph@@YIXPAUtagFUNC@@PAPAUtagARC@@H@Z dead=1; frame align pad
void __fastcall FgWeightFlowGraph(tagFUNC *func)
{
    int count = FgNumberArcs(func);
    tagARC **arcs = (tagARC **)getmem(FlowGraphPool, count * 4);
    for (tagBLOCK *b = func->blocks->head; b; b = b->next) {
        for (tagARC *a = b->arcs; a; a = a->next)
            arcs[a->id] = a;
    }
    FgWeightGraph(func, arcs, 0);
    freemem(FlowGraphPool);
}
