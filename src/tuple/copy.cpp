// Copying tuple lists.
#include "tuple.h"

enum tagMEMPOOL { MP_HEAP = 0 };

__declspec(noinline) Tuple * __fastcall Tuple::Copy(Tuple *t, tagMEMPOOL pool) { (void)t; (void)pool; return 0; }

// @ 0x101e73e0 exact
Tuple * __fastcall Tuple::CopyList(Tuple *first)
{
    Tuple *out = Tuple::Copy(first, MP_HEAP);
    Tuple *head = out;
    Tuple *in = first->next;
    while (in) {
        Tuple *c = Tuple::Copy(in, MP_HEAP);
        out->next = c;
        c->prev = out;
        out = out->next;
        in = in->next;
    }
    return head;
}
