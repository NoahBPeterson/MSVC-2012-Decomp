// Removing user-label nodes from the fg DAG.
#include "tuple.h"
struct tagGRAPH {};
struct tagGRAPHNODE;
struct tagDAGEDGE {
    tagDAGEDGE *field_0;        // +0
    tagDAGEDGE *field_4;        // +4
    char pad8[4];
    tagDAGEDGE *field_c;        // +c
};
struct tagDAGNODE {
    tagDAGNODE *next;           // +0
    char pad4[4];
    tagDAGEDGE *field_8;        // +8
    tagDAGEDGE *field_c;        // +c
    char pad10[0xc];
    Tuple *field_1c;            // +0x1c
};
struct tagFGDAGGRAPH {
    tagDAGNODE *field_0;        // +0
};
void __fastcall FgDagRemoveDep(tagFGDAGGRAPH *, tagDAGEDGE *);
void __fastcall GrDeleteNode(tagGRAPH *, tagGRAPHNODE *);

// @ 0x100b61e0 forced 0,1,2,3,10,11,12,4,5,6,7,9/8
void __fastcall FgDagRemoveUserLabelNodes(tagFGDAGGRAPH *graph)
{
    tagDAGNODE *node = graph->field_0;
    if (!node)
        return;
    do {
        tagDAGNODE *next = node->next;
        Tuple *t = node->field_1c;
        if (t && t->kind == 0x16 && t->opcode == 0x59e) {
            tagDAGEDGE *e = node->field_c;
            while (e) {
                tagDAGEDGE *s = e->field_0;
                FgDagRemoveDep(graph, e);
                e = s;
            }
            e = node->field_8;
            while (e) {
                tagDAGEDGE *s = e->field_4;
                FgDagRemoveDep(graph, e);
                e = s;
            }
            GrDeleteNode((tagGRAPH *)graph, (tagGRAPHNODE *)node);
        }
        node = next;
    } while (node);
}
