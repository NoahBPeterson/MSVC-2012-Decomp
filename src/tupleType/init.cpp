#include "tuple.h"
enum TyBaseType { TY_0 };
enum TyFEAlign { ALIGN_0 };

// Packs a size (12 bits) and a base type (5 bits) into a type word. The alignment is not used.
// @ 0x1007da70 exact
void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
