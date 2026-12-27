// Walk source and destination references into the same assembly PAS set.
#include "fleet/tuple_s045.h"
#include "context.h"

struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char kind;
};
struct RefNode {
    char pad_0[4];
    tagSYMBOL *sym;
    unsigned char kind;
    unsigned char flags;
};
struct AsmSym {
    char pad_0[0xc];
    RefNode *node;
};
unsigned __fastcall SSGetPASIndex(tagSYMBOL *sym);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

static __forceinline void AddReferenced(unsigned pas)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    SbvSetBit(state->tls_ebfc, pas);
}

static __forceinline void MarkSources(Tuple *r)
{
    for (; r; r = r->next) {
        if (!In(r->kind, 0xe))
            continue;
        RefNode *q = ((AsmSym *)r->field_24)->node;
        if (q->kind == 7 || q->kind == 8 || (q->flags & 2)) {
            tagSYMBOL *sym = q->sym;
            if (sym->kind == 1) {
                AddReferenced(SSGetPASIndex(sym));
            }
        }
    }
}

static __forceinline void MarkDestinations(Tuple *r)
{
    for (; r; r = r->next) {
        if (!In(r->kind, 0xe))
            continue;
        RefNode *q = ((AsmSym *)r->field_24)->node;
        if (q->kind == 7 || q->kind == 8 || (q->flags & 2)) {
            tagSYMBOL *sym = q->sym;
            if (sym->kind == 1) {
                unsigned pas = SSGetPASIndex(sym);
                SbvSetBit(tlsContext.tls_ebfc, pas);
            }
        }
    }
}

// @ 0x101cce10 forced frame align pad
void __fastcall ProcessAsmReferencedBySym(Tuple *t)
{
    for (; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            MarkSources(t->src);
            MarkDestinations(t->dst);
        }
    }
}
