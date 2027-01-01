// Points each branch that ended up at the end of the function to the label in front of the return.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "tuple.h"
#include "context.h"
struct tagSYM;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagARC {
    tagARC *next;
    int field_4;
    int field_8;
    tagBLOCK *target;
};

struct tagBV;
struct tagFBVNEXTPOS {
    int field_0[5];
};
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
tagBLOCK *FgFindBlock2(int, tagBLOCK *);
// noalias: its body (src/fgopt/scopeexit.cpp) writes only through its arguments and keeps none of them. The original's
// whole-program link could see that.
__declspec(noalias) Tuple *FgGetNextScopeExit(Tuple **, long *, tagARC **, Tuple **);
static __forceinline bool IsJump(Tuple *t)
{
    return t->kind == 0x11 && !t->field_3c && t->opcode != 0x54d
        && ((unsigned)t->opcode <= 0x5bb || (unsigned)t->opcode >= 0x71d || t->opcode == 0x627 || t->opcode == 0x63f
            || t->opcode == 0x6ae || t->opcode == 0x6af);
}
// @ 0x101ec6b0 exact
void WrnFixUpReturnGotoLabels(tagFUNC *func, tagBV *blocks, Tuple *label)
{
    tagFBVNEXTPOS position;
    unsigned long n = FbvNextEx(blocks, &position);
    if (n == -1)
        return;
    tagBLOCK *block = FgFindBlock2(n, func->graph->first);
    for (;;) {
        Tuple *jump;
        for (jump = block->last->prev; jump != block->first; jump = jump->prev)
            if (jump->flags & 1 && (IsJump(jump) || jump->opcode == 0x54b))
                break;
        tagBLOCK *target = block->arcs->target;
        if (jump->opcode == 0x54b) {
            long outer = jump->prev->field_3c;
            Tuple *exit = 0;
            Tuple *place = (Tuple *)((tagSYMBOL *)jump->src->sym)->init;
            long scope = outer;
            if (outer != ((long &)tlsContext.level)) {
                do
                    FgGetNextScopeExit(&place, &scope, 0, &exit);
                while (scope != ((long &)tlsContext.level));
            }
            Tuple::ReplaceBranchTarget(exit, label, 0);
        } else {
            while (target->flags_u8 & 2 && target != func->graph->last && target->arcs && !target->arcs->next)
                target = target->arcs->target;
            if (target == func->graph->last)
                Tuple::ReplaceBranchTarget(jump, label, 0);
        }
        n = FbvNextEx(0, &position);
        if (n == -1)
            break;
        block = FgFindBlock2(n, block);
    }
}
