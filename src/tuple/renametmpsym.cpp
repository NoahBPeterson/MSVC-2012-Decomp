#include "symbol.h"
#include "tuple.h"
tagSYM *SymMakeEquiv(tagSYM *root, TupleType type, unsigned long size, long offset);

// The symbol a temporary was renamed to. For a part of one: the same part of the new symbol.
// @ 0x101ada60 forced 0,2,3,1
tagSYM *Tuple::GetRenameTmpSym(tagSYM *sym)
{
    if (!sym->size_u)
        return sym->renamed;
    tagSYM *root = sym->root;
    return SymMakeEquiv(root->renamed, sym->type, sym->size_u, sym->offset - root->offset);
}
