// Merge the sorted sparse lists, reporting any change to the destination.
#include "storage.h"

tagSBV *SbvAlloc(tagBV *);
void SbvCopy(tagBV *, tagBV *);

// @ 0x10139870 forced 0,2,3,4,5,7,9,10,11,12,15,16,8,6,13,14~,1; reg _dst$1 eax; unspill _changed$1; reg _changed$1 ecx; frame align pad
unsigned char SbvOrWithChange(tagBV *dst, tagBV *src)
{
    if (!dst->head) {
        SbvCopy(dst, src);
        return dst->head != 0;
    }
    int changed = 0;
    tagSBV **link = &dst->head;
    tagSBV *p = *link;
    tagSBV *s = src->head;
    do {
        if (!s)
            break;
        unsigned long base = s->firstBit;
        if (p->firstBit >= base) {
            if (p->firstBit > base) {
                tagSBV *node = SbvAlloc(dst);
                node->next = p;
                node->firstBit = base;
                *link = node;
                p = node;
            }
            BitWord old = p->bits;
            p->bits |= s->bits;
            changed |= (old ^ p->bits) != 0;
            s = s->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    if (s) {
        changed = 1;
        do {
            tagSBV *node = SbvAlloc(dst);
            node->firstBit = s->firstBit;
            node->bits = s->bits;
            *link = node;
            s = s->next;
            link = &node->next;
        } while (s);
    }
    return changed != 0;
}
