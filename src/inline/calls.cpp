// Whether a call passes a value that one of the memory-barrier intrinsics made.
#include "inl_b226.h"

static __forceinline bool IsIntrinsic(Tuple *t, unsigned short wanted)
{
    unsigned short num = t->intrinsic;
    __assume(t != 0);
    return num == wanted;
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

// @ 0x100bc550 forced 0,1,2,3,4,6,7,9,10,14,15,22,23,25,26,16,20,21,24,8,5~,11,12,13,17,18,19; reg _def$1 ecx; cse L6#4 off; reg _num$1#3 ecx
int UsesMBArg(Tuple *t)
{
    for (Tuple *arg = t->src->next; arg; arg = arg->next) {
        if (IsReg(arg) && Read_def(Read_sym(arg))) {
            Tuple *made = Read_def(Read_sym(arg));
            if (made->opcode == OP_ASSIGN || made->opcode == OP_LDOBJ) {
                Tuple *def = DefOf(made, made->src);
                if (def) {
                    if (def->kind == KIND_INTRINSIC) {
                        if (IsIntrinsic(def, 0xba0) || IsIntrinsic(def, 0xdf) || IsIntrinsic(def, 0xde))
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
