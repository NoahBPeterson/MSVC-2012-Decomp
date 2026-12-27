// Replaces a removed instruction by a placeholder in the position table and the reference list, optionally dropping its register uses.
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(prev)
CHECKED_READ(line)

struct tagSYM {
    char pad_0[0xc];
    tagSYM *home;
    char pad_10[0x28];
    unsigned candidate;
};
struct tagNCOLLIFETIME {
    char pad_0[0x5c];
};
struct TupleRefs {
    TupleRefs *next;
    int field_4;
    Tuple *field_8;
    Tuple *field_c;
    Tuple *field_10;
};

extern TupleType g_103fa320;
void NColRemoveRegionUse(tagNCOLLIFETIME *, unsigned);

// @ 0x100b98f0 forced 0,8,16,17,1,2,3,6,7,9,11,13,15,4,5,10,12,14; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void NColTupRemove(Tuple *t, unsigned position, int removeUses)
{
    if (removeUses) {
        for (Tuple *src = t->src; src; src = src->next) {
            if (src->kind == KIND_REG && !src->reg)
            {
                CContext *state = &tlsContext;
                __assume(state != 0);
                NColRemoveRegionUse(&state->candidates[src->sym->home->candidate], position);
            }
        }
    }

    Tuple *replacement = Tuple::MakeExcept(0x577, g_103fa320);
    for (TupleRefs *r = tlsContext.sinkList; r; r = r->next) {
        if (r->field_c == t)
            r->field_c = replacement;
        if (r->field_10 == t)
            r->field_10 = replacement;
        if (r->field_8 == t)
            r->field_8 = replacement;
    }
    replacement->line = Read_line(t);
    replacement->prev = t->prev;
    t->prev = replacement;
    replacement->next = t;
    Read_prev(replacement)->next = replacement;
    Tuple::Remove(t, 0);
    tlsContext.tuples[position] = replacement;
}
