// Offset of a label operand in code emission.
// For a tuple of kind 0x1a the label tuple is linked from field_2c, otherwise
// it is the tuple in field_24; the offset lives in the label tuple's ud_link.

#include "tuple.h"

// @ 0x100c4540 forced 0,2,3,1
long __fastcall WvmCoGetLabelOffset(Tuple *tuple)
{
    Tuple *label;
    if (tuple->kind == 0x1a)
        label = (Tuple *)tuple->field_2c;
    else
        label = (Tuple *)tuple->field_24;
    return (long)label->ud_link;
}
