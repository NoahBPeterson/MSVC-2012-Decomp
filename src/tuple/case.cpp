// Case-list removal.
#include "tuple.h"

struct CaseHeader {
    int pad[0x10];
    Tuple *head;
};

// @ 0x101e78b0 exact
void __fastcall Tuple::RemoveCaseList(Tuple *t)
{
    CaseHeader *h = (CaseHeader *)t->block;
    Tuple *p = h->head;
    if (p == t)
        h->head = t->next;
    else {
        Tuple *next;
        do {
            next = p->next;
            if (next == t)
                break;
            p = next;
        } while (next != t);
        p->next = t->next;
    }
    Tuple::Free(t);
}
