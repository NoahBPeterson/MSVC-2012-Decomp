#include "tuple.h"
struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *root;
    char field_10[0x14];
    unsigned long size;
    long offset;
    tagSYM *renamed;
};
tagSYM *SymMakeEquiv(tagSYM *root, TupleType type, unsigned long size, long offset);

// The symbol a temporary was renamed to. For a part of one: the same part of the new symbol.
// @ 0x101ada60 forced 0,2,3,1
tagSYM *Tuple::GetRenameTmpSym(tagSYM *sym)
{
    if (!sym->size)
        return sym->renamed;
    tagSYM *root = sym->root;
    return SymMakeEquiv(root->renamed, sym->type, sym->size, sym->offset - root->offset);
}
