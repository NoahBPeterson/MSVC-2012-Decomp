// Whether a value has to be recoloured: walk the traces of a block and look for the symbol.
#include "context.h"
struct tagSYM {
    char pad[0x38];
    unsigned index_38;                              // 0x38
};

// A trace on a block's trace list.
struct Trace {
    char pad_0[4];
    Trace *next;                                    // 0x4
    char pad_8[4];
    unsigned char flags;                            // 0xc
    char pad_d[0x17];
    void *field_24;                                 // 0x24
};

// The block as read here: the trace list is at 0x30.
struct BlockWithTrace {
    char pad[0x30];
    Trace *trace;                                   // 0x30
};

// A candidate, 0x5c bytes, in the table at TLS 0xf640.
struct Candidate {
    char pad_0[8];
    int field_8;                                    // 0x8
    char pad_c[0x5c - 0xc];                         // 0xc
};

// @ 0x101a4790 forced 0,5,6,1,2,3,4,8,9,7
int NColShouldRecalc(unsigned block, tagSYM *sym)
{
    Trace *t = ((BlockWithTrace **&)tlsContext.tuples)[block]->trace;
    while (t) {
        if (t->flags == 1) {
            tagSYM *c = *(tagSYM **)((char *)t->field_24 + 0xc);
            if (c == sym)
                return 0;
            Candidate *cand = &((Candidate *&)tlsContext.candidates)[c->index_38];
            if (cand->field_8 == 0)
                return 0;
        }
        t = t->next;
    }
    return 1;
}
