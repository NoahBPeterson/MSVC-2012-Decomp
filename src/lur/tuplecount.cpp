#include "decls.h"

// Counts the tuples of a loop's own blocks; a nested loop that will be unrolled counts once per copy.
// @ 0x101a0410 forced 0,3,4,5,6,1,2,7,13,14,8,9,10,12,11
int __fastcall LurTupleCountOfLoop(tagLOOP *loop)
{
    int count = 0;
    BlockNest *end = (BlockNest *)loop->latch->next;
    for (BlockNest *n = (BlockNest *)loop->header; n != end; n = n->next) {
        if (n->owner == loop) {
            for (Tuple *t = n->field_1c->next; t != n->field_20; t = t->next)
                ++count;
        }
    }
    for (tagLOOP *sub = loop->nested; sub; sub = sub->next) {
        int c = LurTupleCountOfLoop(sub);
        tagLUR *lur = sub->lur;
        int unroll = 0, extra = 0;
        if (lur) {
            unroll = lur->factor;
            extra = lur->remainder;
        }
        if (unroll > 0)
            count += (extra + unroll) * c;
        else
            count += c;
    }
    return count;
}
