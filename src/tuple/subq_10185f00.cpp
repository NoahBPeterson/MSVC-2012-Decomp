// Whether a register is used along the instruction list and the blocks it branches to.
#include "sym.h"
#include "context.h"

static __forceinline int IsUnconditionalOp(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline int IsRealBranch(Tuple *t)
{
    unsigned op;
    return t->field_3c || (op = t->opcode) == 0x54d || (op > 0x5bb && !IsUnconditionalOp(op));
}

// @ 0x10185f00 forced 0,21,22,1,2,3,24,25,4,5,17,20,18,19,6,7,8,9,15,23/10,11,12,13,14,16
int Tuple::ListUsesRegInternal(Tuple *list, tagSYM *reg)
{
    for (; list->kind != 0x18; list = list->next) {
        unsigned char kind = list->kind;
        if (list->flags & TUPLE_IS_INSTR) {
            if (FindSrcRegInterf(list, reg))
                return 1;
            if (FindDstRegInterf(list, reg))
                return 0;
            if (kind == 0xf)
                return 0;
            if (kind == 0x11) {              // a branch
                if (!HasBranchLabel(list))
                    return 1;
                if (IsRealBranch(list)) {
                    Tuple *target = list->src->sym->label.target;
                    if (ListUsesRegInternal(target, reg))
                        return 1;
                } else {
                    list = list->src->sym->label.target;
                }
            }
        }
        if (list->kind == KIND_LABEL) {      // mark a label once per walk
            int seen = list->field_3c;
            if (seen == ((volatile int &)tlsContext.labelGeneration))
                return 0;
            list->field_3c = ((volatile int &)tlsContext.labelGeneration);
        }
    }
    return 0;
}
