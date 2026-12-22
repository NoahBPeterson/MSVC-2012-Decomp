// build: /O2
// Spreads the managed pointer marks from one instruction over the chain of its definitions and uses.
#include "tuple.h"
struct tagHASHENTRY;
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char flags;
    unsigned char field_b;
    tagSYM *owner;
    int field_10;
    int field_14;
    Tuple *def;
    tagHASHENTRY *entry;
};
int GCSetGCPtrRefonSDSUChainUpwards(Tuple *);
int GCSetGCPtrRefonSDSUChainDownwards(Tuple *);
// @ 0x1009c0e0 forced 0,1,3,4,5,8,9,10,12,13,22,23,26,27,28,30,31,38,39,6,7,24,25,32,34,35,36,29,2,11,14,15,16,37,33/17,18,19,20,21; reg t392 ecx
int GCPropogateInstrGCRefs(Tuple *t)
{
    int changed = 0;
    if (t->kind != 0x11 && (t->flags & 0x80)) {
        changed = GCSetGCPtrRefonSDSUChainDownwards(t);
    } else {
        int found = 0;
        for (Tuple *src = t->src; src; src = src->next) {
            if (!((unsigned char)src->operandFlags & 0x80)) {
                if (src->kind == 6 && (src->flags & 0x80))
                    found = 1;
                if ((unsigned char)(src->kind - 1) <= 1 && ((src->sym->flags & 0x40) || (src->sym->owner->flags & 0x40)))
                    found = 1;
            }
        }
        if (found && (t->opcode == 0x510 || t->opcode == 0x512 || t->opcode == 0x513)) {
            if (!(t->flags & 0x80)) {
                changed = 1;
                t->set_isGcPtrRef(1);
            }
            if (GCSetGCPtrRefonSDSUChainDownwards(t) || changed)
                changed = 1;
        }
    }
    unsigned char flags = t->flags;
    int found = flags >> 7;
    for (Tuple *dst = t->dst; dst; dst = dst->next) {
        if (dst->kind == 6 && (dst->flags & 0x80))
            found = 1;
        if ((unsigned char)(dst->kind - 1) <= 1 && ((dst->sym->flags & 0x40) || (dst->sym->owner->flags & 0x40)))
            found = 1;
    }
    if (found) {
        if (!(flags & 0x80)) {
            changed = 1;
            t->set_isGcPtrRef(1);
        }
        return GCSetGCPtrRefonSDSUChainUpwards(t) || changed;
    }
    return changed;
}
