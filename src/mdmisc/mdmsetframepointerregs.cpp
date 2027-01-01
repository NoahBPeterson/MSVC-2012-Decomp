// Chooses the registers through which a function reaches its parameters, its locals and its saved registers.
#include "symbol.h"
#include "func.h"
#include "fesymbol.h"
#include "context.h"
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FrameChain;
static __forceinline int HasDynamicStack(tagFUNC *func)
{
    return func->dynamic || (func->flags_e8 & 0x100);
}
// @ 0x100929c0 forced 0,2,3,4,5,15,32,34,1,6,8,11,13,14,7,9,12/10,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,33
void MdmSetFramePointerRegs(tagFUNC *func)
{
    if (func->sym->flags & 0x400) {
        func->stackSym = &tlsContext.registers[6];
        func->paramBase = &tlsContext.registers[6];
        func->frameRegister = &tlsContext.registers[6];
    } else if (!HasDynamicStack(func) && !(func->flags_5c & 1)) {
        func->frameRegister = &tlsContext.registers[5];
        func->stackSym = &tlsContext.registers[5];
        func->paramBase = &tlsContext.registers[5];
    } else if (HasDynamicStack(func) && (func->flags_5c & 1)) {
        func->frameRegister = &tlsContext.registers[6];
        func->paramBase = &tlsContext.registers[14];
        func->stackSym = &tlsContext.registers[14];
    } else if (HasDynamicStack(func)) {
        func->frameRegister = &tlsContext.registers[6];
        func->paramBase = &tlsContext.registers[6];
        func->stackSym = &tlsContext.registers[6];
    } else {
        func->frameRegister = &tlsContext.registers[6];
        func->paramBase = &tlsContext.registers[5];
        func->stackSym = &tlsContext.registers[5];
    }
    if (FrameChain.value) {
        func->flags_e8 |= 0x4000000;
        if (func->sym->flags & 0x400) {
            func->stackSym = &tlsContext.registers[6];
            func->paramBase = &tlsContext.registers[6];
            func->frameRegister = &tlsContext.registers[6];
        } else if (!HasDynamicStack(func) && !(func->flags_5c & 1)) {
            func->frameRegister = &tlsContext.registers[5];
            func->stackSym = &tlsContext.registers[5];
            func->paramBase = &tlsContext.registers[5];
        } else if (HasDynamicStack(func) && (func->flags_5c & 1)) {
            func->frameRegister = &tlsContext.registers[14];
            func->paramBase = &tlsContext.registers[6];
            func->stackSym = &tlsContext.registers[6];
            func->flags_e8 = func->flags_e8 & ~0x4000000 | 0x8000000;
        } else if (HasDynamicStack(func)) {
            func->frameRegister = &tlsContext.registers[6];
            func->paramBase = &tlsContext.registers[6];
            func->stackSym = &tlsContext.registers[6];
            func->flags_e8 = func->flags_e8 & ~0x4000000 | 0x8000000;
        } else {
            func->frameRegister = &tlsContext.registers[14];
            func->paramBase = &tlsContext.registers[5];
            func->stackSym = &tlsContext.registers[5];
        }
    }
    tagSYM *frame = func->base = &tlsContext.registers[6];
    if (func->flags_5c & 1)
        frame = &tlsContext.registers[14];
    func->secondBase = frame;
}
