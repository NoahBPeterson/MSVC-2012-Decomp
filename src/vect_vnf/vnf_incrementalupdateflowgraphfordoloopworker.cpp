// Adds flow graph nodes for the labels of a do loop's parts.
#include "tuple.h"
struct tagDOLOOP;
struct tagGRAPHNODE;
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagGRAPH;
struct tagGRAPHNODE {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
    char field_24[0x88];
    Tuple *loop;
};
struct tagDOLOOP { char field_0[0x24]; Tuple *test; Tuple *init; Tuple *body; };
struct tagFUNC { char field_0[8]; tagGRAPH *graph; };
tagGRAPHNODE *GrAddNode(tagGRAPH *graph);
// @ 0x10044b00 forced 0,12,1,3,8,11,4,5,6,7,9,10,13/2; frame align pad
void VNF_IncrementalUpdateFlowGraphForDoLoopWorker(tagFUNC *func, Tuple *loop, Tuple *list)
{
    tagGRAPHNODE *node = 0;
    for (; list; list = list->next) {
        unsigned char kind = list->kind;
        if (kind == 0x1f) {
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, list, list->parts->init);
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, list, list->parts->test);
            VNF_IncrementalUpdateFlowGraphForDoLoopWorker(func, list, list->parts->body);
        } else if (kind == 0x19) {
            if (list->node) {
                if (node)
                    node->last = list;
                node = GrAddNode(func->graph);
                node->first = list;
                node->loop = loop;
                list->node = node;
            }
        }
        if (list->kind == 0x19 && !list->node)
            node->last = list;
    }
}
