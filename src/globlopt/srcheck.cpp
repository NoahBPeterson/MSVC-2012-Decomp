// Whether the uses of a symbol make it a bad candidate for the strength reduction of a multiplication.
#include "accessors.h"
#include "tuple.h"

enum { OP_ASSIGN = 0x510, OP_ADD = 0x52c, OP_SUB = 0x52d };

// A node of the list of instructions that use a symbol.
struct SRUse {
    SRUse *next;
    Tuple *tuple;
};

struct SRSymbol {
    char field_0[0x1c];
    void *def;                      // 0x1c
    char field_20[0x5c - 0x20];
    SRUse *uses;                    // 0x5c
};

int LoptSymHasSRBlockingHshDefs(tagSYM *sym);

// The tuples are read through accessors: they give `use` its register before `prev`, and keep the two kind tests apart.
CHECKED_READ(opcode)
CHECKED_READ(kind)
CHECKED_READ(prev)
CHECKED_READ(sym)
CHECKED_READ(src)
CHECKED_READ(dst)

// Is the operand a register or a variable?
static __forceinline int IsSymRef(Tuple *t)
{
    return (1 << Read_kind(t)) & 6;
}

// @ 0x1019cfc0 forced 0,1,17,19,21,22,23,24,27,28,2,4,5,9,3,6,7,8,10,11,12,20,25,26,18~,13,14,15,16; frame align pad
int LoptSymIsBadSRCandidateMul(tagSYM *sym)
{
    int hasAdd = 0;
    int hasCopy = 0;
    int isBlocked = 0;

    for (SRUse *use = ((SRSymbol *)sym)->uses; use; use = use->next) {
        Tuple *t = use->tuple;
        if (Read_opcode(t) == OP_ASSIGN) {
            // `tmp = x + c; x = tmp` (or `x - c`, or `c + x`) counts as an addition, any other copy does not.
            Tuple *prev = Read_prev(t);
            if (((Read_opcode(prev) == OP_ADD || Read_opcode(prev) == OP_SUB)
                 && !Tuple::CmpLeafs(Read_dst(prev), Read_src(t)) && !Tuple::CmpLeafs(Read_dst(t), Read_src(prev)))
                || (Read_opcode(prev) == OP_ADD
                    && !Tuple::CmpLeafs(Read_dst(prev), Read_src(t))
                    && !Tuple::CmpLeafs(Read_dst(t), Read_src(prev)->next))) {
                hasAdd = 1;
            } else {
                hasCopy = 1;
                // The original tests the kind twice.
                if (IsSymRef(Read_src(t)) && IsSymRef(Read_src(t)) && ((SRSymbol *)Read_sym(Read_src(t)))->def)
                    isBlocked = isBlocked || LoptSymHasSRBlockingHshDefs(Read_sym(Read_src(t)));
            }
        } else if (Read_opcode(t) == OP_ADD || Read_opcode(t) == OP_SUB) {
            hasAdd = 1;
        }
        if (hasAdd && hasCopy)
            break;
    }
    if (!hasAdd && hasCopy)
        return isBlocked;
    return 0;
}
