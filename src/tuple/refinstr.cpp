// Replacing a leaf in every instruction of a reference list.
#include "tuple.h"

enum { };


// @ 0x101e7950 exact
Tuple *Tuple::ReplaceRefInstrLeaf(Tuple *t, Tuple *old, Tuple *leaf)
{
    for (Tuple *ref = t->condSetterList; ref; ref = ref->next) {
        if (ref->flags & TUPLE_IS_INSTR) {
            Tuple *next;
            for (Tuple *src = ref->src; src; src = next) {
                next = src->next;
                if (!CmpLeafs(src, old)) {
                    TupleType type = src->type;
                    Tuple *replaced = ReplaceSrc(ref, src, leaf);
                    ChangeLeafType(replaced, type);
                }
            }
        }
    }
    ReplaceSrc(t, old, leaf);
    return leaf;
}
