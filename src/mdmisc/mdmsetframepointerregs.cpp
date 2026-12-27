// Chooses the registers through which a function reaches its parameters, its locals and its saved registers.
#include "context.h"
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
struct tagSYM { char field_0[0x64]; };
struct tagFUNC {
    tagSYMBOL *sym;
    char field_4[0x58];
    unsigned char field_5c;
    char field_5d[0x17];
    tagSYM *field_74;
    tagSYM *field_78;
    tagSYM *field_7c;
    tagSYM *field_80;
    tagSYM *field_84;
    char field_88[0x5c];
    unsigned field_e4_0 : 12;
    unsigned dynamic : 1;
    unsigned field_e4_13 : 19;
    unsigned field_e8;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FrameChain;
static __forceinline int HasDynamicStack(tagFUNC *func)
{
    return func->dynamic || (func->field_e8 & 0x100);
}
// @ 0x100929c0 forced 0,2,3,4,5,15,32,34,1,6,8,11,13,14,7,9,12/10,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,33
void MdmSetFramePointerRegs(tagFUNC *func)
{
    if (func->sym->flags & 0x400) {
        func->field_7c = &tlsContext.registers[6];
        func->field_78 = &tlsContext.registers[6];
        func->field_74 = &tlsContext.registers[6];
    } else if (!HasDynamicStack(func) && !(func->field_5c & 1)) {
        func->field_74 = &tlsContext.registers[5];
        func->field_7c = &tlsContext.registers[5];
        func->field_78 = &tlsContext.registers[5];
    } else if (HasDynamicStack(func) && (func->field_5c & 1)) {
        func->field_74 = &tlsContext.registers[6];
        func->field_78 = &tlsContext.registers[14];
        func->field_7c = &tlsContext.registers[14];
    } else if (HasDynamicStack(func)) {
        func->field_74 = &tlsContext.registers[6];
        func->field_78 = &tlsContext.registers[6];
        func->field_7c = &tlsContext.registers[6];
    } else {
        func->field_74 = &tlsContext.registers[6];
        func->field_78 = &tlsContext.registers[5];
        func->field_7c = &tlsContext.registers[5];
    }
    if (FrameChain.value) {
        func->field_e8 |= 0x4000000;
        if (func->sym->flags & 0x400) {
            func->field_7c = &tlsContext.registers[6];
            func->field_78 = &tlsContext.registers[6];
            func->field_74 = &tlsContext.registers[6];
        } else if (!HasDynamicStack(func) && !(func->field_5c & 1)) {
            func->field_74 = &tlsContext.registers[5];
            func->field_7c = &tlsContext.registers[5];
            func->field_78 = &tlsContext.registers[5];
        } else if (HasDynamicStack(func) && (func->field_5c & 1)) {
            func->field_74 = &tlsContext.registers[14];
            func->field_78 = &tlsContext.registers[6];
            func->field_7c = &tlsContext.registers[6];
            func->field_e8 = func->field_e8 & ~0x4000000 | 0x8000000;
        } else if (HasDynamicStack(func)) {
            func->field_74 = &tlsContext.registers[6];
            func->field_78 = &tlsContext.registers[6];
            func->field_7c = &tlsContext.registers[6];
            func->field_e8 = func->field_e8 & ~0x4000000 | 0x8000000;
        } else {
            func->field_74 = &tlsContext.registers[14];
            func->field_78 = &tlsContext.registers[5];
            func->field_7c = &tlsContext.registers[5];
        }
    }
    tagSYM *frame = func->field_80 = &tlsContext.registers[6];
    if (func->field_5c & 1)
        frame = &tlsContext.registers[14];
    func->field_84 = frame;
}
