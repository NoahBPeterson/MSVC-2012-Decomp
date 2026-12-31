// Deleting a block from the flow graph and the graph of arcs.
// build: ltcg
#include "tuple.h"
struct tagBV;

int g_sink;
__declspec(noinline) void __fastcall Tuple::Unlink(Tuple *t) { g_sink = (int)t; }

struct tagBLOCK {
    tagBLOCK *next;             // 0
    char pad_4[4];              // 4
    void *incoming;             // 8
    void *outgoing;             // c
    char pad_10[0xc];           // 10
    Tuple *marker;              // 1c
    Tuple *last;                // 20
    char pad_24[0x9c - 0x24];   // 24
    tagBV *dom;                 // 9c
};

struct tagFLOWGRAPH;
struct tagFUNC {
    char pad_0[8];
    tagFLOWGRAPH *graph;       // 8
};

struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE {
    tagGRAPHEDGE *nextOut;     // 0
    tagGRAPHEDGE *nextIn;      // 4
};
void __fastcall GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
void __fastcall GrDeleteNode(tagGRAPH *, tagGRAPHNODE *);
void __fastcall BvFreePbv(tagBV *);

// @ 0x100b70d0 forced 0,1,2,4,5,6,7,8,3~; frame align pad
void __fastcall FgDeleteBlock(tagFUNC *func, tagBLOCK *block)
{
    Tuple *last = block->last;
    Tuple::Unlink(last);
    Tuple::Free(last);
    for (tagGRAPHEDGE *edge = (tagGRAPHEDGE *)block->outgoing; edge; ) {
        tagGRAPHEDGE *next = edge->nextOut;
        GrDeleteEdge((tagGRAPH *)func->graph, edge);
        edge = next;
    }
    if (block->incoming) {
        for (tagGRAPHEDGE *edge = (tagGRAPHEDGE *)block->incoming; edge; ) {
            tagGRAPHEDGE *next = edge->nextIn;
            GrDeleteEdge((tagGRAPH *)func->graph, edge);
            edge = next;
        }
    }
    if (block->next) {
        block->next->marker = block->marker;
        block->marker->field_28 = (int)block->next;
    }
    tagGRAPHNODE *node = (tagGRAPHNODE *)block;
    if (block->dom)
        BvFreePbv(block->dom);
    return GrDeleteNode((tagGRAPH *)func->graph, node);
}
