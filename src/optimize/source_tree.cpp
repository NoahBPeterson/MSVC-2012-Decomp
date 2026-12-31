#include "tuple.h"
enum tagMEMPOOL { Pool0 };
struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
void OptRenameTmpRegs(Tuple *);
void OptRenameLeafTmpRegs(Tuple *);
void SymFree(tagSYM *);

// @ 0x101a84f0 forced frame align pad
void OptChangeSrcType(Tuple *src, TupleType type)
{
    if (src->type.bits != type.bits)
        Tuple::ChangeLeafType(src, type);
}

// @ 0x101aed70 forced 0,2,3,1; frame align on
Tuple *OptDupPureTree(Tuple *tree)
{
    Tuple *copy = Tuple::Copy(tree, Pool0);
    if (copy->flags & 1)
        OptRenameTmpRegs(copy);
    else
        OptRenameLeafTmpRegs(copy);
    return copy;
}

// @ 0x100608d0 exact
Tuple *OptLiftSrc(Tuple *tree, Tuple *parent)
{
    Tuple *src = tree->src;
    tree->src = 0;
    unsigned mask = (1u << src->kind) & 0xffe;
    __assume(mask <= 0xffe); // Keep the masked value in eax for the branch.
    if (mask)
        src->operandFlags &= ~0x40;
    SymFree(tree->dst->sym->base);
    if (parent)
        src = Tuple::ReplaceAndUnlinkSrc(parent, tree, src);
    Tuple::Free(tree);
    return src;
}
