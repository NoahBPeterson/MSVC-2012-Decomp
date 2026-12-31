// LurStrengthReductionNewInstr (lur.obj): the instruction that replaces one the strength reduction rewrites.
#include "tuple.h"
enum SR_Action { SR_NONE };


unsigned short __fastcall LurGetRotateOpcode(int size, int left);

// @ 0x1004b920 forced 0,8,9,1,2,3,4,5,7,6; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad
Tuple *__fastcall LurStrengthReductionNewInstr(Tuple *base, TupleType type, SR_Action action)
{
    unsigned opcode = base->opcode_u32;
    if (!action || opcode == 0x529 || opcode == 0x510)
        return Tuple::MakeInstr(opcode, type, 0, 0);
    Tuple *count = base->src->next;
    int left = opcode == 0x52c;
    if (count->value < 0)
        left = !left;
    TupleType copy(type);
    unsigned short number = LurGetRotateOpcode(copy.bits & 0xfff, left);
    return Tuple::MakeIntrinsic(0x553, copy, 0, 0, 0, 0, 0, number, 0, 0);
}
