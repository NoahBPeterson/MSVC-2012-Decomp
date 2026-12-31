// Copies the operands of a compare into temporaries and moves the compare to its branch.
#include "symbol.h"
#include "tuple.h"
#include "context.h"
enum tagMEMPOOL { POOL_0 };
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagFUNC { char field_0[0xe8]; unsigned flags; };
// Copies an operand of the instruction into a temporary, and uses that.
static __forceinline void CopyOperand(Tuple *t, Tuple *leaf)
{
    Tuple *temp = Tuple::MakeTmpVar(leaf->type);
    if (temp->type.Size() >= 0x10) {
        CContext *state = &tlsContext;
        __assume(state != 0);
        state->func->flags |= 8;
    }
    Tuple *copy = Tuple::MakeUnary(0x510, leaf->type, temp, Tuple::Copy(leaf, POOL_0), Tuple::InsertAfter, t);
    Tuple::ReplaceSrc(t, leaf, Tuple::Copy(copy->dst, POOL_0));
}
// The first source operand. The reference and the __assume are invented: they leave an empty place in the instruction
// list, and the first type argument is then far enough from the function's start to get ecx, the register `branch` came
// in.
static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *&src = t->src;
    __assume(&src != 0);
    return src;
}
// @ 0x101c5010 exact
void BreakBranchSDSU(Tuple *branch)
{
    Tuple *compare = SrcOf(branch)->next->sym->def;
    CopyOperand(compare, SrcOf(compare));
    CopyOperand(compare, SrcOf(compare)->next);
    Tuple::Unlink(compare);
    Tuple::InsertBefore(branch, compare);
}
