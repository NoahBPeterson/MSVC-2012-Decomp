#include "tuple.h"
struct tagARC {
    tagARC *nextSucc, *nextPred;
};
struct tagBLOCK {
    tagBLOCK *next, *prev;
    tagARC *preds, *succs;
    char field_10[12];
    Tuple *first, *last;
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;
    char field_18[0x34];
    unsigned flags;
};
extern __declspec(thread) int tls_dcf4;
int LgHasZtripTest(tagLOOP *, tagBLOCK *);

// @ 0x1004a600 exact
void LgReexamineZtripTestFlags1(tagLOOP *loop)
{
    if (!loop || !tls_dcf4)
        return;
    unsigned flags = loop->flags;
    if (flags & 1)
        return;
    tagBLOCK *b = loop->head->prev;
    int successors = 0, predecessors = 0;
    for (tagARC *a = b->succs; a; a = a->nextSucc)
        ++successors;
    for (tagARC *a = b->preds; a; a = a->nextPred)
        ++predecessors;
    int label = b->first->kind == KIND_LABEL;
    __assume(label <= 1);
    int branch = b->last->kind == 0x11;
    __assume(branch <= 1);
    if (successors == 1 && predecessors == successors && !(char)label && !(char)branch)
        b = b->prev;
    if (LgHasZtripTest(loop, b))
        loop->flags = flags | 2;
}
