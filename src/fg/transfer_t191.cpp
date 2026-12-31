// Transferring label references between tuples.
#include "tuple.h"

// tagBLOCK's flag word at +0x47.
#pragma pack(push, 1)
struct BlockBits {
    char pad[0x47];
    unsigned short flags;
};
#pragma pack(pop)

void FgTransferLabelRefsNoRemove(Tuple *, Tuple *);
int FgCantCoalesceLabel(Tuple *);
void FgCoalesceNBRefs(Tuple *, Tuple *);

// @ 0x101a3310 forced 0,2,4,5,1,3; frame align pad
int __fastcall FgTransferLabelRefs(Tuple *a, Tuple *b)
{
    FgTransferLabelRefsNoRemove(a, b);
    if (FgCantCoalesceLabel(a))
        return 0;
    if (((BlockBits *)a->field_2c)->flags & 1) {
        FgCoalesceNBRefs(a, b);
        return 0;
    }
    Tuple::RemoveLabel(a);
    return 1;
}
