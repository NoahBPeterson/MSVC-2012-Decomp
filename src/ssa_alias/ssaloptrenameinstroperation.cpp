// Renames the operands an instruction reads and writes while a loop is walked.
#include "symbol.h"
#include "tuple.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
extern const unsigned long RegAttrib[];
// Whether the leaf is a register or memory operand, apart from registers that are not tracked.
static __forceinline bool IsTracked(Tuple *leaf)
{
    return (1 << leaf->kind & 0x66)
        && !(leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number_int] & 4));
}
enum SSACLASS { SSA_1 = 1, SSA_2 = 2, SSA_3 = 3 };
struct tagBLOCK;
void SsaLoptRenameRval(Tuple *leaf, Tuple *t, tagBLOCK *block, SSACLASS cls);
void SsaLoptRenameLval(Tuple *leaf, Tuple *t, tagBLOCK *block, int);
void SsaOptRenameOperation(Tuple *t, tagBLOCK *block);
void SsaOptKillReaching(Tuple *t, tagBLOCK *block, SSACLASS cls);
// @ 0x101e5950 forced conv ?SsaOptKillReaching@@YIXPAVTuple@@PAUtagBLOCK@@W4SSACLASS@@@Z dead=1; conv ?SsaLoptRenameLval@@YIXPAVTuple@@0PAUtagBLOCK@@H@Z dead=3
void SsaLoptRenameInstrOperation(Tuple *t, tagBLOCK *block, int reads)
{
    if (reads && t->opcode != 0x529) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            if (IsTracked(leaf))
                SsaLoptRenameRval(leaf, t, block, SSA_2);
        if (t->kind == 0xc)
            SsaOptRenameOperation(t, block);
        if (t->kind == 0xc || t->kind == 0xe)
            SsaOptKillReaching(t, block, SSA_2);
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
        if (IsTracked(leaf) || t->opcode == 0x529 && leaf->kind == 7)
            SsaLoptRenameLval(leaf, t, block, 0);
}
