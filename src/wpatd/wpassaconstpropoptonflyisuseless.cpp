// Top-down SSA constant propagation and alignment information.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    unsigned field_0;
    tagSYMBOL *symbol;
    char field_8[0x10];
    unsigned field_18;
};
struct tagWPACONSTINFO {
    unsigned char kind;
    char field_1[15];
};

static __forceinline unsigned SsaNumber(Tuple *t)
{
    return (unsigned)t->field_14 >> 2;
}

static __forceinline int IsFunction(Tuple *t)
{
    int found = t->type.BaseType() == 5;
    __assume(found <= 1);
    return found;
}
// @ 0x1007afc0 forced 0,1,2,7,8,3,4,5,6
int WpaSSAConstPropOptOnFlyIsUseless(Tuple *instr, Tuple *operand)
{
    if (operand->operandFlags & 0x80)
        return 1;
    if (IsFunction(operand) != IsFunction(instr))
        return 1;
    if (instr->kind != 0xc)
        return 1;
    switch (instr->opcode) {
    case 0x529:
    case 0x53d:
    case 0x545:
        return 1;
    }
    return 0;
}

void WpaFinalizeRestrictParamInfo(tagSYMBOL *entry);
void WpaGlobOpt(tagFUNC *func);
