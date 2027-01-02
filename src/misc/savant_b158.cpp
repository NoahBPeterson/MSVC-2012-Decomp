// misc.obj: MscCxxGenChkHelper and MscFixGotoLinenumber; getflags.obj: substr.
#include "module.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"

// A reference to a label: one per branch that targets it, listed from the label tuple's src (+0x30).
struct BranchRef {
    void *field_0;
    BranchRef *next;                            // 0x04
    char pad_8[8];
    Tuple *branch;                              // 0x10
    int field_14;
    unsigned mark;                              // 0x18
};

// The symbol of a branch's target operand (src +0x24).
#pragma pack(push, 1)
struct BranchTargetSym {
    char pad_0[0x37];
    Tuple *label;                               // 0x37
};
#pragma pack(pop)

// The thread-local compiler state, at offset 0 of the thread block.

// Tuple kinds and the branch opcodes (as fgopt's tail merging reads them).
enum {
    KIND_RETURN = 0x0f,
    KIND_BRANCH = 0x11,
    KIND_SWITCH = 0x13,

};
enum { OPCBRANCH = 0x54d };

#define IS_CBRANCH_OP(op)                                                                       \
    ((op) == OPCBRANCH || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f &&   \
                           (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode_u32))
#define IS_GOTO(t) ((t)->kind == KIND_BRANCH && !IS_CBRANCH(t))

#include "accessors.h"
CHECKED_READ(line)

// Whether a branch to the label stands on a later line.
static __forceinline bool HasLaterBranch(Tuple *label, Tuple *next)
{
    unsigned short line = Read_line(next);
    for (BranchRef *ref = (BranchRef *)label->src; ref; ref = ref->next) {
        Tuple *branch = ref->branch;
        if (branch->kind == KIND_BRANCH && branch->line > line && branch->line && line)
            return true;
    }
    return false;
}

// @ 0x10096bd0 forced 0,1,42,2,3,4,39,40,41,5,6,7,13,14,15,16,25,26,27,28,38,29,30,31,37,32,33,36,17,18,19,34,35/8,9,10,11,12,20,21,22,23,24; reg _nextInstr$1 edi; reg t426 edx
void __fastcall MscFixGotoLinenumber(tagFUNC *func)
{
    if (!(tlsContext.module->flags & 0x1000) && !(tlsContext.module->flagByte & 1))
        return;
    for (Tuple *t = func->graph->last->last; t; t = t->prev) {
        if (!IS_GOTO(t))
            continue;
        Tuple *nextInstr = Tuple::FindNextInstr(t);
        if (!nextInstr || t->line != nextInstr->line || !t->line)
            continue;
        if (IS_GOTO(nextInstr))
            continue;
        Tuple *label = t->next;
        if (label && label->kind == KIND_LABEL) {
            Tuple *labelNext = label->next;
            Tuple *after = ((BranchTargetSym *)t->src->sym)->label->next;
            if (after) {
                // The checked reads keep the tests for 0 after both comparisons.
                if (Read_line(after) == Read_line(labelNext) && Read_line(after)
                    && Read_line(labelNext)) {
                    if (HasLaterBranch(label, labelNext))
                        continue;
                }
            }
        }
        t->line = (unsigned short)Tuple::FindPrevLineOffset(t);
    }
}

// ---- getflags.obj ----

typedef unsigned short WChar;

