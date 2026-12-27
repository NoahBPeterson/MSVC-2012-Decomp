// Emits the case tuples of a switch from last to first: finds the last of the counted nodes, then walks back, adding profile counts when they are in use.
#include "context.h"
class Tuple {
public:
    char field_0[0x40];
    Tuple *cases;
    static Tuple *MakeCaseListNext(Tuple *, Tuple *, long, long, Tuple *);
};
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    long low;
    int field_c;
    long high;
    int field_14;
    Tuple *label;
    int field_1c;
    __int64 value;
    __int64 count;
    __int64 total;
};
void PogoAnnotateCase(Tuple *, __int64, __int64, __int64);
// @ 0x10048120 forced 0,1,2,3,4,5,7,8,9/6; frame align pad; speed on
void SwMakeCaseList(Tuple *t, casenode_st *node, long count)
{
    casenode_st *first = node;
    if (!node || !count)
        return;
    casenode_st *p;
    do {
        p = node;
        node = node->next;
        --count;
    } while (node && count > 0);
    for (;;) {
        Tuple *made = Tuple::MakeCaseListNext(t, p->label, p->high, p->low, t->cases);
        if (tlsContext.profileMode == 2)
            PogoAnnotateCase(made, p->count, p->value, p->total);
        if (p == first)
            break;
        p = p->prev;
    }
}
