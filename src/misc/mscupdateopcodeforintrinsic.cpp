// Replaces an opcode by the one the module's target uses for it, when the module asks for that.
#include "tuple.h"
#include "context.h"
#include "module.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
// Whether the module asks for the opcodes of its target.
static __forceinline bool Field364(tagMOD *module)
{
    return module->field_364_bool;
}
unsigned long MapOpcode(unsigned long);
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
// @ 0x101b36a0 forced 0,1/2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31
int MscUpdateOpcodeForIntrinsic(Tuple *t)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    if (!Field364(state->module))
        return 0;
    unsigned long opcode;
    switch ((unsigned)t->opcode) {
    case 0x60:
        return 0;
    case 0x32d:
        opcode = 0x32e;
        break;
    case 0x32f:
        opcode = 0x330;
        break;
    case 0x332:
        opcode = 0x333;
        break;
    case 0x334:
        opcode = 0x335;
        break;
    case 0x33e:
        opcode = 0x33f;
        break;
    case 0x342:
        opcode = 0x343;
        break;
    case 0x414:
        opcode = 0x2fe;
        break;
    case 0x415:
        opcode = 0x2ff;
        break;
    case 0x416:
        opcode = 0x300;
        break;
    case 0x417:
        opcode = 0x301;
        break;
    case 0x418:
        opcode = 0x3ce;
        break;
    case 0x419:
        opcode = 0x3d4;
        break;
    case 0x41a:
        opcode = 0x3d9;
        break;
    case 0x41b:
        opcode = 0x3da;
        break;
    default:
        __assume(0);
    }
    t->opcode = MapOpcode(opcode);
    return 1;
}
