// Matches an extract or field-access IL tree node and returns its static rich type.
struct tagRICHTYPE;

struct tagILTREE {
    int op;              // 0x00
    int pad_04;
    int pad_08;
    tagILTREE *operand;  // 0x0c
};

tagRICHTYPE *__fastcall RdrGetStaticType(tagILTREE *tree);

// @ 0x10135300 forced 0,1,2,6,7,8,3,4,5
void __fastcall RdrMatchExtractOrField(tagILTREE *tree, tagRICHTYPE *&outType, long &outOffset)
{
    tagILTREE *op = tree->operand;
    if (op->op == 0x30) {
        tagILTREE *sub = op->operand;
        if (sub->op < 0x27)
            return;
        if (sub->op > 0x28 && sub->op != 0x9b && sub->op != 0xbd && sub->op != 0xb9)
            return;
    }
    tagRICHTYPE *type = RdrGetStaticType(tree);
    outType = type;
    if (type)
        outOffset = 0;
}
