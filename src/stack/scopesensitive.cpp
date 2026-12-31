// Is a stack symbol sensitive to scope (stack.obj).
#include "symbol.h"
#include "tuple.h"



extern TupleType g_103f3398;
extern TupleType g_103f339c;
extern TupleType g_103f33a0;

// Whether the variable a symbol belongs to is a large local whose slot has to follow its scope.
// @ 0x100cc8f0 forced 0,1,2,16,17,3,4,5,6,8,10,12,14,15,13,7,9,11
int StkIsScopeSensitiveLocal(tagSYM *sym)
{
    int sensitive = 0;
    tagSYM *variable = sym->owner_sym;
    if (!variable->owner_sym->name_4 || variable->kind != 4 || !(variable->flags & 2))
        return 0;
    const TupleType &type = variable->type;
    if (!TupleType::EquivType(type, g_103f3398) && !TupleType::EquivType(type, g_103f339c) &&
        !TupleType::EquivType(type, g_103f33a0)) {
        if (!(type.BaseType() == 0xc && type.Size() <= 16) && !(type.BaseType() == 0xd && type.Size() <= 16) &&
            !(type.BaseType() == 0xe && type.Size() <= 16) && variable->size > 16)
            sensitive = 1;
    }
    return sensitive;
}
