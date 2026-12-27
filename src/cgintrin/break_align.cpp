#include "tuple.h"
#include "context.h"
struct tagSYM { char field_0[0x28]; long offset; };
struct tagMOD {
    char field_0[0x363];
    unsigned char field_363;
    char field_364[0x30];
    unsigned flags;
};
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
int CgiBlkMovToCallLegal(Tuple *, Tuple **const);
int CgiFindMemIntrinAlignmentInBytes(unsigned short, Tuple *, Tuple **const);

// @ 0x10151930 forced 0,2,3,4,5,9,10,11,12,13,14,15,1,16,17,18,19,20,8~,6,7; speed off; counts entry=0 fill
int CgiGcpuBlockIntrinBreakAlignOracle(Tuple *instr, Tuple **const args)
{
    if (tlsContext.module->flags & 0x10000000)
        return 0;
    unsigned char flags = (unsigned char)instr->field_4a;
    _ReadWriteBarrier(); // Preserve the byte loads before testing flags and kind.
    if (flags)
        return 0;
    switch (instr->intrinNum) {
    case 0x96:
        if (!CgiBlkMovToCallLegal(instr, args))
            return 0;
        break;
    case 0x97: case 0xad: {
        unsigned char kind = args[1]->kind;
        _ReadWriteBarrier();
        if (kind != 7)
            return 0;
    }
    }
    unsigned short op = instr->intrinNum;
    switch (op) {
    case 0x96: case 0x97:
        if (!tlsContext.module->field_363 && args[0]->kind == 3 && args[0]->sym->offset % 8)
            return 0;
        break;
    case 0xac: case 0xad: {
        int alignment = CgiFindMemIntrinAlignmentInBytes(op, instr, args);
        if (alignment != 1 && alignment != 2 && !tlsContext.module->field_363)
            return 0;
        break;
    }
    }
    return 1;
}
