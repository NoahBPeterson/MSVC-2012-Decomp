#include "decls.h"

// @ 0x10173140 forced 0,6,7,8,9,10,1,5,2,3,4
Tuple *__fastcall LurDeriveExitLabel(tagLOOP *loop)
{
    Tuple *where = 0;
    void *ownerBlock = 0;
    for (LurExit *e = (LurExit *)loop->exits; e; e = e->next) {
        for (BlockNest *n = (BlockNest *)e->block->outgoing; n; n = n->next) {
            BlockNest *inner = n->nested;
            if (inner->owner != loop) {
                ownerBlock = inner;
                where = inner->field_1c->next;
            }
        }
    }
    if (where->kind != 0x1a) {
        Tuple *label = Tuple::MakeLabel(newlabel());
        label->reg = (tagSYM *)ownerBlock;
        Tuple::InsertBefore(where, label);
        where = label;
    }
    return where;
}
