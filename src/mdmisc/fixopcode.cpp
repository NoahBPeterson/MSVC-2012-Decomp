// Moves that a changed operand made redundant, or that have a shorter form.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)
CHECKED_READ(next)

struct tagIntConst {
    char field_0[0x28];
    __int64 value;                  // +0x28
};

unsigned long MapOpcode(unsigned long opcode);

// @ 0x1013e8c0 forced 0,6,7,8,9,10,11,12,13,15,14,1,2,3,4,5; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L4#3 off; reg t215 ecx; reg t218 edx; reg t221 ecx
void MdmFixOpcodeForMemToReg(Tuple *t, Tuple *)
{
    if (t->opcode == 0x32) {
        Tuple *a = t->src;
        if (a->kind == KIND_REG && Read_kind(Read_next(a)) == 7 && ((tagIntConst *)Read_next(a))->value == 0) {
            t->opcode = MapOpcode(0x2a4);
            Tuple::ReplaceSrc(t, a->next, a);
        }
    }
    int opcode = t->opcode;
    if (opcode == 0x13b || opcode == 0x154 || opcode == 0x159 || opcode == 0x15a || opcode == 0x155) {
        if (t->src->kind == KIND_REG && t->dst->kind == KIND_REG && t->dst->reg == t->src->reg)
            Tuple::Remove(t, 0);
    }
}
