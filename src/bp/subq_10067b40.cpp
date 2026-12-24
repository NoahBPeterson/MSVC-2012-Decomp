// @ 0x10067b40 open 90% layout: profile-arranged blocks; our loops are rotated (bottom test) where the original tests at the top, TLS base reloaded instead of kept in ebx/edi, frame 0xc vs 8 (align pad adds nothing) 90%
// BpStoreHeuristic from bp.obj: the successor holding a store of a register to memory (and
// not post-dominating) is unlikely. 2005 reference bp.c. TLS is reached the way the original
// does: fs:[0x2c] -> tls_index slot -> block base (see src/globopt/symavail.cpp).
#include "tuple.h"

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                              // 0x1c
    Tuple *last;                               // 0x20
    char field_24[0x94];
    unsigned long number;                      // 0xb8
};

struct tagBV;
extern __declspec(thread) tagBV **tls_b9c0;
int __fastcall MscIsTupCopy(Tuple *t, int);
unsigned char FbvTestBit(tagBV *, unsigned long);

int __fastcall BpStoreHeuristic(tagBLOCK *b, tagBLOCK *s1, tagBLOCK *s2)
{
    int st2 = 0, st1 = 0;
    for (Tuple *t = s2->first->next; t != s2->last; t = t->next) {
        if (MscIsTupCopy(t, 0) && t->src->kind == 1 &&
            (t->dst->kind == 2 || t->dst->kind == 6)) {
            st1 = 1;
            break;
        }
    }
    for (Tuple *t = s1->first->next; t != s1->last; t = t->next) {
        if (MscIsTupCopy(t, 0) && t->src->kind == 1 &&
            (t->dst->kind == 2 || t->dst->kind == 6)) {
            st2 = 1;
            break;
        }
    }
    if (st2 != st1) {
        if (st2 && !FbvTestBit(tls_b9c0[b->number], s1->number))
            return 0;
        if (st1 && !FbvTestBit(tls_b9c0[b->number], s2->number))
            return 1;
    }
    return -1;
}
