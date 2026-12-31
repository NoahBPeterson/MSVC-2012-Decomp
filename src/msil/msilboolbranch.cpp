// build: /Zc:wchar_t-
// Lowers a branch on a value being true or false: compare with zero, then branch to the target label.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
enum TyBaseType { TYBT_NONE };
enum TyFEAlign { TYFEA_NONE };
struct tagLABELOFFSETLIST;
struct tag_TARGETFIXUPLIST;
__declspec(noreturn) void assert(const unsigned short *, int);
Tuple *MSILHandleNonEmptyStack(Tuple *, unsigned, tag_TARGETFIXUPLIST **, Tuple *);
Tuple *MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
Tuple *MSILCopyStack(Tuple *);
// @ 0x101fa220 forced frame align pad
Tuple *MSILBoolBranch(Tuple *cond, unsigned char op, Tuple *target, Tuple *where, unsigned offset, tagLABELOFFSETLIST *labels, tag_TARGETFIXUPLIST **fixups)
{
    Tuple *stack = cond->prev;
    TupleType type = cond->type;
    if (stack) {
        if (target->field_28 < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c", 0x996);
        stack = MSILHandleNonEmptyStack(stack, target->field_28 + offset, fixups, where);
    }
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, cond, Tuple::MakeIntConst(type, 0), Tuple::InsertBefore, where);
    int delta = target->field_28;
    Tuple::Free(target);
    Tuple *label = MSILGetTargetLabel(labels, delta + offset);
    Tuple::MakeBranch(0x546, op, label, cmp->dst, cmp, Tuple::InsertBefore, where);
    return MSILCopyStack(stack);
}
