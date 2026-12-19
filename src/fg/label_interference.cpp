#include "tuple.h"

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short flags;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[12];
    tagSYM *base;
    char field_10[0x10];
    unsigned long index;
    int size;
    int offset;
};
int FgTransferLabelRefs(Tuple *, Tuple *);
unsigned char SbvTestBit(tagBV *, unsigned long);

// @ 0x101a32e0 open 62% frame: no stack word, so the transfer becomes a tail jump; second flag update stays hot
void FgCoalesceLabel(Tuple *from, Tuple *to)
{
    if (((LabelInfo *)from->indirectSym)->flags & 4) {
        ((LabelInfo *)to->indirectSym)->flags |= 4;
        if (((LabelInfo *)from->indirectSym)->flags & 0x10)
            ((LabelInfo *)to->indirectSym)->flags |= 0x10;
    }
    FgTransferLabelRefs(from, to);
}

// @ 0x10197550 forced 0,2,3,5,6,7,9,10,11,8,1/4; reg t203 eax
unsigned char FgTupInterferesWithJcc(Tuple *t, Tuple *jump)
{
    if (!(t->flags & 1))
        return 0;
    tagSYM *reg = jump->src->next->reg;
    Tuple *dst = Tuple::FindDstRegInterf(t, reg);
    if (!dst)
        return 0;
    tagSYM *src = Tuple::FindSrcRegInterf(jump, reg)->reg;
    if (dst->kind == 0xa)
        return SbvTestBit((tagBV *)dst->sym, src->base->index);
    tagSYM *written = dst->reg;
    if (src == written ||
        (src->offset < written->offset + written->size &&
         written->offset < src->offset + src->size))
        return 1;
    return 0;
}
