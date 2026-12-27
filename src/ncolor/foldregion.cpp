// build: ltcg
// After folding a definition into each use, reinsert the definition's source registers.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *root;
    char pad_10[0x28];
    unsigned lifetime;
    char pad_3c[4];
    unsigned references;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLREGION {
    char pad_0[0x18];
    tagNCOLTUPNUMLIST *uses;
    char pad_1c[0x1c];
    unsigned flags;
};
struct tagNCOLLIFETIME {
    int field_0;
    tagSYM *sym;
    char pad_8[0x10];
    tagNCOLTUPNUMLIST *uses, *appearances;
    char pad_20[0x2c];
    unsigned flags;
    char pad_50[0xc];
};

Tuple *NColFindAppearOnList(Tuple *, tagSYM *);
void NColMdFoldDef(Tuple *, Tuple *, Tuple *);
void NColInsertUse(tagNCOLLIFETIME *, unsigned);

// As in walks.cpp. LTCG can retain the position across the first removal.
__declspec(noinline) void NColRemoveFromTupList(tagNCOLTUPNUMLIST **head, unsigned pos)
{
    tagNCOLTUPNUMLIST *p;
    while ((p = *head) && p->position != pos)
        head = &p->next;
    *head = (*head)->next;
}

// @ 0x1009aa20 forced 0,1,2,22,3,4,5,20,21,6,7,8,9,11,17,18,19,12,13,14,15,16,10; frame align pad; speed off; counts entry=1000 fill bi@1.0=0:0:0
void NColFoldAwayRegion(tagNCOLREGION *region, tagNCOLLIFETIME *life, Tuple *def)
{
    region->flags |= 1;
    tagSYM *sym = life->sym;
    life->flags |= 1;

    Tuple *first = def->src;
    tagSYM *mem = 0;
    for (Tuple *src = first; src; src = src->next) {
        if (src->kind == 2) {
            mem = src->sym->root;
            break;
        }
    }
    while (first && first->kind != KIND_REG)
        first = first->next;

    for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
        unsigned pos = use->position;
        Tuple *t = tlsContext.tuples[pos];
        NColMdFoldDef(t, NColFindAppearOnList(t->src, sym), def);
        NColRemoveFromTupList(&life->uses, pos);
        NColRemoveFromTupList(&life->appearances, pos);
        if (mem)
            ++mem->references;
        for (Tuple *src = first; src; src = src->next) {
            if (src->kind == KIND_REG)
                NColInsertUse(&tlsContext.candidates[src->sym->root->lifetime], pos);
        }
    }
    region->uses = 0;
}
