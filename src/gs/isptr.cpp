#include "symbol.h"
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned typeKind : 5;
    unsigned field_3b_5 : 27;
};
#pragma pack(pop)

// 1 when a symbol is a pointer as far as /GS cares: marked so, or of a pointer kind.
// @ 0x10051120 exact
int GSIsPtr(tagSYM *sym)
{
    if (sym->flags_a & 8)
        return 1;
    tagSYMBOL *symbol = sym->root->symbol;
    if (symbol && (symbol->typeKind == 3 || symbol->typeKind == 4 || symbol->typeKind == 12))
        return 1;
    return 0;
}
