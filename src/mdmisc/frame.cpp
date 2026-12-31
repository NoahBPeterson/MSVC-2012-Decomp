#include "func.h"
#include "sym.h"


// @ 0x101917e0 forced 0,1,2,3,5,6,7,4
int MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg)
{
    return reg == func->frameReg || reg == func->frameSym->field_20 ||
           reg == func->stackSym->field_20 || ((func->flags_e8 & 0x4000000) && reg == 6);
}
