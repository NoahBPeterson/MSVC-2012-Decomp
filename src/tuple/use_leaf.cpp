#include "tuple.h"
enum tagMEMPOOL { Pool0 };

// @ 0x100da710 forced frame align on
Tuple *Tuple::UseLeaf(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 0xffe;
    __assume(mask <= 0xffe); // Keep the masked value in eax rather than folding it into test.
    if (mask) {
        if (leaf->operandFlags & 0x40)
            leaf = Copy(leaf, Pool0);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}
