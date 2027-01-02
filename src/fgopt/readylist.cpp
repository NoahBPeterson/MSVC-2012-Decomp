#include "dagnode.h"

struct tagFGDAGGRAPH {
    int field_0;
    int field_4;
    tagDAGNODE *head;          // 0x8
    tagDAGNODE *tail;          // 0xc
};

// @ 0x100b8c30 forced 0,1,3,2
void __fastcall FgDagAddToReadyList(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    if (graph->head == 0) {
        node->prevReady = 0;
        graph->head = node;
    } else {
        graph->tail->nextReady = node;
        node->prevReady = graph->tail;
    }
    node->nextReady = 0;
    graph->tail = node;
}

// @ 0x101a0540 forced 0,1,3,4,5,6,2
void __fastcall FgDagRemoveFromReadyList(tagFGDAGGRAPH *graph, tagDAGNODE *node)
{
    if (graph->head == node)
        graph->head = node->nextReady;
    else
        node->prevReady->nextReady = node->nextReady;
    if (graph->tail == node)
        graph->tail = node->prevReady;
    else
        node->nextReady->prevReady = node->prevReady;
}
