#include "tuple.h"
struct tagSYM {
    char field_0[0xa];
    unsigned char flags;
};

static __forceinline void CopyPtrRef(Tuple *t, Tuple *src)
{
    if (((1u << src->kind) & 6) && (src->sym->flags & 0x40))
        t->set_isGcPtrRef(1);
}

// @ 0x100a6b30 forced 0,1,2,3,4,5,6,20,7,10,12,13,15,18,19,8,9,16,17,11,14
void GCSetPtrRefTuple(Tuple *t)
{
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        CopyPtrRef(t, t->src);
        break;
    case 0x510:
    case 0x512:
        CopyPtrRef(t, t->src);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // Fall through to propagate the reference to the destination.
    case 0x545:
    case 0x553:
        if ((1u << t->dst->kind) & 6) {
            if (t->flags & 0x80)
                t->dst->sym->flags |= 0x40;
            if (t->dst->sym->flags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
}
