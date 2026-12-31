// Visit the source and destination operands of an instruction, including
// symbols reached through an indirect reference.
#include "tuple.h"
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags;
};
struct tagSYM {
    char pad_0[4];
    tagSYMBOL *symbol;
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *base;
};
class StackPack {
    void StkAllocateInstrLocals(Tuple *, int);
    void StkAllocateTemp(tagSYM *);
    void StkAllocateAutomatic(tagSYMBOL *);
};

// Repeating the kind mask keeps both the direct test and the indirect null check.
// @ 0x1017c890 forced 0,1,2,3,4,5,7,8,9,21,22,11,12,14,15,17,18,19,20,6,10,16,13; conv ?StkAllocateAutomatic@StackPack@@AAEXPAUtagSYMBOL@@@Z dead=0; conv ?StkAllocateTemp@StackPack@@AAEXPAUtagSYM@@@Z dead=0
void StackPack::StkAllocateInstrLocals(Tuple *t, int automatic)
{
    int pass = 0;
    Tuple *r = t->src;
    while (r || (!pass++ && (r = t->dst))) {
        if (r->opcode == 0x4fc || r->opcode == 0x500)
            r->prev = 0;
        if (((1u << r->kind) & 12) || ((r->kind == 6 || r->kind == 5) && r->indirectSym)) {
            tagSYM *s = (((1u << r->kind) & 12) ? r->sym : r->indirectSym)->base;
            if (!(s->flags & 0x20)) {
                if (s->kind == 3)
                    StkAllocateTemp(s);
                else if (automatic && s->kind == 4 && !(s->symbol->flags & 0x800))
                    StkAllocateAutomatic(s->symbol);
            }
        }
        r = r->next;
    }
}
