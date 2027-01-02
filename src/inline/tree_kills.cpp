#include "symbol.h"
class Tuple;
// The record that a tuple of kind 20 points to at 0x28; the shared Tuple keeps that word as a pointer of another type.
struct Detail {
    int field_0;
    int code;
};
int KilledBetween(Tuple *, Tuple *, Tuple *);

// @ 0x10198990 forced 0,22,1,2,3,4,7,8,10,23,25,26,11,18,19,20,21,9,12,13,14,15,16,17,24/5,6; speed off
int CallKilledBetween(Tuple *start, Tuple *end)
{
    for (Tuple *t = start->next; t != end; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 14 || t->kind == 18 ||
            (t->kind == 20 && t->opcode == 0x58f && ((Detail *)t->reg)->code == 16))
            return 1;
        for (int i = 0; i < 2; ++i) {
            for (Tuple *p = i ? t->src : t->dst; p; p = p->next) {
                if (p->kind == 2) {
                    tagSYM *sym = p->sym;
                    if ((sym->flags & 2) ||
                        (sym->kind != 5 && sym->kind != 4 && sym->kind != 3 && sym->kind != 6))
                        return 1;
                } else if (p->kind == 6)
                    return 1;
            }
        }
    }
    return 0;
}

// @ 0x100b9830 forced 0,1,4,10,11,12,13,5,8,9,6,7,3,14,2
int TreeKilledBetween(Tuple *tree, Tuple *start, Tuple *end)
{
    if ((tree->kind == 14 || tree->kind == 18) && CallKilledBetween(start, end))
        return 1;
    for (Tuple *p = tree->src; p; p = p->next) {
        if (((1u << p->kind) & 6) && p->sym->def) {
            if (TreeKilledBetween(p->sym->def, start, end))
                return 1;
        } else if (p->kind == 2 || p->kind == 6) {
            if (KilledBetween(p, start, end))
                return 1;
        }
    }
    return 0;
}
