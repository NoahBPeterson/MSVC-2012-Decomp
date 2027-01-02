#include "decls.h"

// @ 0x1008a080 forced 0,7,1,2,3,4,5,6,8
void __fastcall LurInsertPrefetchsForPointers(tagLOOP *loop, int n)
{
    tagBLOCK *header = loop->header;
    Tuple *t = header->first->next;
    while (t != header->last) {
        if (!(t->flags & 1)) {
            t = t->next;
            continue;
        }
        if (t->opcode != 0x529)
            break;
        unsigned base = (t->type.bits >> 0xc) & 0x1f;
        if ((1u << base) & 0x1e) {
            if (8 == ((unsigned short)t->type.bits & 0xfff))
                LurInsertOnePrefetch(t, loop, n);
        }
        t = t->next;
    }
}
