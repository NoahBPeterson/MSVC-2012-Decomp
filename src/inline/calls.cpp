// Whether a call passes a value that one of the memory-barrier intrinsics made.
#include "inl_b226.h"

static __forceinline bool IsBarrierIntrinsic(Tuple *def)
{
    unsigned short num = def->intrinsic;
    __assume(def != 0);
    return num == 0xba0 || num == 0xdf || num == 0xde;
}

// The instruction that defines a register operand.
static __forceinline Tuple *DefOf(Tuple *t, Tuple *leaf)
{
    if (IsReg(leaf) && Read_def(Read_sym(leaf)))
        return Read_def(Read_sym(leaf));
    if (IsReg(leaf) && Read_sym(leaf)->kind == 3 && !Read_sym(leaf)->def && (Read_sym(leaf)->field_b & 4)) {
        Tuple *dst;
        return Tuple::FindDef(t, leaf, &dst);
    }
    return 0;
}

// @ 0x100bc550 open 95% other: whole body, not tuned yet: registers and block order
int UsesMBArg(Tuple *t)
{
    for (Tuple *arg = t->src->next; arg; arg = arg->next) {
        if (IsReg(arg) && Read_def(Read_sym(arg))) {
            Tuple *made = Read_def(Read_sym(arg));
            if (made->opcode == OP_ASSIGN || made->opcode == OP_LDOBJ) {
                Tuple *def = DefOf(made, made->src);
                if (def) {
                    if (def->kind == KIND_INTRINSIC) {
                        unsigned short num = def->intrinsic;
                        if (num == 0xba0 || num == 0xdf || num == 0xde)
                            return 1;
                    } else if (def->opcode == 0x583) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
