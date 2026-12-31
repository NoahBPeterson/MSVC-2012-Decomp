// Moves a compare down to the branch that uses it, with its memory operands loaded first where they are.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
Tuple *LoMakeTmpVarReg(TupleType type);
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}

unsigned long LoMoveOpcode(TupleType type);
// Loads the source into a new register unless it cannot change between here and the branch.
static __forceinline void LoadSource(Tuple *compare, Tuple *src)
{
    unsigned char kind = src->kind;
    if (In(kind, 6) || kind == 6) {
        TupleType type = src->type;
        Tuple *loaded = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(LoMoveOpcode(type), type, loaded, src, Tuple::InsertBefore, compare);
        Tuple::ReplaceSrc(compare, src, loaded);
    }
}
// @ 0x10044f60 forced 0,9,1,2,4,5,6,8,7,3~
void LoMakeCmpAdjacent(Tuple *branch, Tuple *compare)
{
    if (branch->prev != compare && compare->opcode == 0x53d) {
        LoadSource(compare, compare->src);
        LoadSource(compare, compare->src->next);
        Tuple::Unlink(compare);
        Tuple::InsertBefore(branch, compare);
    }
}
