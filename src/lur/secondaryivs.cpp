#include "decls.h"

// @ 0x10088b20 forced 0,13,1,12,2,3,4,5,6,8,9,10,11,7,14
void __fastcall LurObtainSecondaryIvs(tagLOOP *loop)
{
    tagBLOCK *header = loop->header;
    Tuple *t = header->first->next;
    for (;;) {
        if (t == header->last)
            break;
        if (t->opcode == 0x529) {
            tagLUR *lur = loop->lur;
            if (!lur || (lur->iv && t->dst->sym != lur->iv->sym)) {
                for (tagBLOCK *b = loop->header; b != loop->latch->next; b = b->next)
                    for (Tuple *x = b->first->next; x != b->last; x = x->next)
                        *(unsigned char *)&x->field_24 = 0;
                LurClassifySecondaryLinearCycle(loop, t);
            }
        }
        t = t->next;
    }
}
