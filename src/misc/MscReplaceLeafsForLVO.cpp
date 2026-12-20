// Replace the leaves of a tuple's source and destination chains with new leaves for the live-range variable.
#include "tuple.h"

Tuple *__fastcall MscNewLeafForLVO(Tuple *t, Tuple *leaf, tagSYM *a, tagSYM *b, int flag);

// @ 0x10193380 layout
int __fastcall MscReplaceLeafsForLVO(Tuple *t, tagSYM *a, tagSYM *b)
{
    int replaced = 0;
    Tuple *leaf = t->src;
    while (leaf) {
        Tuple *next = leaf->next;
        Tuple *repl = MscNewLeafForLVO(t, leaf, a, b, 1);
        if (repl) {
            Tuple::ReplaceSrc(t, leaf, repl);
            replaced = 1;
        }
        leaf = next;
    }
    leaf = t->dst;
    while (leaf) {
        Tuple *next = leaf->next;
        Tuple *repl = MscNewLeafForLVO(t, leaf, a, b, 1);
        if (repl) {
            Tuple::ReplaceDst(t, leaf, repl);
            replaced = 1;
        }
        leaf = next;
    }
    return replaced;
}
