// A move of a register to itself for its zero extension, after a branch that already gives it (mdmisc.obj).
#include "tuple.h"
#include "symbol.h"

unsigned char FgOnePathToLabel(Tuple *label);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *reg, int flag);

// The size in bytes, read as 16 bits as the original does.
#define SIZE_OF(t) (*(unsigned short *)&(t)->type & 0xfff)

// The kind of the second operand. volatile: the original reads it into a register before the comparison, and loads the
// operand again afterwards.
static __forceinline unsigned char SecondKind(Tuple *t)
{
    unsigned char kind = *(volatile unsigned char *)&(*(Tuple *volatile *)&t->next)->kind;
    __assume(kind <= 0x1f);
    return kind;
}

// Whether a branch with this opcode makes its comparison itself.
static __forceinline int ComparesAndBranches(unsigned op)
{
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op >= 0x71d)
        return 0;
    return op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

static __forceinline int IsConditionalBranch(Tuple *t)
{
    return t->kind == 0x11 && (t->condSetter || ComparesAndBranches(t->opcode_u32));
}

// Compared as numbers, with the assumption: this keeps the comparison of its own that the original has.
static __forceinline int RegisterIs(tagSYM *a, Tuple *t)
{
    unsigned long v = (unsigned long)a;
    __assume(v > 0xffff);
    return v == (unsigned long)t->reg;
}

// @ 0x10140f50 forced 0,1,38,2,3,4,12,13,15,16,18,19,36,37,14,17,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,5,6/7,8,9,10,11; cse L26#2 off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _a$1#1 edx; reg _b$1 esi; reg _dst$1 edx; reg t412 eax; reg t413 ecx; reg t418 eax; reg t419 ecx; reg _v$1 eax
int MdmOptimizeRedundantMoveZero(Tuple *t)
{
    if (t->opcode_u32 != 0x2a4)
        return 0;
    Tuple *branch = t->next;
    if (!branch || !IsConditionalBranch(branch) || !Tuple::HasBranchLabel(branch))
        return 0;
    unsigned char condition = branch->condition & 0x1f;
    if (condition != 1 && condition != 2)
        return 0;
    Tuple *label = branch->src->sym->label;
    Tuple *move = condition == 1 ? label->next : branch->next;
    if (!move || move->opcode_u32 != 0x2b5)
        return 0;
    Tuple *a = t->src;
    if (a->kind != 1 || SecondKind(a) != 1 || a->reg != a->next->reg || SIZE_OF(a) != 8)
        return 0;
    Tuple *b = move->src;
    if (b->kind != 1)
        return 0;
    unsigned char kind = SecondKind(b);
    if (kind != 1)
        return 0;
    Tuple *dst = move->dst;
    if (dst->kind != kind || b->reg != b->next->reg)
        return 0;
    if (!RegisterIs(b->reg, dst))
        return 0;
    if (MscGetCorrespondingXMMRegister(b->reg, 0) != MscGetCorrespondingXMMRegister(a->reg, 0))
        return 0;
    if (condition == 1) {
        if (!FgOnePathToLabel(label))
            return 0;
        Tuple *next = move->next;
        if (next && next->kind == 0x1a) {
            Tuple::ReplaceBranchTarget(branch, next, 0);
            Tuple::RemoveLabel(label);
        }
    }
    Tuple::Remove(move, 0);
    return 1;
}
