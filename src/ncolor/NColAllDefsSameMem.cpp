// build: ltcg
// Do all the definitions of a lifetime copy from the same memory as the store that is to be sunk.
#include "tuple.h"

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;                        // 0x0
    unsigned position;                              // 0x4
};
struct tagNCOLLIFETIME {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
};

// The thread's state, which this build places at offset 0x10; this is its tuple table (tls_f654: the tuple at a position).
struct ThreadState {
    char pad_0[0xf644];
    Tuple **tuples;                                 // 0xf644, which lands on 0xf654 in this build
};
extern __declspec(thread) ThreadState tls_8;

// Stand-in so that the link sees what the original does: the second argument is never read, so no caller sets it.
__declspec(noinline) int __fastcall MscIsTupCopy(Tuple *t, int)
{
    return t->opcode == 0x13b || t->opcode == 0x154;
}

// @ 0x100c6700 layout layout: the original puts the copy case (the first test of each definition) out of line after the chain walk, as the profile orders the blocks; same instructions, 187 bytes against 186
int __fastcall NColAllDefsSameMem(tagNCOLLIFETIME *life, Tuple *store)
{
    Tuple *mem = store->dst;

    for (tagNCOLTUPNUMLIST *n = life->defs; n; n = n->next) {
        Tuple *t = tls_8.tuples[n->position];
        if (!(MscIsTupCopy(t, 0) && t->dst->kind == KIND_REG && (t->src->kind == 6 || t->src->kind == 2) &&
              t->dst->next == 0 && !Tuple::CmpLeafs(t->src, mem))) {
            do
                t = t->next;
            while (t->opcode == 0x577);
            if (!MscIsTupCopy(t, 0) || t->src->kind != KIND_REG)
                return 0;
            if (t->dst->kind != 2 && t->dst->kind != 6)
                return 0;
            if (Tuple::CmpLeafs(t->dst, mem))
                return 0;
        }
    }
    return 1;
}
