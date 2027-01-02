// Trivial accessors of Tuple's flags and type.
#include "tuple.h"

// @ 0x101e7c00 exact
unsigned char Tuple::get_scopeEntryKill()
{
    return scopeEntryKill;
}

// @ 0x101e7c10 exact
unsigned char Tuple::get_securitySideEffect()
{
    return securitySideEffect;
}

// @ 0x101e7c20 exact
TyBaseType Tuple::get_tupleTypeBaseType()
{
    return (TyBaseType)type.BaseType();
}
