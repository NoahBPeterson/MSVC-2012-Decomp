// Find the leaf of a tuple's source or destination list that refers to a given memory operand.
#include "../inline/inlcommon.h"

// @ 0x100995a0 open 100% layout: registers and instructions match; the original places the found blocks and loop tests differently (profile block order).
Tuple *__fastcall Tuple::FindMemRef(Tuple *t, Tuple *tup, Tuple **out)
{
    Tuple *head = t->src;
    Tuple *leaf = head;
    while (leaf) {
        if ((1 << leaf->kind) & 0x60) {
            if (leaf->src == tup || leaf->dst == tup) {
                *out = head;
                return leaf;
            }
        }
        leaf = leaf->next;
    }
    head = t->dst;
    leaf = head;
    for (;;) {
        if ((1 << leaf->kind) & 0x60) {
            if (leaf->src == tup) {
                *out = head;
                return leaf;
            }
            if (leaf->dst == tup) {
                *out = head;
                return leaf;
            }
        }
        leaf = leaf->next;
    }
}
