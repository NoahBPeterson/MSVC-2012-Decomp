// build: ltcg
// Remove the matching source for each component and update its use lists.
#include "tuple.h"

struct tagSYM {
    char pad_0[0xc];
    tagSYM *component;
    char pad_10[0x28];
    unsigned id;
};
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned num;
};
struct tagNCOLREGION;
struct tagNCOLLIFETIME {
    char pad_0[8];
    tagNCOLREGION *regions;
    char pad_c[0xc];
    tagNCOLTUPNUMLIST *uses, *otherUses;
    char pad_20[0x3c];
};
struct AllocatorTls {
    char pad_0[0xf640];
    tagNCOLLIFETIME *candidates;
};
__declspec(thread) AllocatorTls tls_0;
void NColRemoveFromTupList(tagNCOLTUPNUMLIST **, unsigned);
void NColRemoveRegionUse(tagNCOLLIFETIME *, unsigned);

// @ 0x100ca640 forced 0,1,14,2,13,15,3,9,4,5,8,6,7,10,11,12; shrinkwrap off
void NColRemoveDummyComponentUses(Tuple *def, Tuple *t, unsigned pos)
{
    if (def->opcode == 0x577)
        return;
    for (Tuple *src = t->src; src; src = src->next) {
        if (src->kind != KIND_REG)
            continue;
        unsigned id = src->sym->component->id;
        Tuple *match = 0;
        for (Tuple *c = def->src; c; c = c->next) {
            if (c->kind == KIND_REG && c->sym->component->id == id && !(c->operandFlags & 0x80))
                match = c;
        }
        Tuple::RemoveSrc(def, match);
        if (pos) {
            tagNCOLLIFETIME *life = &tls_0.candidates[id];
            NColRemoveFromTupList(&life->uses, pos);
            NColRemoveFromTupList(&life->otherUses, pos);
            if (life->regions)
                NColRemoveRegionUse(life, pos);
        }
    }
}

// The implementation in walks.cpp lets the linker see that pos survives the two removals in edx.
__declspec(noinline) void NColRemoveFromTupList(tagNCOLTUPNUMLIST **link, unsigned num)
{
    tagNCOLTUPNUMLIST *item;
    while ((item = *link) != 0 && item->num != num)
        link = &item->next;
    *link = (*link)->next;
}
