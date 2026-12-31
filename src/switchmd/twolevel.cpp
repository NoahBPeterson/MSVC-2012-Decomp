// Two-level jump table decision.
// @ 0x10155540 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,10
#include "tuple.h"
#include "context.h"
struct CaseNode {
    void *field_0;
    CaseNode *next;
    char pad[8];
    int field_10;
    int field_14;
    Tuple *t;
};

int __fastcall SwMdTwoLevelJumpTable(Tuple *t)
{
    Tuple *p = t;
    int val = 0;
    int one = 1;
    CaseNode *node = (CaseNode *)p->field_40;
    for (; node; node = node->next)
        node->t->barrierFlag = 0;

    int count = 0;
    CaseNode *first = (CaseNode *)p->field_40;
    for (node = first; node; node = node->next) {
        Tuple *seen = node->t;
        val = node->field_14;
        if (seen->barrierFlag == 0) {
            ++count;
            seen->barrierFlag = one;
        }
    }
    val += one - ((CaseNode *)p->field_40)->field_10;
    if (count >= 0x100)
        return 0;
    unsigned scaled = (unsigned)val * 4;
    unsigned limit = (unsigned)val + (count + 4) * 4;
    if (tlsContext.favorSpeed != 0)
        limit += 0x19;
    return limit < scaled;
}
