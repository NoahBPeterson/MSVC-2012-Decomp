enum tagMEMPOOL { Pool0 };
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    char field_0[12];
    tagSYM *base;
};
class Tuple {
public:
    char field_0[12];
    unsigned char kind, flags;
    char field_e[2];
    TupleType type;
    char field_14[8];
    unsigned operandFlags;
    unsigned field_20;
    tagSYM *sym;
    char field_28[8];
    Tuple *src, *dst;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *, Tuple *, Tuple *);
    static void Free(Tuple *);
};
void OptRenameTmpRegs(Tuple *);
void OptRenameLeafTmpRegs(Tuple *);
void SymFree(tagSYM *);

// @ 0x101a84f0 open 84% frame: missing push ecx and pop ecx even with a named TupleType copy under LTCG
void OptChangeSrcType(Tuple *src, TupleType type)
{
    if (src->type.bits != type.bits)
        Tuple::ChangeLeafType(src, type);
}

// @ 0x101aed70 open 68% frame: no eight-byte stack alignment or local word; non-leaf path falls through
Tuple *OptDupPureTree(Tuple *tree)
{
    Tuple *copy = Tuple::Copy(tree, Pool0);
    if (copy->flags & 1)
        OptRenameTmpRegs(copy);
    else
        OptRenameLeafTmpRegs(copy);
    return copy;
}

// @ 0x100608d0 open 86% frame: missing ebp frame and local word; kind mask uses test instead of and
Tuple *OptLiftSrc(Tuple *tree, Tuple *parent)
{
    Tuple *src = tree->src;
    tree->src = 0;
    if ((1u << src->kind) & 0xffe)
        src->operandFlags &= ~0x40;
    SymFree(tree->dst->sym->base);
    if (parent)
        src = Tuple::ReplaceAndUnlinkSrc(parent, tree, src);
    Tuple::Free(tree);
    return src;
}
