#include "symbol.h"

// Marks an operand, and its symbol if it has one, as a reference-counted pointer.
// @ 0x100ef6a0 forced 0,2,1
void Tuple::set_isRefPtr(unsigned char value)
{
    isRefPtr = value;
    if ((1 << kind) & 0xe)
        sym->isRefPtr = value;
}
