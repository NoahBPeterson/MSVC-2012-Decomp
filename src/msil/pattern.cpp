// Lowering of MSIL opcodes that wrap values in intrinsic tuples.
#include "fleet/tuple_s026.h"

// The object at Tuple::field_24 has a word at +0x18 used for the definer.
struct TempRegNode {
    char field_0[0x18];
    Tuple *definer;
};
