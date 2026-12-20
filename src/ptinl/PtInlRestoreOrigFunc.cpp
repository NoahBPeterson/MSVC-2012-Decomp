// Puts a function's original body back: rebuilds the two end blocks and links them to the saved first/last tuples.
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *end;                                     // 0x20
};
struct FlowGraph {
    tagBLOCK *entry;                                // 0x00
    tagBLOCK *exit;                                 // 0x04
};
struct tagFUNC {
    char field_0[8];
    FlowGraph *graph;                               // 0x08
};

void __fastcall FgFreeExistingGraph(tagFUNC *);

// @ 0x10181210 open 95% frame: only the 4-byte alignment padding (push ecx / pop ecx) is missing; set by the whole-program link, provable with frame:align=pad
void __fastcall PtInlRestoreOrigFunc(tagFUNC *func, Tuple *head, Tuple *tail)
{
    FgFreeExistingGraph(func);
    Tuple::FreeList(Tuple::FindNext(func->graph->entry->first, 0x17)->next);
    func->graph->entry->first = Tuple::MakeBlock();
    func->graph->exit->end = Tuple::MakeBlock();
    func->graph->entry->first->next = head;
    head->prev = func->graph->entry->first;
    func->graph->exit->end->prev = tail;
    tail->next = func->graph->exit->end;
}
