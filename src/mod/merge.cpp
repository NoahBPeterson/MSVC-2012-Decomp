// Rules deciding whether two symbols can be merged.
#include "mod.h"
#include "context.h"

// True when one symbol is a native pointer-to-member and the other a managed
// one. The two cases are asymmetric in the symbol's TypeInfo bits.
// @ 0x101d7780 exact
int ModIsNativeAndManagedPointersToMembers(tagSYMBOL *a, tagSYMBOL *b)
{
    int result;
    if ((a->module->flags398 & 2) || !(b->module->flags398 & 2)) {
        result = 0;
    } else {
        unsigned info = a->typeInfo & 0x1f;
        result = 1;
        if (info == (unsigned)result || info == 4) {
            if ((b->typeInfo & 0x1f) != 6 || a->type_1c != 4 || b->type_1c != 4)
                result = 0;
        } else {
            result = 0;
        }
    }
    return result;
}

// Visual C++'s built-in vector symbols: the second symbol's TypeInfo selects
// the vector width, which must match the first symbol's type.
// @ 0x101d7720 forced 0,2,3,4,5,6,7,8,9,10,11,14,15,12,13,1
int ModIsBuildtinVectorSymbol(tagSYMBOL *a, tagSYMBOL *b)
{
    unsigned ai = a->typeInfo & 0x1f;
    if (ai != 0xd)
        return 0;
    switch (b->typeInfo & 0x1f) {
    case 0x16: return a->type_1c == 0x1e;
    case 0x15: return a->type_1c == 0x1f;
    case 0x14: return a->type_1c == 0x1d;
    case 0x13: return a->type_1c == 0x10;
    case 0x12: return a->type_1c == 0x11;
    case 0x11: return a->type_1c == 0x12;
    }
    return 0;
}

// A managed global reference may link with a native-only global definition.
// @ 0x101d77d0 exact
int ModManagedGlobalRefLinkWithNativeOnlyGlobalDef(tagSYMBOL *sym)
{
    unsigned flags = tlsContext.module->flags398;
    if (!(flags & 2) || (flags & 1))
        return 0;
    if (sym->typeInfo & 0x8000)
        return 0;
    if (!(sym->typeInfo & 0x80000))
        return 0;
    tagGLOBALREF *ref = (tagGLOBALREF *)sym->field_54_int;
    tagSYMBOL *def = ref->definition;
    if (!def)
        return 0;
    unsigned info = def->typeInfo;
    if (!(info & 0x100000))
        return 0;
    return (info & 0x1e0) == 0xa0;
}
