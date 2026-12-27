// Lowering: turn a branch tuple into an adjacent comparison.
#include "fleet/lower_main.h"
#include "context.h"

struct BranchInfo { char pad[0x10]; unsigned bits; };
struct BranchSym { char pad[0x18]; BranchInfo *field_18; };

// @ 0x10044ee0 forced frame align pad; reg old dl; reg cc cl; swap 30
Tuple * __fastcall LoBranch(Tuple *t)
{
    Tuple *second = t->src->next;
    if ((((BranchSym *)second->sym)->field_18->bits & 0x1f000) == 0x2000) {
        unsigned char old = t->condition;
        unsigned char inv = TupCCUnsigned[old & 0x1f];
        // Keep both byte temporaries until the compiler orders the xor operands.
        __assume(inv <= 0xff);
        unsigned char cc = old ^ inv;
        __assume(cc <= 0xff);
        t->condition = (cc & 0x1f) ^ old;
    }
    second->reg = (tagSYM *)((char *)((void *&)tlsContext.registers) + 0x89e4);
    t->opcode = MapOpcode(0xff);
    LoMakeCmpAdjacent(t, (Tuple *)((BranchSym *)second->sym)->field_18);
    return t;
}
