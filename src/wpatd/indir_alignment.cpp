// build: ltcg
#include "alignment.h"

// The real body (misc/parameters.cpp, 0x10188e60): the whole-program link knows that the call does not read the
// caller's own type, whose stack slot is then free.
__declspec(noinline) unsigned char MscRestrictAlign(TupleType type, unsigned char alignment)
{
    unsigned base = type.BaseType();
    if ((base == 6 || base == 7) && (1i64 << (unsigned char)(alignment - 1)) > 8)
        return encodeAlignment(8);
    return alignment;
}

// @ 0x10079a20 forced 0,1,2,3,4,5,6,7,16,17,8,9,10,11,12,15,13/14
unsigned char WpaTDRestrictAlignment(unsigned char alignment, TupleType type)
{
    if (alignment == 0xff || alignment == encodeAlignment(64) ||
        ((type.bits & 0xfff) && (1i64 << (unsigned char)(alignment - 1)) > (int)(type.bits & 0xfff))) {
        // As a 16-bit field in the test: written alike, the two masks are computed once.
        unsigned char limit = (unsigned short)type.bits & 0xfff ? encodeAlignment((int)(type.bits & 0xfff) * 2 - 1)
                                                                : encodeAlignment(8);
        alignment = MscRestrictAlign(type, limit);
    }
    return alignment;
}

// @ 0x10079c20 forced 0,1,17,2,3,4,11,12,13,14,15,16/5,6,7,8,9,10; speed off
void WpaTDAddAlignToIndir(tagFUNC *func, Tuple *, Tuple *indir)
{
    if (!indir->src || indir->src->kind != 2 || indir->dst)
        return;
    unsigned char source;
    if (!WpaTDLeafHasMemRefAlignInfo(indir->src, &source))
        return;
    unsigned char alignment;
    if (indir->field_38) {
        unsigned char bytes = WpaTDConvertIntValToAlign(indir->field_38);
        if (!bytes)
            return;
        unsigned char limit = encodeAlignment(bytes);
        alignment = source <= limit ? source : limit;
    } else {
        alignment = source;
    }
    alignment = WpaTDRestrictAlignment(alignment, indir->type);
    unsigned char &current = (unsigned char &)indir->field_3c;
    if (alignment > current) {
        if (NoCodeGenPass.value) {
            tagCALLGRAPHNODE *node = func->symbol->node;
            if (node)
                node->flags |= 2;
        } else {
            current = alignment;
        }
    }
}
