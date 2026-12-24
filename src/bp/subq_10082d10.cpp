#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
    char field_24[0x94];
    unsigned long number;
};
struct tagBV;
extern __declspec(thread) tagBV **tls_b9c0;
unsigned char FbvTestBit(tagBV *, unsigned long);
int BpIsRareCall(Tuple *);

static __forceinline int RareCallIn(tagBLOCK *b, tagBLOCK *s)
{
    for (Tuple *t = s->first->next; t != s->last; t = t->next) {
        if (t->kind == 0xe && BpIsRareCall(t))
            return t->kind == 0xe && !FbvTestBit(tls_b9c0[b->number], s->number);
    }
    return 0;
}

// @ 0x10082d10 forced 0,1,8,9,17,2,3,4,10,13,23,24,25,28,5,14,15,16,18,19,20,26,27,11,12,6,7,21,22; counts entry=1000 fill; speed off
// Rare-call heuristic: a successor whose first call is to a function unlikely to return
// (and does not post-dominate) is taken to be the unlikely one.
int BpRareCallHeuristic(tagBLOCK *b, tagBLOCK *s1, tagBLOCK *s2)
{
    int r1 = RareCallIn(b, s2);
    int r2 = RareCallIn(b, s1);
    if (r1) {
        if (!r2)
            return 1;
    } else if (r2)
        return 0;
    return -1;
}
