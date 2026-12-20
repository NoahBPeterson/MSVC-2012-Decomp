// Is the induction variable's list of uses irregular (a use that is not an add/sub of a matching pair)?
#include "tuple.h"

struct tagSYM;

#pragma pack(push, 1)
struct IrregUse {
    IrregUse *next;                 // +0
    Tuple *tuple;                   // +4
};
struct IrregSym {
    char pad_0[0x5c];
    IrregUse *uses;                 // +0x5c
};
#pragma pack(pop)

int __fastcall CmpLeafs(Tuple *a, Tuple *b);

// @ 0x1015e160 open 98% regalloc: the original keeps the tuple in ecx and the irregular flag in eax (reloaded from [ebp-4]); this build puts the tuple in eax and the flag in edx, and lays out the tail blocks differently
int __fastcall LoptIsIrregularIV(tagSYM *sym)
{
    int seen = 0;
    int irregular = 0;
    for (IrregUse *use = ((IrregSym *)sym)->uses; use; use = use->next) {
        Tuple *a = use->tuple;
        if (a->opcode == 0x510) {
            Tuple *b = a->prev;
            if (b->opcode == 0x52c || b->opcode == 0x52d) {
                if (!CmpLeafs(b->dst, a->src) && !CmpLeafs(a->dst, b->src)) {
                    seen = 1;
                    if (irregular)
                        break;
                    continue;
                }
            }
            irregular = 1;
        } else if (a->opcode == 0x52c || a->opcode == 0x52d) {
            seen = 1;
        }
        if (!seen)
            break;
    }
    return seen && irregular;
}
