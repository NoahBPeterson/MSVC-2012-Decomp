// Exit liveness for scalar and vector register banks.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char field_8;
    unsigned char flags;
    char field_a[2];
    tagSYM *alias;
    char field_10[0x10];
    unsigned reg;
    char field_24[0x40];
};
extern const unsigned long RegAttrib[];
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);

// @ 0x10079cd0 forced 0,1,3,4,5,9,10,12,13,14,18,19,20,22,6,8,7,11,2,15,17,16,21; reg t600 ecx; prio t594 first; reg t594 ecx; reg t593 eax
void LmdInsertExitLiveOut(Tuple *exit)
{
    unsigned result = ((unsigned &)tlsContext.resultReg);
    if (result) {
        Tuple *t = Tuple::MakeExcept(0x577, tlsContext.registers[result].type);
        Tuple::AppendSrc(t, Tuple::MakePhysReg(result, tlsContext.registers[result].type));
        Tuple::InsertAfter(exit, t);
    }
    Tuple *stack = Tuple::MakeExcept(0x577, tlsContext.registers[5].type);
    Tuple::AppendSrc(stack, Tuple::MakePhysReg(5, tlsContext.registers[5].type));
    Tuple::InsertAfter(exit, stack);

    Tuple *scalar = 0;
    for (unsigned i = 1; i <= 16; ++i) {
        if ((RegAttrib[i] & 3) == 1) {
            unsigned reg = tlsContext.registers[i].alias->reg;
            if (tlsContext.registers[reg].flags & 0x10) {
                Tuple *src = Tuple::MakePhysReg(reg, tlsContext.registers[reg].type);
                if (!scalar)
                    scalar = Tuple::MakeExcept(0x577, tlsContext.registers[1].type);
                Tuple::AppendSrc(scalar, src);
            }
        }
    }
    if (scalar)
        Tuple::InsertAfter(exit, scalar);

    Tuple *vector = 0;
    for (unsigned i = 0x140; i <= 0x14f; ++i) {
        if ((RegAttrib[i] & 3) == 1) {
            unsigned reg = MscGetCorrespondingXMMRegister(tlsContext.registers + i, 0)->reg;
            if (tlsContext.registers[reg].flags & 0x10) {
                Tuple *src = Tuple::MakePhysReg(reg, tlsContext.registers[reg].type);
                if (!vector)
                    vector = Tuple::MakeExcept(0x577, tlsContext.registers[0x90].type);
                Tuple::AppendSrc(vector, src);
            }
        }
    }
    if (vector)
        Tuple::InsertAfter(exit, vector);
}
